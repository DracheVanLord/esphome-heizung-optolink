#pragma once
#include "schedule.h"
void scheduleStatus(){
    HeatingReader::ScheduleSample samples[28];unsigned device,revision;bool active,known;
    xSemaphoreTake(readingsLock,portMAX_DELAY);
    memcpy(samples,uartReader.schedules,sizeof samples);device=uartReader.device;revision=uartReader.revision;known=uartReader.profileMask!=0;active=uartReader.schedulesActive();
    xSemaphoreGive(readingsLock);
    String j=String("{\"device\":")+device+",\"revision\":"+revision+",\"profile_known\":"+(known?"true":"false")+",\"active\":"+(active?"true":"false")+",\"writes_enabled\":false,\"resolution_minutes\":10,\"max_phases\":4,\"groups\":[";
    for(unsigned g=0;g<4;++g){if(g)j+=',';j+='[';for(unsigned d=0;d<7;++d){
        if(d)j+=',';const auto& sample=samples[g*7+d];char hex[17]{};for(unsigned b=0;b<8;++b)sprintf(hex+b*2,"%02x",sample.bytes[b]);
        const bool fresh=known && sample.at && millis()-sample.at<2100000 && !sample.error;
        j+=String("{\"address\":")+scheduleAddress(g,d)+",\"at\":"+nullable(epochAt(sample.at))+",\"fresh\":"+(fresh?"true":"false")+",\"error\":"+(sample.error?"true":"false")+",\"raw\":"+(sample.at?String("\"")+hex+"\"":"null")+"}";
    }j+=']';}authJson(200,j+"]}");
}
void schedulePreview(){
    if(!adminAuthorized(server))return;
    const String group=server.arg("group"),day=server.arg("day");const int g=group.toInt(),d=day.toInt();uint8_t desired[8];
    if(group!=String(g) || day!=String(d) || g<0 || g>3 || d<0 || d>6 || !parseScheduleHex(server.arg("raw").c_str(),desired)){
        authJson(400,"{\"error\":\"Zeitplan ungültig: vier geordnete Phasen, 10-Minuten-Schritte, keine Überlappung. Mitternacht auf zwei Tage aufteilen.\"}");return;
    }
    HeatingReader::ScheduleSample prior;bool known;
    xSemaphoreTake(readingsLock,portMAX_DELAY);prior=uartReader.schedules[g*7+d];known=uartReader.profileMask!=0;xSemaphoreGive(readingsLock);
    if(!known || !prior.at || prior.error || millis()-prior.at>=2100000){authJson(409,"{\"error\":\"Zuerst einen aktuellen Wochenplan aus der bestätigten Regelung lesen.\"}");return;}
    char hex[17]{};for(unsigned i=0;i<8;++i)sprintf(hex+i*2,"%02x",prior.bytes[i]);
    if(server.arg("previous")!=hex){authJson(409,"{\"error\":\"Plan inzwischen geändert. Gerätewerte neu laden und Entwurf vergleichen.\"}");return;}
    if(server.arg("confirmation")!="SIMULIEREN"){authJson(400,"{\"error\":\"Bestätigung fehlt.\"}");return;}
    authJson(200,"{\"validated\":true,\"transmitted\":false,\"simulated\":true}");
}
void registerScheduleRoutes(){
    server.on("/api/schedules",HTTP_GET,scheduleStatus);
    server.on("/api/schedules/read",HTTP_POST,[]{if(!adminAuthorized(server))return;xSemaphoreTake(readingsLock,portMAX_DELAY);const bool ok=uartReader.requestSchedules();xSemaphoreGive(readingsLock);authJson(ok?202:409,ok?"{}":"{\"error\":\"Optolink beschäftigt oder Geräteprofil noch nicht bestätigt.\"}");});
    server.on("/api/schedules/preview",HTTP_POST,schedulePreview);
    server.on("/api/schedules/apply",HTTP_POST,[]{if(!adminAuthorized(server))return;authJson(423,"{\"error\":\"Keine Übertragung: Schreibtest und verifizierte Anlagenzuordnung fehlen.\"}");});
}
