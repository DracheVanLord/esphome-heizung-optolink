#pragma once
static uint32_t lastEventAt;
static String eventText;
void noteEvent(const char* message,const char* metric,int value) {
    // Avoid repeatedly writing the same fault to flash.
    if (eventText==message && millis()-lastEventAt<3600000) return;
    eventText=message; lastEventAt=millis();
    const unsigned slot=prefs.getUInt("eventseq",0);
    char key[12]; snprintf(key,sizeof(key),"event%u",slot%8);
    prefs.putString(key,String((unsigned long)time(nullptr))+" / Boot "+bootCount+" / "+message);
    prefs.putUInt("eventseq",slot+1);
    const auto stamp=time(nullptr);
    logCsv(stamp>=earliestValidTime?stamp:0,"system",metric,value,"","",millis());
}
void collectTask(void*) {
    esp_task_wdt_add(nullptr);
    for (;;) {
        xSemaphoreTake(readingsLock,portMAX_DELAY);
        uartReader.tick();
        sensor1.tick(offsets[0]); sensor2.tick(offsets[1]);
        logHardware(liveMetrics,sensor1,sensor2);
        static uint32_t planLogged[28]{};
        for(unsigned i=7*firstScheduleGroup;i<28;++i){
            const auto& sample=uartReader.schedules[i];
            if(sample.at && sample.at!=planLogged[i]){
                for(unsigned phase=0;phase<4;++phase){char key[24];snprintf(key,sizeof key,"plan_%04X_p%u",scheduleAddress(i/7,i%7),phase+1);
                    logCsv(sampleTimestamp(sample.at),"optolink",key,(sample.bytes[phase*2]<<8)|sample.bytes[phase*2+1],"raw_pair","",sample.at);
                }
                planLogged[i]=sample.at;
            }
        }
        xSemaphoreGive(readingsLock);
        recordRoom();
        if(collectorBeat)peakIo(io.maxCollectGap,millis()-collectorBeat.load());
        collectorBeat=millis(); esp_task_wdt_reset(); vTaskDelay(pdMS_TO_TICKS(5));
    }
}
void refreshView() {
    xSemaphoreTake(readingsLock,portMAX_DELAY);
    memcpy(heatingMetrics,liveMetrics,sizeof liveMetrics);
    hardwareProfileMask=uartReader.profileMask;
    heating.syncs=uartReader.syncs; heating.responses=uartReader.responses;
    heating.timeouts=uartReader.timeouts; heating.rejected=uartReader.rejected;
    heating.lastResponse=uartReader.lastResponse; heating.lastRejectedAt=uartReader.lastRejectedAt;
    heating.lastRejectedMetric=uartReader.lastRejectedMetric;
    probe1=sensor1; probe2=sensor2;
    xSemaphoreGive(readingsLock);
    if(millis()-probe1.receivedAt>35000) probe1.valid=false;
    if(millis()-probe2.receivedAt>35000) probe2.valid=false;
}
std::atomic<uint32_t> totalMiB{0},freeMiB{0};
// Preserve the pre-upgrade LittleFS history, including gaps in older SD logs.
bool archiveExistingRoomHistory(){
    const char* target="/logs/room-history-v1.bin";
    if(SD.exists(target))return true;
    if(!storageReady)return false;
    RoomFilesGuard lock;
    auto tmp=SD.open("/logs/room-history.tmp",FILE_WRITE);
    if(!tmp)return false;
    bool ok=true;
    for(int i:{1-activeSegment,activeSegment}){
        size_t remaining=segmentCounts[i]*sizeof(RoomPoint);
        if(!remaining)continue;
        auto src=LittleFS.open(segments[i],FILE_READ);
        uint8_t bytes[512];
        while(remaining){
            const size_t n=std::min(remaining,sizeof bytes);
            if(!src || src.read(bytes,n)!=n || tmp.write(bytes,n)!=n){ok=false;break;}
            remaining-=n;
        }
        if(!ok)break;
    }
    tmp.close();return ok && SD.rename("/logs/room-history.tmp",target);
}
void writeTask(void*) {
    esp_task_wdt_add(nullptr);
    CsvRecord row{}; bool pending=false; uint32_t lastMount=millis();
    uint32_t capacityChecked=0, anchorAttempt=0;
    bool anchorSaved=false,roomArchived=false;
    uint32_t roomArchiveAttempt=0;
    for (;;) {
        if (!pending) pending=xQueueReceive(csvQueue,&row,pdMS_TO_TICKS(250))==pdTRUE;
        if (!sdMaintenance && xSemaphoreTakeRecursive(diskLock,pdMS_TO_TICKS(100))==pdTRUE) {
            if (!sdMaintenance && !sdExporting && !archiveIndexBusy && !sdReady && millis()-lastMount>=60000) {
                lastMount=millis(); SD.end(); beginSdSpi(); mountSdCard();
            }
            if (!sdMaintenance && pending && sdReady && (!lastSdFailure || millis()-lastSdFailure>=30000)) {
                auto& stats=writes[sourceIndex(row.source)];
                if (writeCsv(row.stamp,row.source,row.key,row.value,row.unit,row.offset,row.relative)) {
                    if(row.channel<channelCount)recordingAck[row.channel]=millis();
                    ++stats.ok; stats.last=time(nullptr)>=earliestValidTime ? time(nullptr) : 0; pending=false;
                } else {++stats.failed; sdReady=false;}
            }
            const auto utc=time(nullptr);
            if(!roomArchived && sdReady && !sdMaintenance &&
               (!roomArchiveAttempt || millis()-roomArchiveAttempt>60000)){
                roomArchiveAttempt=millis();roomArchived=archiveExistingRoomHistory();
            }
            if(!anchorSaved && sdReady && !sdMaintenance && utc>=earliestValidTime &&
               (!anchorAttempt || millis()-anchorAttempt>60000)){
                anchorAttempt=millis();
                const String path="/logs/clock-"+String(bootCount)+".json";
                if(SD.exists(path))anchorSaved=true;
                else{
                    const String tmp=path+".tmp";
                    auto file=SD.open(tmp,FILE_WRITE);
                    char info[160];
                    const int n=snprintf(info,sizeof info,"{\"boot\":%lu,\"uptime_s\":%llu,\"utc_epoch_s\":%lu,\"reset_reason\":%u}",
                        (unsigned long)bootCount,(unsigned long long)(esp_timer_get_time()/1000000),(unsigned long)utc,(unsigned)esp_reset_reason());
                    const bool ok=file && n>0 && file.write((const uint8_t*)info,n)==(size_t)n;
                    file.close();
                    anchorSaved=ok && SD.rename(tmp,path);
                }
                if(anchorSaved)archiveManifestDirty=true;
            }
            if (!sdMaintenance && sdReady && (!capacityChecked || millis()-capacityChecked>600000)) {
                const uint64_t total=SD.totalBytes(), used=SD.usedBytes();
                totalMiB=total>>20; freeMiB=used<=total ? (total-used)>>20 : 0;
                capacityChecked=millis();
            }
            xSemaphoreGiveRecursive(diskLock);
        }
        writerBeat=millis(); esp_task_wdt_reset(); vTaskDelay(pdMS_TO_TICKS(pending?100:5));
    }
}
bool localPost() {
    if(!adminAuthorized(server))return false;
    if(server.header("X-Heizungsmonitor")=="settings" &&
       server.header("Origin")=="http://"+server.hostHeader()) return true;
    server.send(403,"text/plain","Lokales Dashboard erforderlich"); return false;
}
String nullable(uint32_t value){return value?String(value):String("null");}
uint32_t epochAt(uint32_t tick){return tick?sampleTimestamp(tick):0;}
String probeJson(const ProbeReading& p) {
    return String("{\"configured\":")+String(offsets[p.gpio==4?0:1].load()/10.0,1)+",\"raw\":"+(p.valid?String(p.raw,4):"null")+",\"value\":"+(p.valid?String(p.value,4):"null")+
        ",\"offset\":"+String(p.offsetTenths/10.0,1)+"}";
}
void systemReport() {
    BoundedText j(dashboardJsonBuffer,sizeof dashboardJsonBuffer);
    auto add=[&](const String& part){j.append(part.c_str(),part.length());};
    const uint32_t now=time(nullptr); const auto up=(uint32_t)(esp_timer_get_time()/1000000);
    const auto freeBytes=ESP.getFreeHeap(), minimum=ESP.getMinFreeHeap(), largest=ESP.getMaxAllocHeap();
    add(String("{\"version\":\"2.11.1\",\"boots\":")+bootCount+",\"up\":"+up+",\"reset\":"+esp_reset_reason());
    add(",\"bootUtc\":"+nullable(now>=earliestValidTime?now-up:0)+",\"wifi\":"+WiFi.status()+",\"disconnects\":"+wifiLosses.load());
    add(String(",\"rssi\":")+WiFi.RSSI()+",\"wifiBssid\":\""+WiFi.BSSIDstr()+"\",\"wifiChannel\":"+WiFi.channel());
    add(String(",\"heap\":")+freeBytes+",\"minHeap\":"+minimum+",\"largestHeapBlock\":"+largest);
    chipTemperature.append(j);
    j+=sdReady?",\"sd\":true":",\"sd\":false";
    j+=now>=earliestValidTime?",\"clock\":true":",\"clock\":false";
    add(String(",\"collectorAgeMs\":")+(millis()-collectorBeat.load())+
      ",\"writerAgeMs\":"+(millis()-writerBeat.load())+",\"queue\":"+uxQueueMessagesWaiting(csvQueue));
    add(",\"lastKW\":"+nullable(epochAt(heating.lastResponse))+",\"kwOk\":"+heating.responses+
      ",\"kwErrors\":"+(heating.timeouts+heating.rejected));
    add(",\"totalMiB\":"+nullable(sdReady?totalMiB.load():0)+",\"freeMiB\":"+(sdReady&&totalMiB?String(freeMiB.load()):String("null")));
    auto room=govee.latest();
    add(",\"lastGovee\":"+nullable(room.received && now>=earliestValidTime? now-(esp_timer_get_time()-room.received)/1000000:0));
    j+=",\"writes\":[";
    for(unsigned i=0;i<4;++i){auto& w=writes[i];if(i)j+=',';add("["+String(w.ok.load())+","+w.failed.load()+","+w.dropped.load()+","+nullable(w.last.load())+"]");}
    add("],\"probes\":["+probeJson(probe1)+","+probeJson(probe2)+"],\"events\":[");
    unsigned seq=prefs.getUInt("eventseq",0);
    for(unsigned i=0;i<8 && i<seq;++i){char k[12];snprintf(k,sizeof(k),"event%u",(seq-1-i)%8);if(i)j+=',';j+='"';add(prefs.getString(k));j+='"';}
    j+="]}";
    if(!j.length()){server.send(503,"text/plain","Status zu gross");return;}
    sendBuffer(server,"application/json",j.c_str(),j.length());
}
void calibration() {
    if(!localPost())return;
    String v=server.arg("tenths"), pin=server.arg("pin");
    int n=v.toInt();
    if((pin!="4" && pin!="27") || String(n)!=v || abs(n)>200){server.send(400,"text/plain","Offset ungueltig");return;}
    if(prefs.putInt(pin=="4"?"offset4":"offset27",n)!=sizeof(int)){server.send(503,"text/plain","NVS-Fehler");return;}
    offsets[pin=="4"?0:1]=n;
    const auto stamp=time(nullptr);
    logCsv(stamp>=earliestValidTime?stamp:0,"calibration_event",pin=="4"?"probe_gpio4_offset":"probe_gpio27_offset",n/10.0,"K","",millis());
    server.send(200,"application/json","{}");
}
// Only loopTask serializes this snapshot. No websocket/diagnostic send runs
// during serialization. Copy bytes to avoid alignment and aliasing assumptions.
String codingJson(bool* hasValues=nullptr) {
    static_assert(sizeof uartReader.codes <= sizeof dashboardJsonBuffer);
    if(hasValues)*hasValues=false;
    xSemaphoreTake(readingsLock,portMAX_DELAY);
    memcpy(dashboardJsonBuffer,uartReader.codes,sizeof uartReader.codes);
    bool active=uartReader.scanActive(); unsigned revision=uartReader.revision;
    const unsigned device=uartReader.device, mask=uartReader.profileMask, position=uartReader.scanPosition();
    const char* state=uartReader.scanState;
    xSemaphoreGive(readingsLock);
    String j;j.reserve(4400);
    j=String("{\"active\":")+(active?"true":"false")+",\"revision\":"+revision+
      ",\"device\":"+device+",\"profile\":\""+codingProfileName(mask)+"\",\"state\":\""+state+
      "\",\"position\":"+position+",\"supported\":[";
    for(int i=0;i<codingCount;++i){if(i)j+=',';j+=(!unusedA1(codingRegisters[i].address) && (codingRegisters[i].profiles&mask))?"true":"false";}
    j+="],\"values\":[";
    for(int i=0;i<codingCount;++i){if(i)j+=',';HeatingReader::CodeSample c;
        memcpy(&c,dashboardJsonBuffer+i*sizeof c,sizeof c);
        if(hasValues && c.at)*hasValues=true;
        j+="["+String(c.at?String(c.value):"null")+","+nullable(epochAt(c.at))+"]";}
    j+="]}";return j;
}
void previousCodes() {
    File snapshot;
    size_t remaining=0;
    bool available=false;
    bool found=false;
    {
        available=sdReady && !sdMaintenance;
        if(available){
            LogDirectory dir;
            if(!dir.open()){server.send(503,"text/plain","Verzeichnis nicht lesbar");return;}
            String newest;
            while(dir.next()){
                String name=dir.info.fname;
                if(name.startsWith("codes-") && name.endsWith(".json") && name.length()==21 && name>newest) newest=name;
            }
            if(dir.failed){server.send(503,"text/plain","Verzeichnis unvollstaendig");return;}
            dir.close();DiskGuard guard;
            found=newest.length()>0;
            if(found){
                snapshot=SD.open("/logs/"+newest);
                if(snapshot) remaining=snapshot.size();
            }
        }
    }
    if(!available){server.send(503,"text/plain","SD nicht bereit");return;}
    if(!found){server.send(200,"application/json","{}");return;}
    if(!remaining || remaining>16000){server.send(503,"text/plain","Stand nicht lesbar");return;}
    server.setContentLength(remaining);server.send(200,"application/json","");
    auto client=server.client();uint8_t buf[512];
    while(remaining){
        size_t n;
        {DiskGuard guard;n=snapshot.read(buf,std::min(remaining,sizeof buf));}
        if(!n || n>remaining || boundedTcpWrite(client,buf,n,httpWriteTimeoutMs)!=n)break;
        remaining-=n;
    }
}
bool archiveName(const String& name,const char* prefix,const char* suffix){
    const unsigned start=strlen(prefix),end=name.length()>=strlen(suffix)?name.length()-strlen(suffix):0;
    if(!name.startsWith(prefix) || !name.endsWith(suffix) || end<=start || end-start>10)return false;
    for(unsigned i=start;i<end;i++)if(!isDigit(name[i]))return false;
    return true;
}
void archiveInventory(){
    const String arg=server.arg("skip");
    const long skip=arg.toInt();
    if(skip<0 || String(skip)!=arg){server.send(400,"text/plain","Position ungueltig");return;}
    String json="{\"version\":\"2.11.1\",\"files\":[";bool more=false;unsigned visited=0, emitted=0;
    {
        LogDirectory dir;
        if(!sdReady || sdMaintenance||!dir.open()){server.send(503,"text/plain","SD nicht bereit");return;}
        while(dir.next()){
            if(visited>=unsigned(skip)+48){more=true;break;}
            if(visited++<unsigned(skip))continue;
            String n=dir.info.fname;
            if(n=="tank-v1.csv" || (n.length()==14 && n.endsWith(".csv") && n[4]=='-' && n[7]=='-') || archiveName(n,"codes-",".json") || archiveName(n,"boot-",".csv") || archiveName(n,"clock-",".json")){
                if(emitted++)json+=',';
                json+="[\""+n+"\","+String((unsigned long)dir.info.fsize)+"]";
            }
        }
        if(dir.failed){server.send(503,"text/plain","Verzeichnis unvollstaendig");return;}
    }
    json+="],\"next\":";json+=more?String(visited):String("null");json+="}";
    server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",json);
}
void archiveDocument(){
    String name=server.arg("name");
    if(!archiveName(name,"codes-",".json") && !archiveName(name,"clock-",".json")){
        server.send(400,"text/plain","Dateiname ungueltig");return;
    }
    File file;size_t left=0;
    {
        DiskGuard guard;
        if(!sdReady || sdMaintenance){server.send(503,"text/plain","SD nicht bereit");return;}
        file=SD.open("/logs/"+name,FILE_READ);
        if(!file){server.send(404,"text/plain","Datei fehlt");return;}
        left=file.size();
        if(!left || left>16000){server.send(422,"text/plain","Ungueltige Dokumentgroesse");return;}
    }
    server.sendHeader("Cache-Control","no-store");
    server.setContentLength(left);server.send(200,"application/json","");
    auto client=server.client();uint8_t bytes[512];
    while(left){
        size_t n;
        {DiskGuard guard;n=file.read(bytes,std::min(left,sizeof bytes));}
        if(!n || n>left || boundedTcpWrite(client,bytes,n,httpWriteTimeoutMs)!=n){
            ++io.errors;closeIncompleteClient(client);break;
        }
        left-=n;
    }
    {DiskGuard guard;file.close();}
}
void archivedRoom(){
    File f;size_t left=0;
    {DiskGuard guard;if(sdReady && !sdMaintenance)f=SD.open("/logs/room-history-v1.bin",FILE_READ);if(f)left=f.size();}
    if(!f){server.send(sdReady && !sdMaintenance?404:503,"text/plain","Kein SD-Raumarchiv");return;}
    server.setContentLength(left);server.send(200,"application/octet-stream","");
    auto client=server.client();uint8_t bytes[512];
    while(left){
        size_t n;{DiskGuard guard;n=f.read(bytes,std::min(left,sizeof bytes));}
        if(!n || n>left || boundedTcpWrite(client,bytes,n,httpWriteTimeoutMs)!=n)break;
        left-=n;
    }
}
#include "tank_rules.h"
void tankJournal(){
    server.sendHeader("Cache-Control","no-store");
    File file;size_t left=0;
    {
        DiskGuard guard;
        if(!sdReady||sdMaintenance){server.send(503,"text/plain","SD nicht bereit");return;}
        if(SD.exists(tank::path)){
            file=SD.open(tank::path,FILE_READ);
            if(!file){server.send(503,"text/plain","Tankbuch nicht lesbar");return;}
            left=file.size();
        }
    }
    if(!left){server.send(200,"text/plain","");return;}
    server.setContentLength(left);server.send(200,"text/plain","");
    auto client=server.client();uint8_t buf[512];
    while(left){
        size_t n;
        {DiskGuard guard;n=file.read(buf,std::min(left,sizeof buf));}
        if(!n||n>left||boundedTcpWrite(client,buf,n,httpWriteTimeoutMs)!=n){closeIncompleteClient(client);break;}
        left-=n;
    }
}
void saveTankEntry(){
    if(!localPost())return;
    uint32_t rev,at,kind,a,b,c;
    auto read=[](const char* key,uint32_t& value){return tank::number(server.arg(key).c_str(),value);};
    const uint32_t now=time(nullptr);
    if(now<earliestValidTime){server.send(503,"text/plain","Warte auf die Uhrzeit des ESP");return;}
    if(!read("rev",rev)||!read("at",at)||!read("kind",kind)||!read("a",a)||!read("b",b)||!read("c",c)||
       at<946684800||at>now+90||!tank::valid(kind,a,b,c)){
        server.send(400,"text/plain","Tankdaten oder Zeitpunkt ungültig");return;
    }
    char line[100];
    const int n=snprintf(line,sizeof line,"%u,%u,%u,%u,%u,%u\n",unsigned(now),unsigned(at),unsigned(kind),unsigned(a),unsigned(b),unsigned(c));
    DiskGuard guard;
    if(!sdReady||sdMaintenance||sdExporting){server.send(503,"text/plain","SD nicht bereit oder Export aktiv");return;}
    if(rev&&!SD.exists(tank::path)){server.send(409,"text/plain","Tankbuch geändert. Bitte neu laden.");return;}
    auto f=SD.open(tank::path,FILE_APPEND);
    if(!f){server.send(503,"text/plain","Tankbuch nicht beschreibbar");return;}
    if(f.size()!=rev){f.close();server.send(409,"text/plain","Tankbuch geändert. Bitte neu laden.");return;}
    const bool ok=f.write(reinterpret_cast<const uint8_t*>(line),n)==size_t(n);
    f.close();
    auto verify=SD.open(tank::path,FILE_READ);char check[100];
    if(!ok||!verify||verify.size()!=rev+n||!verify.seek(rev)||verify.read(reinterpret_cast<uint8_t*>(check),n)!=size_t(n)||memcmp(check,line,n)){
        server.send(503,"text/plain","Speicherung unbestätigt. Bitte Tankbuch neu laden.");return;
    }
    server.send(200,"application/json","{}");
}

void registerOperations() {
    server.on("/api/tank",HTTP_GET,tankJournal);
    server.on("/api/tank",HTTP_POST,saveTankEntry);
    noteEvent(("Start Reset "+String(esp_reset_reason())).c_str(),"reset_reason",esp_reset_reason());
    server.on("/api/system",HTTP_GET,systemReport);
    server.on("/api/calibrate",HTTP_POST,calibration);
    server.on("/api/oil-rate",HTTP_GET,[]{server.send(200,"application/json",nullable(oilRateHundredths.load()));});
    server.on("/api/oil-rate",HTTP_POST,[]{
        if(!localPost())return;
        const String input=server.arg("hundredths");const int n=input.toInt();
        if(input!=String(n) || n<1 || n>10000){server.send(400,"text/plain","Durchsatz ungueltig");return;}
        if(prefs.putInt("oil_lph100",n)!=sizeof(int)){server.send(503,"text/plain","NVS-Fehler");return;}
        oilRateHundredths=n;
        const auto utc=time(nullptr);
        logCsv(utc>=earliestValidTime?utc:0,"monitor","burner_rate_lph",n/100.0,"l/h","",millis());
        server.send(200,"application/json","{}");
    });
    server.on("/api/codes",HTTP_GET,[]{server.send(200,"application/json",codingJson());});
    server.on("/api/codes",HTTP_POST,[]{
        if(!localPost())return;
        xSemaphoreTake(readingsLock,portMAX_DELAY); bool ok=uartReader.requestCodes();xSemaphoreGive(readingsLock);
        server.send(ok?202:409,"application/json","{}");
    });
    server.on("/api/codes/previous",HTTP_GET,previousCodes);
    server.on("/api/sd/inventory",HTTP_GET,archiveInventory);
    server.on("/api/sd/document",HTTP_GET,archiveDocument);
    server.on("/api/sd/room-backup",HTTP_GET,archivedRoom);
    server.on("/api/codes/save",HTTP_POST,[]{
        if(!localPost())return;
        bool valid=false;String data=codingJson(&valid);
        auto t=time(nullptr);
        if(!valid || data.indexOf("\"active\":true")>=0 || t<earliestValidTime){server.send(409,"text/plain","Kein abgeschlossener Stand mit Messwerten und Uhrzeit");return;}
        DiskGuard guard;
        data.remove(data.length()-1); data+=",\"schema_version\":2,\"saved_at_epoch_s\":"+String((unsigned long)t)+",\"addresses\":[";
        for(int i=0;i<codingCount;++i){if(i)data+=',';data+=String(codingRegisters[i].address);}
        data+="]}";
        String path="/logs/codes-"+String((unsigned long)t)+".json";
        if(!sdReady || sdMaintenance || SD.exists(path)){server.send(409,"text/plain","SD nicht bereit oder Stand vorhanden");return;}
        auto tmp=SD.open(path+".tmp",FILE_WRITE);
        bool ok=tmp && tmp.print(data)==data.length();tmp.close();
        ok=ok && SD.rename(path+".tmp",path);
        server.send(ok?200:503,"text/plain",ok?path:String("SD-Schreibfehler"));
    });
}
