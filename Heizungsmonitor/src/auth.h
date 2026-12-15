#pragma once
#include <mbedtls/md.h>
#include <mbedtls/pkcs5.h>
#include <mbedtls/platform_util.h>
#include "auth_core.h"

// Only the loop task touches Preferences, sessions and HTTP state. The worker
// receives a private copy and publishes a result with release/acquire ordering.
struct PasswordRecord {uint32_t version=1,iterations=120000;uint8_t salt[16]{},hash[32]{};};
PasswordRecord adminPassword;
bool adminConfigured=false,authStorageFault=false;
AdminSession adminSessions[3];
AuthThrottle authThrottle;
struct AuthJob {
    char password[129]{},nextPassword[129]{},ticket[65]{};
    PasswordRecord record,updated;
    bool verified=false,change=false,usb=false,setup=false,cryptoOk=false;
    uint32_t started=0,generation=0;
    std::atomic<int> state{0}; // 0 idle, 1 worker, 2 ready
} authJob;
uint32_t authGeneration=0;
void authRandom(char* out){uint8_t bytes[32];esp_fill_random(bytes,sizeof bytes);for(unsigned i=0;i<32;++i)sprintf(out+i*2,"%02x",bytes[i]);out[64]=0;}
bool authHash(const char* password,PasswordRecord& record){
    mbedtls_md_context_t ctx;mbedtls_md_init(&ctx);
    const auto* info=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    int rc=mbedtls_md_setup(&ctx,info,1);
    if(!rc)rc=mbedtls_pkcs5_pbkdf2_hmac(&ctx,(const uint8_t*)password,strlen(password),record.salt,sizeof record.salt,record.iterations,sizeof record.hash,record.hash);
    mbedtls_md_free(&ctx);return rc==0;
}
void authWorker(void*){
    auto copy=authJob.record;
    authJob.cryptoOk=authJob.setup || authHash(authJob.password,copy);
    authJob.verified=authJob.cryptoOk && authEqual((char*)copy.hash,(char*)authJob.record.hash,32);
    if(authJob.setup || (authJob.verified && authJob.change)){
        authJob.updated=PasswordRecord{};esp_fill_random(authJob.updated.salt,16);
        authJob.cryptoOk=authHash(authJob.nextPassword,authJob.updated);
    }
    mbedtls_platform_zeroize(&copy,sizeof copy);
    mbedtls_platform_zeroize(authJob.password,sizeof authJob.password);
    mbedtls_platform_zeroize(authJob.nextPassword,sizeof authJob.nextPassword);
    authJob.state.store(2);vTaskDelete(nullptr);
}
void authInvalidate(){for(auto& s:adminSessions)s={};++authGeneration;}
bool authStore(const PasswordRecord& record){
    if(prefs.putBytes("admin_pwd",&record,sizeof record)!=sizeof record){authStorageFault=true;return false;}
    adminPassword=record;adminConfigured=true;authStorageFault=false;authInvalidate();return true;
}
void authBegin(){
    const size_t n=prefs.getBytesLength("admin_pwd");
    if(n==sizeof adminPassword){prefs.getBytes("admin_pwd",&adminPassword,n);adminConfigured=adminPassword.version==1 && adminPassword.iterations==120000;}
    authStorageFault=n && !adminConfigured;
    // The old token no longer grants access, including after a downgrade.
    prefs.remove("maint_key");
}
bool authOrigin(WebServer& web){
    const String host=web.hostHeader(),ip=WiFi.localIP().toString();
    const bool local=host==ip || host==ip+":80" || host=="heizungsmonitor" || host=="heizungsmonitor.local";
    if(local && web.header("Origin")=="http://"+host && web.header("X-Heizungsmonitor").length())return true;
    web.send(403,"application/json; charset=utf-8","{\"error\":\"Anfrage bitte direkt über die lokale Website senden.\"}");return false;
}
AdminSession* authSession(WebServer& web,bool touch=false){
    String cookies=web.header("Cookie"),token;
    for(int pos=0;pos<int(cookies.length());){
        int end=cookies.indexOf(';',pos);if(end<0)end=cookies.length();
        String c=cookies.substring(pos,end);c.trim();if(c.startsWith("hm_session="))token=c.substring(11);pos=end+1;
    }
    if(token.length()!=64)return nullptr;
    for(auto& s:adminSessions)if(s.valid(millis()) && authEqual(s.token,token.c_str(),64)){if(touch)s.touched=millis();return &s;}
    return nullptr;
}
bool adminAuthorized(WebServer& web){
    if(!authOrigin(web))return false;
    auto* s=authSession(web);
    if(!s){web.send(401,"application/json; charset=utf-8","{\"error\":\"Bitte anmelden. Die Sitzung ist nicht vorhanden oder abgelaufen.\"}");return false;}
    String csrf=web.header("X-CSRF-Token");
    if(csrf.length()!=64 || !authEqual(s->csrf,csrf.c_str(),64)){web.send(403,"application/json; charset=utf-8","{\"error\":\"Sitzung bitte neu laden.\"}");return false;}
    s->touched=millis();return true;
}
void authJson(int code,const String& body){server.sendHeader("Cache-Control","no-store");server.send( code,"application/json; charset=utf-8",body);}
void authClearCookie(){server.sendHeader("Set-Cookie","hm_session=; Path=/; HttpOnly; SameSite=Strict; Max-Age=0");}
void authNewSession(){
    AdminSession* target=nullptr;
    for(auto& s:adminSessions)if(!s.valid(millis())){target=&s;break;}
    if(!target){target=&adminSessions[0];for(auto& s:adminSessions)if(uint32_t(millis()-s.touched)>uint32_t(millis()-target->touched))target=&s;}
    *target={};authRandom(target->token);authRandom(target->csrf);target->active=true;target->created=target->touched=millis();
    server.sendHeader("Set-Cookie",String("hm_session=")+target->token+"; Path=/; HttpOnly; SameSite=Strict");
    authJson(200,String("{\"authenticated\":true,\"csrf\":\"")+target->csrf+"\"}");
}
bool authPasswordValid(const String& p){return p.length()>=12 && p.length()<=128 && strlen(p.c_str())==p.length();}
bool authStartJob(const String& password,const String& next,bool change,bool usb,bool setup){
    if(authJob.state.load())return false;
    authJob.record=adminPassword;authJob.change=change;authJob.usb=usb;authJob.setup=setup;
    authJob.verified=false;authJob.cryptoOk=false;authJob.started=millis();authJob.generation=authGeneration;
    password.toCharArray(authJob.password,sizeof authJob.password);next.toCharArray(authJob.nextPassword,sizeof authJob.nextPassword);authRandom(authJob.ticket);
    authJob.state.store(1);
    if(xTaskCreate(authWorker,"password",4096,nullptr,0,nullptr)!=pdPASS){
        mbedtls_platform_zeroize(authJob.password,sizeof authJob.password);mbedtls_platform_zeroize(authJob.nextPassword,sizeof authJob.nextPassword);authJob.state.store(0);return false;
    }
    return true;
}
void authLogin(bool change){
    if(change ? !adminAuthorized(server) : !authOrigin(server))return;
    if(!adminConfigured){authJson(409,"{\"error\":\"Passwort zuerst lokal über USB einrichten.\"}");return;}
    if(authJob.state.load()==2&&!authJob.usb&&millis()-authJob.started>30000){
        authThrottle.result(false,millis());authJob.state.store(0);
    }
    if(authJob.state.load()){authJson(409,"{\"error\":\"Passwortprüfung läuft bereits.\"}");return;}
    const uint32_t wait=authThrottle.wait(millis());
    if(wait){server.sendHeader("Retry-After",String((wait+999)/1000));authJson(429,"{\"error\":\"Zu viele Versuche. Bitte warten und erneut anmelden.\"}");return;}
    String password=server.arg("password"),next=server.arg("next_password");
    if(!password.length() || password.length()>128 || strlen(password.c_str())!=password.length() || (change && !authPasswordValid(next))){authJson(400,"{\"error\":\"Neues Passwort: mindestens 12, höchstens 128 UTF-8-Bytes, keine Nullzeichen.\"}");return;}
    authThrottle.start(millis());
    if(!authStartJob(password,next,change,false,false)){authJson(503,"{\"error\":\"Passwortprüfung konnte nicht starten.\"}");return;}
    // No passwords, hashes or session cookies in URLs, logs or JSON replies.
    authJson(202,String("{\"attempt\":\"")+authJob.ticket+"\"}");
}
void authFinish(){
    if(!authOrigin(server))return;
    const String ticket=server.header("X-Auth-Attempt");
    if(!authJob.state.load() || authJob.usb || ticket.length()!=64 || !authEqual(authJob.ticket,ticket.c_str(),64)){authJson(404,"{}");return;}
    if(authJob.state.load()==1){authJson(202,"{}");return;}
    if(authJob.change && !adminAuthorized(server))return;
    const bool ok=authJob.verified && authJob.cryptoOk && authJob.generation==authGeneration;
    authThrottle.result(ok,millis());
    if(!ok){authJob.state.store(0);authJson(401,"{\"error\":\"Passwort falsch oder Prüfung abgelaufen.\"}");return;}
    bool saved=true;if(authJob.change)saved=authStore(authJob.updated);
    authJob.state.store(0);
    if(!saved){authJson(503,"{\"error\":\"Passwort konnte nicht dauerhaft gespeichert werden.\"}");return;}
    if(!authJob.change){auto* old=authSession(server);if(old)*old={};} // rotate, never adopt a supplied token
    authNewSession();
}
void registerAuthRoutes(){
    server.on("/api/auth/status",HTTP_GET,[]{
        auto* s=authSession(server); // polling must NOT extend idle lifetime
        String j=String("{\"configured\":")+(adminConfigured?"true":"false")+",\"storage_fault\":"+(authStorageFault?"true":"false")+",\"authenticated\":"+(s?"true":"false");
        if(s)j+=String(",\"csrf\":\"")+s->csrf+"\"";authJson(200,j+"}");
    });
    server.on("/api/auth/login",HTTP_POST,[]{authLogin(false);});
    server.on("/api/auth/change",HTTP_POST,[]{authLogin(true);});
    server.on("/api/auth/finish",HTTP_POST,authFinish);
    server.on("/api/auth/logout",HTTP_POST,[]{if(!adminAuthorized(server))return;auto* s=authSession(server);if(s)*s={};authClearCookie();authJson(200,"{}");});
}
void authTick(){
    if(authJob.state.load()==2 && authJob.usb){
        const bool ok=authJob.cryptoOk && authJob.generation==authGeneration && !adminConfigured && !authStorageFault && authStore(authJob.updated);
        Serial.println(ok?"HM-AUTH OK SET":"HM-AUTH ERROR SET");authJob.state.store(0);
    }
    if(authJob.state.load()==2 && !authJob.usb && millis()-authJob.started>120000){authThrottle.result(false,millis());authJob.state.store(0);}
    // Physical USB only, bounded line and per-loop budget. Never echoed.
    static char line[300]{};static size_t used=0;static bool discard=false;static uint32_t resetAt=0;static bool resetPending=false;
    for(unsigned budget=32;budget && Serial.available();--budget){
        const char c=Serial.read();if(c=='\r')continue;
        if(c!='\n'){if(used<sizeof(line)-1 && !discard)line[used++]=c;else discard=true;continue;}
        line[used]=0;
        if(!discard && !strcmp(line,"HM-AUTH STATUS"))Serial.println(adminConfigured?"HM-AUTH CONFIGURED":"HM-AUTH UNCONFIGURED");
        else if(!discard && !strcmp(line,"HM-AUTH RESET")){resetAt=millis();resetPending=true;Serial.println("HM-AUTH CONFIRM RESET");}
        else if(!discard && !strcmp(line,"HM-AUTH CONFIRM RESET") && resetPending && millis()-resetAt<30000){
            resetPending=false;
            if(prefs.getBytesLength("admin_pwd") && !prefs.remove("admin_pwd"))Serial.println("HM-AUTH ERROR RESET");
            else{adminConfigured=false;authStorageFault=false;adminPassword={};authInvalidate();Serial.println("HM-AUTH OK RESET");}
        }else if(!discard && !strncmp(line,"HM-AUTH SET ",12) && !adminConfigured && !authStorageFault){
            char password[129]{};const size_t len=strlen(line+12);bool valid=len>=24 && len<=256 && len%2==0;
            for(size_t i=0;valid && i<len;i+=2){
                auto hex=[](char h)->int{return h>='0'&&h<='9'?h-'0':h>='a'&&h<='f'?h-'a'+10:-1;};
                int a=hex(line[12+i]),b=hex(line[13+i]);if(a<0 || b<0 || !(a|b))valid=false;else password[i/2]=(a<<4)|b;
            }
            if(!valid || !authStartJob("",password,false,true,true))Serial.println("HM-AUTH ERROR SET");
            mbedtls_platform_zeroize(password,sizeof password);
        }else if(!discard)handleNetworkUsbCommand(line);
        mbedtls_platform_zeroize(line,sizeof line);used=0;discard=false;
    }
}
