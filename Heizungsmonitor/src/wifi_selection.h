#pragma once
#include <WiFi.h>
#include <esp_wifi.h>
#include <cstring>

// Scan asynchronously only on a weak link. Stay on a healthy AP and require
// a clear improvement before switching; sensor acquisition runs independently.
void preferNearbyAccessPoint(uint32_t& lastAttempt) {
    static bool scanning=false;
    static uint32_t lastScanAt=0, lastSwitchAt=0;
    const uint32_t now=millis();
    if(WiFi.status()!=WL_CONNECTED){
        if(scanning){esp_wifi_scan_stop();WiFi.scanDelete();scanning=false;}
        return;
    }
    if(!scanning){
        if(now<25000 || WiFi.RSSI()>-70 ||
           (lastScanAt && uint32_t(now-lastScanAt)<60000) ||
           (lastSwitchAt && uint32_t(now-lastSwitchAt)<120000))return;
        lastScanAt=now;
        // Arduino derives its complete-scan deadline from this dwell budget.
        // 120 ms gave only 2.4 seconds for all channels under BLE coexistence.
        scanning=WiFi.scanNetworks(true,false,false,300,0,WIFI_SSID)==WIFI_SCAN_RUNNING;
        return;
    }
    const int count=WiFi.scanComplete();
    if(count==WIFI_SCAN_RUNNING){
        if(uint32_t(now-lastScanAt)>10000){esp_wifi_scan_stop();WiFi.scanDelete();scanning=false;}
        return;
    }
    if(count==WIFI_SCAN_FAILED){
        esp_wifi_scan_stop();WiFi.scanDelete();scanning=false;return;
    }
    const int current=WiFi.RSSI();
    int best=-1,bestRssi=current;
    const uint8_t* connected=WiFi.BSSID();
    for(int i=0;i<count;++i){
        const auto* candidate=WiFi.BSSID(i);
        if(!candidate || !connected || !std::memcmp(candidate,connected,6) ||
           WiFi.SSID(i)!=WIFI_SSID || WiFi.encryptionType(i)<WIFI_AUTH_WPA2_PSK)continue;
        const int rssi=WiFi.RSSI(i);
        if(rssi>=current+12 && rssi>-70 && rssi>bestRssi){best=i;bestRssi=rssi;}
    }
    uint8_t target[6]{};
    int channel=0;
    if(best>=0){std::memcpy(target,WiFi.BSSID(best),6);channel=WiFi.channel(best);}
    WiFi.scanDelete();scanning=false;
    if(best<0)return;
    Serial.printf("WLAN: Wechsel zu stärkerem Access Point (%d -> %d dBm, Kanal %d).\n",current,bestRssi,channel);
    lastAttempt=lastSwitchAt=now;
    // Pin only the current in-memory connection to the observed candidate.
    // The existing 30-second reconnect path clears this pin if it disappears.
    WiFi.setAutoReconnect(false);
    WiFi.disconnect(false,false);
    WiFi.begin(WIFI_SSID,WIFI_PASSWORD,channel,target);
    WiFi.setAutoReconnect(true);
}
