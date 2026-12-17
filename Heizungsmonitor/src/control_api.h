#pragma once
#include "control_policy.h"

bool controlPostAllowed() {return adminAuthorized(server);}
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
    constexpr size_t count=sizeof(controlSpecs)/sizeof(controlSpecs[0]);
    struct Sample {float value;uint32_t at;bool valid;} samples[count]{};
    for(size_t i=0;i<count;++i)if(!unusedA1(controlSpecs[i].address))samples[i].valid=controlSample(controlSpecs[i],samples[i].value,samples[i].at);
    // Two passes over the same small snapshot avoid a large growing String
    // and a second full copy just to append the closing JSON delimiter.
    char block[768];size_t used=0,length=0;
    for(unsigned pass=0;pass<2;++pass){
      auto emit=[&](const char* text){const size_t n=strlen(text);if(!pass){length+=n;return;}
        if(used+n>sizeof block){server.sendContent(block,used);used=0;}
        memcpy(block+used,text,n);used+=n;};
      emit("{\"writes_enabled\":false,\"mode\":\"simulation_only\",\"controls\":[");
      bool emitted=false;
      for(size_t i=0;i<count;++i){
        if(unusedA1(controlSpecs[i].address))continue;
        const auto& spec=controlSpecs[i];const auto& sample=samples[i];
        char part[360],v[32]="null";
        if(sample.valid)snprintf(v,sizeof v,"%.4f",sample.value);
        snprintf(part,sizeof part,"%s{\"key\":\"%s\",\"name\":\"%s\",\"unit\":\"%s\",\"address\":\"0x%04X\","
            "\"minimum\":%.1f,\"maximum\":%.1f,\"step\":%.1f,\"expert\":%s,\"value\":%s,\"at\":%lu}",
            emitted?",":"",spec.key,spec.name,spec.unit,spec.address,spec.minimumTenths/10.,spec.maximumTenths/10.,spec.stepTenths/10.,
            spec.expert?"true":"false",v,(unsigned long)sample.at);
        emit(part);emitted=true;
      }
      emit("]}");
      if(!pass){server.sendHeader("Cache-Control","no-store");server.setContentLength(length);server.send(200,"application/json; charset=utf-8","");}
    }
    if(used)server.sendContent(block,used);
}
void controlPreview() {
    if(!controlPostAllowed())return;
    const auto* spec=findControl(server.arg("key").c_str());
    const String text=server.arg("tenths");const int value=text.toInt();
    if(!spec || unusedA1(spec->address) || text.length()>8 || String(value)!=text || !validControlValue(*spec,value)){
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
    // Explicitly distinct from real settings events and graph measurements.
    if(known)logCsv(now>=earliestValidTime?now:0,"control_sim_before",spec->key,before,spec->unit,"",millis());
    logCsv(now>=earliestValidTime?now:0,"control_sim",spec->key,value/10.0,spec->unit,"",millis());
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
