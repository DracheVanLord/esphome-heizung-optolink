#pragma once
#include <esp_ota_ops.h>
#include <mbedtls/pk.h>
#include <mbedtls/sha256.h>
#if __has_include("ota_public.local.h")
#include "ota_public.local.h"
#endif

// The Arduino core otherwise confirms a candidate before setup() runs.
extern "C" bool verifyRollbackLater(){return true;}
struct WifiProfile { char ssid[33],pass[65]; };
WifiProfile localWifi{};
namespace hmota {
constexpr char version[]="2.11.1";
#ifdef HM_USB_BOOTSTRAP
constexpr char target[]="HM-USB-PRIVATE";
#else
constexpr char target[]="HM-ESP32-KW2-APP-V1";
#endif
uint8_t pub[294]{};
bool provisioned=false,pending=false,active=false,rawAccepted=false;
uint32_t last=0,restartAt=0,received=0,size=0,rawLimit=0;
char owner[65]{};
uint8_t digest[32]{};
esp_ota_handle_t handle;
const esp_partition_t* slot=nullptr;
mbedtls_sha256_context sha;
void init(){
    auto* running=esp_ota_get_running_partition();
    esp_ota_img_states_t state;
    pending=esp_ota_get_state_partition(running,&state)==ESP_OK && state==ESP_OTA_IMG_PENDING_VERIFY;
    if(WIFI_SSID[0]){
        strlcpy(localWifi.ssid,WIFI_SSID,sizeof localWifi.ssid);
        strlcpy(localWifi.pass,WIFI_PASSWORD,sizeof localWifi.pass);
        WifiProfile previous{};
        if(prefs.getBytesLength("hm_wifi")!=sizeof previous ||
           prefs.getBytes("hm_wifi",&previous,sizeof previous)!=sizeof previous ||
           memcmp(&previous,&localWifi,sizeof previous))
            prefs.putBytes("hm_wifi",&localWifi,sizeof localWifi);
    }
#ifdef HM_USB_BOOTSTRAP
    static_assert(sizeof(localPublicKey)==sizeof pub);
    if(!prefs.getBytesLength("ota_pub"))prefs.putBytes("ota_pub",localPublicKey,sizeof pub);
#endif
    WifiProfile stored{};
    const bool saved=prefs.getBytesLength("hm_wifi")==sizeof stored &&
        prefs.getBytes("hm_wifi",&stored,sizeof stored)==sizeof stored && stored.ssid[0] &&
        !stored.ssid[32]&&!stored.pass[64];
    if(saved&&!localWifi.ssid[0])localWifi=stored;
    provisioned=saved&&!memcmp(&stored,&localWifi,sizeof stored)&&
        prefs.getBytesLength("ota_pub")==sizeof pub && prefs.getBytes("ota_pub",pub,sizeof pub)==sizeof pub;
#ifdef HM_USB_BOOTSTRAP
    provisioned=provisioned&&!memcmp(pub,localPublicKey,sizeof pub);
#endif
}
void clear(){
    if(active)esp_ota_abort(handle);
    active=false;received=0;mbedtls_sha256_free(&sha);owner[0]=0;
}
void fail(int status,const char* msg){authJson(status,String("{\"error\":\"")+msg+"\"}");}
bool sameOwner(){auto* s=authSession(server);return s&&active&&authEqual(owner,s->csrf,64);}
bool decode(const String& input,uint8_t* out,size_t n){
    if(input.length()!=2*n)return false;
    for(size_t i=0;i<2*n;i++){
        char c=input[i];int v=c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:-1;
        if(v<0)return false;
        if(i%2)out[i/2]|=v;else out[i/2]=v<<4;
    }
    return true;
}
bool trusted(const uint8_t* hash,const uint8_t* sig){
    mbedtls_pk_context pk;mbedtls_pk_init(&pk);
    bool ok=!mbedtls_pk_parse_public_key(&pk,pub,sizeof pub)&&
        !mbedtls_pk_verify(&pk,MBEDTLS_MD_SHA256,hash,32,sig,256);
    mbedtls_pk_free(&pk);return ok;
}
void progress(){authJson(200,String("{\"offset\":")+received+"}");}
void start(){
    if(!adminAuthorized(server))return;
    if(!provisioned||pending||restartAt||sdMaintenance||sdExporting){fail(409,"Update derzeit nicht bereit");return;}
    uint8_t hash[32],sig[256];
    const long length=server.arg("size").toInt();
    auto* next=esp_ota_get_next_update_partition(nullptr);
    if(!next||next==esp_ota_get_running_partition()||length<65536||length>long(next->size)||
       !decode(server.arg("hash"),hash,sizeof hash)||!decode(server.arg("sig"),sig,sizeof sig)){
        fail(400,"Unpassendes Paket");return;
    }
    if(active){
        if(!sameOwner()||uint32_t(length)!=size||memcmp(hash,digest,32)){fail(409,"Anderes Update aktiv");return;}
        last=millis();progress();return;
    }
    if(!trusted(hash,sig)){fail(403,"Signatur nicht akzeptiert");return;}
    slot=next;size=length;received=0;memcpy(digest,hash,32);
    if(esp_ota_begin(slot,OTA_WITH_SEQUENTIAL_WRITES,&handle)!=ESP_OK){fail(503,"Zielpartition nicht bereit");return;}
    active=true;last=millis();memcpy(owner,authSession(server)->csrf,65);
    mbedtls_sha256_init(&sha);
    if(mbedtls_sha256_starts_ret(&sha,0)){clear();fail(500,"SHA-256 nicht bereit");return;}
    progress();
}
void writeChunk(){
    if(server.header("Content-Type")!="application/octet-stream")return;
    auto& r=server.raw();
    if(r.status==RAW_START){
        rawAccepted=false;
        if(!adminAuthorized(server))return;
        const long length=server.header("Content-Length").toInt();
        if(!sameOwner()||server.header("X-OTA-Offset")!=String(received)||length<=0||
           length>45952||uint32_t(length)>size-received){fail(409,"Position oder Sitzung ungueltig");return;}
        rawLimit=received+length;rawAccepted=true;
    }else if(r.status==RAW_WRITE&&rawAccepted){
        if(r.currentSize>rawLimit-received||(!received&&r.buf[0]!=0xe9)||
           esp_ota_write(handle,r.buf,r.currentSize)!=ESP_OK||mbedtls_sha256_update_ret(&sha,r.buf,r.currentSize)){
            rawAccepted=false;clear();fail(422,"Image nicht schreibbar");return;
        }
        received+=r.currentSize;last=millis();esp_task_wdt_reset();
    }else if(r.status==RAW_ABORTED)rawAccepted=false;
}
void done(){
    if(!adminAuthorized(server))return;
    if(!sameOwner()||received!=size){fail(409,"Upload unvollstaendig");return;}
    uint8_t hash[32];
    if(mbedtls_sha256_finish_ret(&sha,hash)||memcmp(hash,digest,32)){clear();fail(422,"Pruefsumme falsch");return;}
    const auto rc=esp_ota_end(handle);active=false;clear();
    if(rc!=ESP_OK||esp_ota_set_boot_partition(slot)!=ESP_OK){fail(422,"Image abgelehnt");return;}
    authJson(200,"{\"restart\":true}");restartAt=millis();
}
void routes(){
    server.on("/api/ota/status",HTTP_GET,[]{
        authJson(200,String("{\"version\":\"")+version+"\",\"build\":\""+DASHBOARD_APP_HASH+
            "\",\"target\":\""+target+"\",\"slot\":\""+esp_ota_get_running_partition()->label+
            "\",\"ready\":"+(provisioned?"true":"false")+",\"pending\":"+(pending?"true":"false")+"}");
    });
    server.on("/api/ota/start",HTTP_POST,start);
    server.on("/api/ota/data",HTTP_POST,[]{
        if(server.header("Content-Type")!="application/octet-stream"){fail(415,"Binaerdaten erforderlich");return;}
        if(rawAccepted){rawAccepted=false;progress();}
    },writeChunk);
    server.on("/api/ota/finish",HTTP_POST,done);
    server.on("/api/ota/cancel",HTTP_POST,[]{
        if(!adminAuthorized(server))return;
        if(sameOwner())clear();
        authJson(200,"{}");
    });
}
void tick(){
    const uint32_t now=millis();
    if(active&&now-last>90000)clear();
    if(restartAt && now-restartAt>1800 && (!uxQueueMessagesWaiting(csvQueue)||now-restartAt>8000))ESP.restart();
    if(!pending)return;
    if(now>20000&&online&&lastHttpInput&&now-lastHttpInput<15000&&adminConfigured&&provisioned&&
       collectorBeat.load()&&writerBeat.load()&&now-collectorBeat.load()<10000&&now-writerBeat.load()<10000){
        if(esp_ota_mark_app_valid_cancel_rollback()==ESP_OK)pending=false;
    }
    if(pending&&now>150000)esp_ota_mark_app_invalid_rollback_and_reboot();
}
}
