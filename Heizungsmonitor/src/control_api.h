#pragma once
#include "control_policy.h"

bool controlPostAllowed() {
    if(server.header("Origin")!="http://"+server.hostHeader() ||
       server.header("X-Heizungsmonitor")!="control" || !maintenanceAuthorized(server)){
        server.send(403,"text/plain; charset=utf-8","Lokale Website und Wartungsschlüssel erforderlich.");return false;
    }
    return true;
}
bool controlSample(const ControlSpec& spec,float& value,uint32_t& at) {
    for(const auto& metric:heatingMetrics)if(metric.address==spec.address){
        at=epochAt(metric.receivedAt);value=metric.value;return metric.fresh(millis());
    }
    if(spec.expert){
        bool valid=false;
        xSemaphoreTake(readingsLock,portMAX_DELAY);
        for(int i=0;i<codingCount;++i)if(codingRegisters[i].address==spec.address){
            const auto sample=uartReader.codes[i];value=sample.value;at=epochAt(sample.at);
            valid=uartReader.profileMask && sample.at && millis()-sample.at<=1800000;
            break;
        }
        xSemaphoreGive(readingsLock);
        return valid;
    }
    at=0;return false;
}
void controlStatus() {
    String json="{\"writes_enabled\":false,\"mode\":\"simulation_only\",\"controls\":[";
    for(size_t i=0;i<sizeof(controlSpecs)/sizeof(controlSpecs[0]);++i){
        const auto& spec=controlSpecs[i];float current=0;uint32_t at=0;
        const bool valid=controlSample(spec,current,at);
        if(i)json+=',';
        char part[360],v[32]="null";
        if(valid)snprintf(v,sizeof v,"%.4f",current);
        snprintf(part,sizeof part,"{\"key\":\"%s\",\"name\":\"%s\",\"unit\":\"%s\",\"address\":\"0x%04X\","
            "\"minimum\":%.1f,\"maximum\":%.1f,\"step\":%.1f,\"expert\":%s,\"value\":%s,\"at\":%lu}",
            spec.key,spec.name,spec.unit,spec.address,spec.minimumTenths/10.,spec.maximumTenths/10.,spec.stepTenths/10.,
            spec.expert?"true":"false",v,(unsigned long)at);
        json+=part;
    }
    server.sendHeader("Cache-Control","no-store");server.send(200,"application/json; charset=utf-8",json+"]}");
}
void controlPreview() {
    if(!controlPostAllowed())return;
    const auto* spec=findControl(server.arg("key").c_str());
    const String text=server.arg("tenths");const int value=text.toInt();
    if(!spec || text.length()>8 || String(value)!=text || !validControlValue(*spec,value)){
        server.send(400,"text/plain; charset=utf-8","Unbekannte Einstellung, Wertebereich oder Schrittweite ungültig.");return;
    }
    if(server.arg("confirmation")!="SIMULIEREN"){
        server.send(400,"text/plain","Simulationsbestätigung fehlt.");return;
    }
    if(spec->expert && server.arg("expert_confirmation")!="EXPERTE"){
        server.send(400,"text/plain","Zusätzliche Expertenbestätigung fehlt.");return;
    }
    float before=0;uint32_t at=0;const bool known=controlSample(*spec,before,at);
    const auto now=time(nullptr);
    char old[10]="";if(known)snprintf(old,sizeof old,"%.2f",before);
    // Explicitly distinct from real settings events and graph measurements.
    logCsv(now>=earliestValidTime?now:0,"control_sim",spec->key,value/10.0,spec->unit,old,millis());
    server.sendHeader("Cache-Control","no-store");
    server.send(200,"application/json","{\"simulated\":true,\"transmitted\":false,\"validated\":true}");
}
void registerControlRoutes() {
    server.on("/api/control",HTTP_GET,controlStatus);
    server.on("/api/control/preview",HTTP_POST,controlPreview);
    server.on("/api/control/apply",HTTP_POST,[]{
        if(!controlPostAllowed())return;
        server.send(423,"text/plain; charset=utf-8","Reale Schreibzugriffe sind in dieser Firmware gesperrt. Hardwaretest und ausdrückliche Freigabe fehlen.");
    });
}
