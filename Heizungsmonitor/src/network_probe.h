#pragma once
#include <ping/ping_sock.h>
#include <atomic>
#include <esp_netif.h>
#include <esp_netif_net_stack.h>
#include <lwip/etharp.h>
#include <lwip/tcpip.h>
#include <lwip/priv/tcp_priv.h>

#include "stalled_network.h"
StalledNetwork stalledNetwork;
bool tcpStalled=false;
bool probeMemoryLow(){
    return heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<16384||
           heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<4096;
}
struct TcpSnapshot {unsigned active=0,waiting=0,listening=0,states[11]{};uint32_t queuedBytes=0;};
TcpSnapshot tcpSnapshot;
std::atomic<bool> tcpSnapshotRequested{false},tcpSnapshotPending{false},tcpSnapshotFinished{false};
void tickTcpSnapshot(){
    if(tcpSnapshotFinished.exchange(false)){
        const uint32_t now=millis();
        tcpStalled=stalledNetwork.observe(now,now-lastHttpInput,probeMemoryLow(),
                                         tcpSnapshot.states[ESTABLISHED],tcpSnapshot.queuedBytes);
        Serial.printf("Netzspeicher: TCP aktiv=%u TIME_WAIT=%u Listener=%u Sendebytes=%lu SYN_RCVD=%u ESTABLISHED=%u CLOSE_WAIT=%u FIN_WAIT=%u Loop-Stackfrei=%u\n",
            tcpSnapshot.active,tcpSnapshot.waiting,tcpSnapshot.listening,(unsigned long)tcpSnapshot.queuedBytes,
            tcpSnapshot.states[SYN_RCVD],tcpSnapshot.states[ESTABLISHED],tcpSnapshot.states[CLOSE_WAIT],
            tcpSnapshot.states[FIN_WAIT_1]+tcpSnapshot.states[FIN_WAIT_2],unsigned(uxTaskGetStackHighWaterMark(nullptr)));
        // The archive task is short-lived; never retain its TCB across a
        // concurrent deletion. It reports its own watermark before exit.
        for(const char* name:{"govee-scan","sd-writer","messungen"}){
            const auto task=xTaskGetHandle(name);
            if(task)Serial.printf("Netzspeicher: Task=%s kleinster freier Stack=%u Bytes\n",name,unsigned(uxTaskGetStackHighWaterMark(task)));
        }
    }
    if(tcpSnapshotPending||!tcpSnapshotRequested.exchange(false))return;
    tcpSnapshotPending=true;
    const auto error=tcpip_try_callback([](void*){
        TcpSnapshot state;
        for(auto* pcb=tcp_active_pcbs;pcb;pcb=pcb->next){
            ++state.active;if(unsigned(pcb->state)<11)++state.states[pcb->state];
            for(auto* seg=pcb->unsent;seg;seg=seg->next)state.queuedBytes+=seg->len;
            for(auto* seg=pcb->unacked;seg;seg=seg->next)state.queuedBytes+=seg->len;
        }
        for(auto* pcb=tcp_tw_pcbs;pcb;pcb=pcb->next)++state.waiting;
        for(auto* pcb=tcp_listen_pcbs.listen_pcbs;pcb;pcb=pcb->next)++state.listening;
        tcpSnapshot=state;tcpSnapshotPending=false;tcpSnapshotFinished=true;
    },nullptr);
    if(error!=ERR_OK){tcpSnapshotPending=false;Serial.printf("Netzspeicher: Diagnose nicht eingereiht (%d)\n",int(error));}
}

// A failed local send is not by itself evidence for a broken WLAN path.
// Remember a responsive gateway. Confirm loss twice before one reconnect.
esp_ping_handle_t gatewayProbe=nullptr;
std::atomic<int> gatewayProbeReplies{-1};
std::atomic<bool> gatewayProbeFinished{false};
unsigned gatewayProbeRound=0;
bool usbReconnectRequested=false,usbProbeRequested=false;
bool usbAnnounceRequested=false;
std::atomic<bool> stationAnnouncePending{false},stationAnnounceFinished{false};
std::atomic<int> stationAnnounceResult{ERR_OK};
void tickStationAnnouncement(){
    if(stationAnnounceFinished.exchange(false))
        Serial.printf("Netztest: Eigene ARP-Ankuendigung Ergebnis=%d\n",stationAnnounceResult.load());
    if(WiFi.status()!=WL_CONNECTED||!uint32_t(WiFi.localIP()))return;
    if(stationAnnouncePending||!usbAnnounceRequested)return;
    usbAnnounceRequested=false;stationAnnouncePending=true;
    // Announce only our own DHCP address/MAC. Execute the lwIP operation in
    // its owning thread; no waits, reconnects or router-setting changes.
    const auto error=tcpip_try_callback([](void*){
        auto* station=esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        auto* iface=station?static_cast<netif*>(esp_netif_get_netif_impl(station)):nullptr;
        stationAnnounceResult=iface&&netif_is_up(iface)&&!ip4_addr_isany_val(*netif_ip4_addr(iface))
            ?etharp_gratuitous(iface):ERR_IF;
        stationAnnouncePending=false;stationAnnounceFinished=true;
    },nullptr);
    if(error!=ERR_OK){stationAnnounceResult=error;stationAnnouncePending=false;stationAnnounceFinished=true;}
}
IPAddress usbProbeTarget,activeProbeTarget;
bool handleNetworkUsbCommand(const char* line){
    // Physical USB diagnostics only. No credentials, storage or heater writes.
    if(!strcmp(line,"HM-NET STATE")){tcpSnapshotRequested=true;return true;}
    if(!strcmp(line,"HM-NET ANNOUNCE")){usbAnnounceRequested=true;return true;}
    if(!strcmp(line,"HM-NET RECONNECT")){
        usbReconnectRequested=true;Serial.println("HM-NET RECONNECT QUEUED");return true;
    }
    if(!strcmp(line,"HM-NET PROBE")){
        usbProbeTarget=WiFi.gatewayIP();usbProbeRequested=true;return true;
    }
    constexpr char prefix[]="HM-NET PROBE ";
    if(!strncmp(line,prefix,sizeof(prefix)-1)){
        IPAddress target;
        if(!target.fromString(line+sizeof(prefix)-1)||target.toString()!=line+sizeof(prefix)-1||!uint32_t(target))
            Serial.println("HM-NET PROBE INVALID");
        else{usbProbeTarget=target;usbProbeRequested=true;}
        return true;
    }
    return false;
}
void tickGatewayProbe(bool updating){
    const bool stalled=tcpStalled;tcpStalled=false;
    static IPAddress verifiedGateway;
    static uint32_t lastAuto=0,lastRecovery=0,seenErrors=0;
    static bool automatic=false,suspect=false,followUp=false;
    static unsigned failed=0, recoveries=0;
    const uint32_t now=millis();
    const uint32_t errors=networkWriteAborts+io.errors.load();
    if(errors!=seenErrors){seenErrors=errors;suspect=true;}
    if(WiFi.status()!=WL_CONNECTED){stalledNetwork.reset();failed=0;suspect=false;}
    if(gatewayProbe && gatewayProbeFinished.exchange(false)){
        esp_ping_delete_session(gatewayProbe);gatewayProbe=nullptr;
        if(automatic&&WiFi.status()==WL_CONNECTED&&activeProbeTarget==WiFi.gatewayIP()){
            const int replies=gatewayProbeReplies.load();
            if(replies>0){verifiedGateway=activeProbeTarget;failed=0;suspect=false;followUp=false;recoveries=0;}
            else if(replies==0&&verifiedGateway==activeProbeTarget && (suspect || (recoveries<2 && now-lastHttpInput>20000))){
                if(++failed>=(suspect?2u:3u)&&!sdExporting&&!sdMaintenance&&!updating){
                    ++recoveries;
                    followUp=!followUp;usbReconnectRequested=true;lastRecovery=now;failed=0;suspect=false;
                    // Retain the proven router address for a bounded follow-up retry.
                    Serial.println("HM-NET: gateway repeatedly unreachable, reconnect");
                }
            }else{failed=0;suspect=false;}
        }
        automatic=false;
        Serial.printf("Netztest: Ziel=%s Antworten=%d/3 Runde=%u\n",activeProbeTarget.toString().c_str(),gatewayProbeReplies.load(),gatewayProbeRound);
    }
    if(gatewayProbe||WiFi.status()!=WL_CONNECTED||updating)return;
    if(probeMemoryLow()){
        static uint32_t lastSnapshot=0;
        if(now-lastSnapshot>=5000){tcpSnapshotRequested=true;lastSnapshot=now;}
        if(stalled&&now-lastHttpInput>=15000&&!sdMaintenance&&!sdExporting&&
           !usbReconnectRequested&&(!lastRecovery||now-lastRecovery>=120000)){
            usbReconnectRequested=true;lastRecovery=now;failed=0;suspect=false;
            Serial.println("HM-NET: stalled TCP under memory pressure, reconnect");
        }
        return;
    }
    stalledNetwork.reset();
    if(!usbProbeRequested){
        if(now<12000||!uint32_t(WiFi.gatewayIP())||sdExporting||sdMaintenance||
           usbReconnectRequested||
           (lastRecovery&&now-lastRecovery<120000))return;
        if(!suspect&&!failed&&(archiveIndexBusy||(lastAuto&&now-lastAuto<20000)))return;
        if(followUp && verifiedGateway==WiFi.gatewayIP())suspect=true;
        if(lastAuto&&now-lastAuto<5000)return;
        automatic=true;lastAuto=now;
    }else automatic=false;
    const auto gateway=usbProbeRequested?usbProbeTarget:WiFi.gatewayIP();
    ++gatewayProbeRound;
    usbProbeRequested=false;activeProbeTarget=gateway;
    if(!uint32_t(gateway))return;
    esp_ping_config_t config=ESP_PING_DEFAULT_CONFIG();
    config.count=3;config.timeout_ms=1000;config.interval_ms=1000;config.data_size=16;
    IP_ADDR4(&config.target_addr,gateway[0],gateway[1],gateway[2],gateway[3]);
    esp_ping_callbacks_t callbacks{};
    callbacks.on_ping_end=[](esp_ping_handle_t handle,void*){
        uint32_t replies=0;
        const auto error=esp_ping_get_profile(handle,ESP_PING_PROF_REPLY,&replies,sizeof replies);
        gatewayProbeReplies=error==ESP_OK?int(replies):-1;
        gatewayProbeFinished=true;
    };
    const auto error=esp_ping_new_session(&config,&callbacks,&gatewayProbe);
    if(error!=ESP_OK){gatewayProbe=nullptr;Serial.printf("Netztest: Startfehler=%d\n",int(error));return;}
    if(esp_ping_start(gatewayProbe)!=ESP_OK){esp_ping_delete_session(gatewayProbe);gatewayProbe=nullptr;Serial.println("Netztest: Test nicht gestartet.");}
}
