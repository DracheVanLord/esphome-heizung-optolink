#pragma once
#include "schedule.h"
void scheduleStatus(){
    HeatingReader::ScheduleSample samples[28];unsigned device,revision;bool active,known;
    xSemaphoreTake(readingsLock,portMAX_DELAY);
    memcpy(samples,uartReader.schedules,sizeof samples);device=uartReader.device;revision=uartReader.revision;known=uartReader.profileMask!=0;active=uartReader.schedulesActive();
    xSemaphoreGive(readingsLock);
    const uint32_t now=millis();uint32_t stamps[28];for(unsigned i=0;i<28;++i)stamps[i]=epochAt(samples[i].at);
    char block[768];size_t used=0,length=0;
    for(unsigned pass=0;pass<2;++pass){
        auto emit=[&](const char* text){const size_t n=strlen(text);if(!pass){length+=n;return;}
            if(used+n>sizeof block){server.sendContent(block,used);used=0;}
            memcpy(block+used,text,n);used+=n;};
        char part[256];snprintf(part,sizeof part,"{\"device\":%u,\"revision\":%u,\"profile_known\":%s,\"active\":%s,\"writes_enabled\":false,\"resolution_minutes\":10,\"max_phases\":4,\"groups\":[",device,revision,known?"true":"false",active?"true":"false");emit(part);
        for(unsigned g=0;g<4;++g){emit(g?",[":"[");for(unsigned d=0;d<7;++d){
            const unsigned i=g*7+d;const auto& sample=samples[i];char raw[20]="null",stamp[24]="null";
            if(sample.at){raw[0]='"';for(unsigned b=0;b<8;++b)sprintf(raw+1+b*2,"%02x",sample.bytes[b]);raw[17]='"';raw[18]=0;}
            if(stamps[i])snprintf(stamp,sizeof stamp,"%lu",(unsigned long)stamps[i]);
            const bool fresh=known&&sample.at&&now-sample.at<2100000&&!sample.error;
            snprintf(part,sizeof part,"%s{\"address\":%u,\"at\":%s,\"fresh\":%s,\"error\":%s,\"raw\":%s}",d?",":"",scheduleAddress(g,d),stamp,fresh?"true":"false",sample.error?"true":"false",raw);emit(part);
        }emit("]");}emit("]}");
        if(!pass){server.sendHeader("Cache-Control","no-store");server.setContentLength(length);server.send(200,"application/json; charset=utf-8","");}
    }if(used)server.sendContent(block,used);
}
void schedulePreview(){
    if(!adminAuthorized(server))return;
    const String group=server.arg("group"),day=server.arg("day");const int g=group.toInt(),d=day.toInt();uint8_t desired[8];
    if(group!=String(g) || day!=String(d) || g<int(firstScheduleGroup) || g>3 || d<0 || d>6 || !parseScheduleHex(server.arg("raw").c_str(),desired)){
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
