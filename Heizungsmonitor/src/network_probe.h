#pragma once
#include <ping/ping_sock.h>
#include <atomic>

// Three small, read-only startup checks distinguish association from an
// actual path to the local gateway. No reconnect, restart or settings change.
esp_ping_handle_t gatewayProbe=nullptr;
std::atomic<int> gatewayProbeReplies{-1};
std::atomic<bool> gatewayProbeFinished{false};
unsigned gatewayProbeRound=0;
bool usbReconnectRequested=false,usbProbeRequested=false;
IPAddress usbProbeTarget,activeProbeTarget;
bool handleNetworkUsbCommand(const char* line){
    // Physical USB diagnostics only. No credentials, storage or heater writes.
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
void tickGatewayProbe(){
    if(gatewayProbe && gatewayProbeFinished.exchange(false)){
        esp_ping_delete_session(gatewayProbe);gatewayProbe=nullptr;
        Serial.printf("Netztest: Ziel=%s Antworten=%d/3 Runde=%u\n",activeProbeTarget.toString().c_str(),gatewayProbeReplies.load(),gatewayProbeRound);
    }
    constexpr uint32_t starts[]={20000,60000,120000};
    if(gatewayProbe||WiFi.status()!=WL_CONNECTED)return;
    if(!usbProbeRequested&&(gatewayProbeRound>=3||millis()<starts[gatewayProbeRound]))return;
    const auto gateway=usbProbeRequested?usbProbeTarget:WiFi.gatewayIP();
    if(!usbProbeRequested)++gatewayProbeRound;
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
