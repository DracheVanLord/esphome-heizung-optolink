#pragma once
#include "archive_core.h"
#include "archive_metadata.h"
#include <memory>

namespace archive_view {
constexpr size_t keyCount=heatingMetricCount+6;
constexpr size_t statsOffset=sizeof(Header);
constexpr size_t partsOffset=statsOffset+keyCount*24*sizeof(Stats);
constexpr size_t rowsOffset=partsOffset+keyCount*3*sizeof(Stats);
union IndexScratch {
    Stats values[keyCount];
    CounterHour<256> sorted;
    IndexScratch(){} ~IndexScratch(){}
};
std::unique_ptr<IndexScratch> scratch;
std::atomic<bool> initialized{false};
std::atomic<bool> workerRunning{false};
uint32_t lastWorkerAttempt=0;
QueueHandle_t jobs=nullptr;
std::atomic<uint32_t> activeDay{0},progress{0},target{0},failedDay{0};
uint32_t queued[4]{};
portMUX_TYPE queueLock=portMUX_INITIALIZER_UNLOCKED;
struct BootSource {uint32_t boot,zero,last,bytes;};
ArchiveList<BootSource> boots;
ArchiveMap bootHashes,daySizes;
std::atomic<bool> manifestReady{false};
uint32_t readingDay=0; // Protected by diskLock; HTTP handlers are serialized.
struct CacheReader {
    uint32_t day=0;
    void hold(uint32_t value){day=value;readingDay=value;}
    ~CacheReader(){DiskGuard guard;if(day&&readingDay==day)readingDay=0;}
};
uint32_t bootHash(uint32_t day){DiskGuard guard;auto i=bootHashes.find(day);return i==bootHashes.end()?0:i->second;}
bool archiveMemoryAvailable(){
    return heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)>=16384&&
        heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)>=4096;
}
bool scanBoots(){
    File directory;ArchiveList<BootSource> found;ArchiveMap hashes,dates;
    {DiskGuard guard;if(!sdReady||sdMaintenance)return false;archiveIndexBusy=true;archiveManifestDirty=false;directory=SD.open("/logs");}
    struct Finish {
        File& directory;bool complete=false;
        ~Finish(){DiskGuard guard;directory.close();archiveIndexBusy=false;if(!complete)archiveManifestDirty=true;}
    } finish{directory};
    if(!directory)return false;
    if(directory)for(;;){
        if(!archiveMemoryAvailable())return false;
        String name;
        {DiskGuard guard;name=nextLogName(directory);if(!name.length())break;}
        if(name.length()==14&&name.endsWith(".csv")){
            const String date=name.substring(0,10)+"T00:00:00Z";const uint32_t day=parseUtc(date.c_str());
            if(day){DiskGuard guard;auto f=SD.open("/logs/"+name);if(f&&!dates.set(day,f.size()))return false;}
        }
        if(name.startsWith("boot-")&&name.endsWith(".csv")){
            const String id=name.substring(5,name.length()-4);const uint32_t number=strtoul(id.c_str(),nullptr,10);
            if(number&&id==String(number)){
                char text[512]{};uint32_t bytes=0;
                {DiskGuard guard;auto clock=SD.open("/logs/clock-"+id+".json",FILE_READ);
                    if(clock&&clock.size()<sizeof text){const size_t n=clock.size();if(clock.read((uint8_t*)text,n)!=n)return false;}
                    auto source=SD.open("/logs/"+name,FILE_READ);if(source)bytes=source.size();}
                uint32_t epoch=0,uptime=0;
                if(parseBootAnchor(text,epoch,uptime)){
                    const BootSource b{number,epoch-uptime,epoch,bytes};if(!found.push_back(b))return false;
                    for(uint32_t day=b.zero/daySeconds*daySeconds;day<=epoch/daySeconds*daySeconds;day+=daySeconds){
                        auto* hash=hashes.ensure(day);if(!hash)return false;if(!*hash)*hash=2166136261u;
                        for(uint32_t v:{b.boot,b.zero,b.last,b.bytes})*hash=(*hash^v)*16777619u;
                    }
                }
            }
        }
        vTaskDelay(1);
    }
    for(const auto& entry:hashes)if(!dates.count(entry.first)&&!dates.set(entry.first,0))return false;
    {DiskGuard guard;boots.swap(found);bootHashes.swap(hashes);daySizes.swap(dates);manifestReady=true;finish.complete=true;}
    return true;
}

String keyName(unsigned k){
    if(k<heatingMetricCount){char s[8];snprintf(s,sizeof s,"0x%04X",heatingMetrics[k].address);return s;}
    const char* names[]={"GPIO4","GPIO27","room_temperature","room_humidity","room_battery","burner_rate_lph"};
    return k<keyCount?String(names[k-heatingMetricCount]):String();
}
int keyOf(const char* source,const char* key){
    if(!strcmp(source,"optolink") && strlen(key)==6 && key[0]=='0' && (key[1]=='x'||key[1]=='X')){
        char* end=nullptr;const auto addr=strtoul(key+2,&end,16);
        if(!end||*end)return -1;
        for(unsigned i=0;i<heatingMetricCount;++i)if(heatingMetrics[i].address==addr)return i;
    }
    if(!strcmp(source,"ds18b20")){
        if(!strcmp(key,"probe_gpio4"))return heatingMetricCount;
        if(!strcmp(key,"probe_gpio27"))return heatingMetricCount+1;
    }
    if(!strcmp(source,"govee")){
        const char* names[]={"room_temperature","room_humidity","room_battery"};
        for(unsigned i=0;i<3;++i)if(!strcmp(key,names[i]))return heatingMetricCount+2+i;
    }
    return !strcmp(source,"monitor")&&!strcmp(key,"burner_rate_lph")?int(keyCount-1):-1;
}
bool runtimeKey(unsigned k){return k<heatingMetricCount && heatingMetrics[k].address==0x08A7;}
bool stateKey(unsigned k){
    if(k>=heatingMetricCount)return false;
    return heatingMetrics[k].binary() || heatingMetrics[k].address==0x3301 || heatingMetrics[k].address==0x2301;
}
int counterIndex(unsigned key){if(key>=heatingMetricCount)return -1;switch(heatingMetrics[key].address){case 0x088A:return 0;case 0x08A7:return 1;case 0x7574:return 2;default:return -1;}}
String sourcePath(uint32_t day){time_t t=day;tm utc{};gmtime_r(&t,&utc);char p[36];strftime(p,sizeof p,"/logs/%Y-%m-%d.csv",&utc);return p;}
String cachePath(uint32_t day){return "/logs/.view-v1/"+String(day)+".bin";}
bool readAt(File& file,size_t offset,void* bytes,size_t length){
    auto* out=static_cast<uint8_t*>(bytes);
    while(length){const size_t n=std::min(length,size_t(512));
        {DiskGuard guard;if(!sdReady||sdMaintenance||!file.seek(offset)||file.read(out,n)!=n)return false;}
        offset+=n;out+=n;length-=n;delay(1);
    }return true;
}
bool writeAt(File& file,size_t offset,const void* bytes,size_t length){
    auto* in=static_cast<const uint8_t*>(bytes);
    while(length){const size_t n=std::min(length,size_t(512));
        {DiskGuard guard;if(!sdReady||sdMaintenance||!file.seek(offset)||file.write(in,n)!=n)return false;}
        offset+=n;in+=n;length-=n;vTaskDelay(1);
    }return true;
}
bool valid(const Header& h,File& file,uint32_t day){return h.signature==magic&&h.format==version&&h.day==day&&h.keys==keyCount&&file.size()==rowsOffset+size_t(h.rows)*sizeof(Row);}

bool build(uint32_t day){
    if(!scratch)return false;
    File source,cache;Header h{};uint32_t size=0;
    {
        DiskGuard guard;
        if(!sdReady||sdMaintenance)return false;
        archiveIndexBusy=true;
        if(!SD.exists("/logs/.view-v1")&&!SD.mkdir("/logs/.view-v1"))return false;
        source=SD.open(sourcePath(day),FILE_READ);if(!source&&!bootHash(day))return false;size=source?source.size():0;
        cache=SD.open(cachePath(day),"r+");
    }
    target=size;progress=0;
    const uint32_t bootVersion=bootHash(day);
    const bool reusable=cache&&readAt(cache,0,&h,sizeof h)&&valid(h,cache,day)&&h.sourceBytes<=size&&h.bootHash==bootVersion;
    if(!reusable){
        {DiskGuard guard;cache.close();cache=SD.open(cachePath(day),"w+");}
        if(!cache)return false;
        uint8_t zeros[512]{};
        for(size_t at=0;at<rowsOffset;at+=sizeof zeros)if(!writeAt(cache,at,zeros,std::min(sizeof zeros,rowsOffset-at)))return false;
        h=Header{};h.day=day;h.keys=keyCount;h.bootHash=bootVersion;
    }
    uint32_t previousCounters[3];std::copy(std::begin(h.counterRows),std::end(h.counterRows),previousCounters);
    new(scratch->values) Stats[keyCount];
    auto* hourly=scratch->values;
    // State edges only need the latest state, not three full statistics for
    // every key. Recreate day parts from the saved hourly statistics below.
    float lastState[keyCount]{};uint32_t lastStateAt[keyCount]{};
    if(reusable)for(unsigned k=0;k<keyCount;++k)if(stateKey(k))for(unsigned p=0;p<3;++p){
        Stats saved;
        if(!readAt(cache,partsOffset+(k*3+p)*sizeof(Stats),&saved,sizeof saved))return false;
        if(saved.count&&saved.lastAt>=lastStateAt[k]){lastState[k]=saved.last;lastStateAt[k]=saved.lastAt;}
    }
    h.signature=0;if(!writeAt(cache,0,&h,sizeof h))return false;
    int hour=-1;
    bool visited[24]{};if(reusable)std::fill(std::begin(visited),std::end(visited),true);
    auto saveHour=[&](){
        if(hour<0)return true;
        for(unsigned k=0;k<keyCount;++k)
            if(hourly[k].count&&!writeAt(cache,statsOffset+(k*24+hour)*sizeof(Stats),hourly+k,sizeof(Stats)))return false;
        return true;
    };
    char line[256];size_t used=0;bool tooLong=false;
    uint8_t input[1024];Row output[64];size_t outputCount=0;
    auto flush=[&](){if(!outputCount)return true;
        if(!writeAt(cache,rowsOffset+size_t(h.rows-outputCount)*sizeof(Row),output,outputCount*sizeof(Row)))return false;
        outputCount=0;return true;
    };
    auto accept=[&](Row row,bool fromBoot=false){
        if(row.t<day||row.t>=day+daySeconds)return true;
        const int next=(row.t-day)/3600;
        if(next!=hour){
            if(!saveHour())return false;hour=next;
            if(visited[hour]){
                for(unsigned k=0;k<keyCount;++k)
                    if(!readAt(cache,statsOffset+(k*24+hour)*sizeof(Stats),hourly+k,sizeof(Stats)))return false;
            }else{std::fill(hourly,hourly+keyCount,Stats{});visited[hour]=true;}
        }
        const auto& known=hourly[row.key];
        if(fromBoot&&known.count&&row.t>=known.firstAt&&row.t<=known.lastAt){
            for(size_t i=0;i<outputCount;++i)if(output[i].key==row.key&&output[i].t==row.t)return true;
            const auto bounds=h.hours[hour];const uint32_t end=std::min(bounds.end,uint32_t(h.rows-outputCount));Row saved[32];
            for(uint32_t offset=bounds.first;offset<end;){const size_t n=std::min(uint32_t(32),end-offset);
                if(!readAt(cache,rowsOffset+size_t(offset)*sizeof(Row),saved,n*sizeof(Row)))return false;
                for(size_t i=0;i<n;++i)if(saved[i].key==row.key&&saved[i].t==row.t)return true;offset+=n;
            }
        }
        if(stateKey(row.key)){
            if(!lastStateAt[row.key]||lastState[row.key]!=row.value)row.flags=1;
            if(row.t>=lastStateAt[row.key]){lastState[row.key]=row.value;lastStateAt[row.key]=row.t;}
        }
        hourly[row.key].add(row.t,row.value,runtimeKey(row.key));
        const int counter=counterIndex(row.key);if(counter>=0)++h.counterRows[counter];
        auto& bounds=h.hours[hour];bounds.first=std::min(bounds.first,h.rows);bounds.end=h.rows+1;
        output[outputCount++]=row;++h.rows;
        return outputCount!=64||flush();
    };
    uint32_t at=h.resumeBytes,complete=at;
    while(at<size){
        if(!archiveMemoryAvailable())return false;
        const size_t amount=std::min(size_t(size-at),sizeof input);
        if(!readAt(source,at,input,amount))return false;
        for(size_t i=0;i<amount;++i){
            const char c=input[i];
            if(c!='\n'){if(used+1<sizeof line)line[used++]=c;else tooLong=true;continue;}
            complete=at+i+1;line[used]=0;Row row{};
            if(!tooLong&&parseLine(line,row,keyOf)&&!accept(row))return false;
            used=0;tooLong=false;
        }
        at+=amount;progress=at;vTaskDelay(1);
    }
    if(!reusable){
        for(const auto& b:boots){if(b.zero>=day+daySeconds||b.last<day)continue;
            if(!archiveMemoryAvailable())return false;
            File f;{DiskGuard guard;f=SD.open("/logs/boot-"+String(b.boot)+".csv",FILE_READ);}if(!f)return false;
            size_t offset=0;used=0;tooLong=false;
            while(offset<b.bytes){if(!archiveMemoryAvailable())return false;
                const size_t n=std::min(size_t(b.bytes-offset),sizeof input);if(!readAt(f,offset,input,n))return false;
                for(size_t i=0;i<n;++i){const char c=input[i];if(c!='\n'){if(used+1<sizeof line)line[used++]=c;else tooLong=true;continue;}
                    line[used]=0;Row r{};if(!tooLong&&parseLine(line,r,keyOf,b.zero)&&!accept(r,true))return false;used=0;tooLong=false;}
                offset+=n;
            }{DiskGuard guard;f.close();}
        }
    }
    if(!flush()||!saveHour())return false;
    for(unsigned k=0;k<keyCount;++k){
        if(!archiveMemoryAvailable())return false;
        Stats parts[3]{},saved;
        for(unsigned hour=0;hour<24;++hour){
            if(!readAt(cache,statsOffset+(k*24+hour)*sizeof(Stats),&saved,sizeof saved))return false;
            merge(parts[hour<22?0:hour-21],saved,runtimeKey(k));
        }
        if(!writeAt(cache,partsOffset+k*3*sizeof(Stats),parts,sizeof parts))return false;
    }
    // Reconstructed start measurements follow UTC rows. A full-day sort used
    // up to 48 KiB and could starve the Wi-Fi stack. Rebuild only unordered
    // counters in bounded hourly batches (3 KiB scratch), with explicit flags
    // if an unusually dense hour exceeds the supported batch size.
    for(unsigned key=0;key<heatingMetricCount;++key){const int counter=counterIndex(key);if(counter<0||!h.counterRows[counter])continue;
        // A Govee-only append cannot change any counter statistics. Preserve
        // their exact previous result instead of sorting the entire day again.
        if(reusable&&h.counterRows[counter]==previousCounters[counter])continue;
        Stats counterParts[3]{};
        if(!readAt(cache,partsOffset+key*3*sizeof(Stats),counterParts,sizeof counterParts))return false;
        bool unordered=false;for(const auto& part:counterParts)unordered|=bool(part.flags&1);
        if(!unordered)continue;
        auto* sorted=new(&scratch->sorted) CounterHour<256>;
        Stats hours[24]{};std::fill(std::begin(counterParts),std::end(counterParts),Stats{});Row rows[64];
        for(unsigned hour=0;hour<24;++hour){
            sorted->used=0;sorted->overflow=false;
            const auto bounds=h.hours[hour];if(bounds.first==UINT32_MAX)continue;
            for(uint32_t offset=bounds.first;offset<bounds.end;){const size_t n=std::min(uint32_t(64),bounds.end-offset);
                if(!archiveMemoryAvailable())return false;
                if(!readAt(cache,rowsOffset+size_t(offset)*sizeof(Row),rows,n*sizeof(Row)))return false;
                for(size_t i=0;i<n;++i)if(rows[i].key==key&&rows[i].t>=day+hour*3600&&rows[i].t<day+(hour+1)*3600)sorted->add(rows[i]);
                offset+=n;
            }
            hours[hour]=sorted->finish(runtimeKey(key));
            merge(counterParts[hour<22?0:hour-21],hours[hour],runtimeKey(key));
        }
        if(!writeAt(cache,statsOffset+key*24*sizeof(Stats),hours,sizeof hours))return false;
        if(!writeAt(cache,partsOffset+key*3*sizeof(Stats),counterParts,sizeof counterParts))return false;
    }
    h.sourceBytes=size;h.resumeBytes=complete;h.signature=magic;
    if(!writeAt(cache,0,&h,sizeof h))return false;
    {DiskGuard guard;cache.flush();cache.close();source.close();}
    return true;
}
void worker(void* manifestOnly){
    uint32_t day=0;
    if(manifestOnly){
        const bool ok=scanBoots();
        Serial.printf("SD-Index: Dateiliste bereit=%d\n",ok);
    }
    while(!manifestOnly&&manifestReady&&!archiveManifestDirty&&archiveMemoryAvailable()){
        if(xQueueReceive(jobs,&day,0)!=pdTRUE)break;
        if(!scratch){
            scratch.reset(new(std::nothrow) IndexScratch);
            Serial.printf("SD-Index: Arbeitsbereich=%u Bytes bereit=%d\n",unsigned(sizeof(IndexScratch)),bool(scratch));
        }
        for(;;){bool wait=false;
            {DiskGuard guard;if(sdMaintenance||!sdReady){failedDay=day;}else if(readingDay==day)wait=true;else{activeDay=day;archiveIndexBusy=true;}}
            if(!wait)break;vTaskDelay(pdMS_TO_TICKS(5));
        }
        if(activeDay==day){const bool ok=build(day);failedDay=ok?0:day;}
        {DiskGuard guard;activeDay=0;archiveIndexBusy=false;}
        portENTER_CRITICAL(&queueLock);for(auto& q:queued)if(q==day)q=0;portEXIT_CRITICAL(&queueLock);
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    scratch.reset();
    Serial.printf("SD-Index: Aufbereitung fertig, Stackreserve=%u Bytes; Boots=%u Tage=%u; Arbeitsbereich und Task werden freigegeben.\n",unsigned(uxTaskGetStackHighWaterMark(nullptr)),unsigned(boots.size()),unsigned(daySizes.size()));
    workerRunning=false;
    vTaskDelete(nullptr);
}
void tick(){
    if(!jobs||!bleStartFinished||workerRunning||!sdReady||sdMaintenance)return;
    if(manifestReady&&!archiveManifestDirty&&!uxQueueMessagesWaiting(jobs))return;
    const uint32_t now=millis();
    if(lastWorkerAttempt&&uint32_t(now-lastWorkerAttempt)<3000)return;
    lastWorkerAttempt=now;
    const bool manifestOnly=!manifestReady||archiveManifestDirty;
    const uint32_t stack=manifestOnly?4096:8192;
    // Keep room for packet buffers while the worker stack is active.
    // If memory is busy, leave the queued job intact and retry in the loop;
    // the small status/measurement routes stay available.
    if(heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<(manifestOnly?32768:40960)||
       heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<stack+512)return;
    bool expected=false;if(!workerRunning.compare_exchange_strong(expected,true))return;
    if(xTaskCreate(worker,"sd-view",stack,manifestOnly?reinterpret_cast<void*>(1):nullptr,0,nullptr)!=pdPASS)workerRunning=false;
}
void queue(uint32_t day){
    if(!jobs)return;
    bool add=false;
    portENTER_CRITICAL(&queueLock);
    bool found=activeDay==day;for(auto q:queued)if(q==day)found=true;
    if(!found)for(auto& q:queued)if(!q){q=day;add=true;break;}
    portEXIT_CRITICAL(&queueLock);
    if(add&&xQueueSendToFront(jobs,&day,0)!=pdTRUE){portENTER_CRITICAL(&queueLock);for(auto& q:queued)if(q==day)q=0;portEXIT_CRITICAL(&queueLock);}
}
bool parameter(const char* name,uint32_t& number,uint32_t minimum,uint32_t maximum){
    const String s=server.arg(name);char* end=nullptr;number=strtoul(s.c_str(),&end,10);
    return s.length()&&end&&!*end&&s==String(number)&&number>=minimum&&number<=maximum;
}
bool openReady(uint32_t& day,Header& h,File& cache,CacheReader& reader){
    if(!parameter("day",day,1704067200,4102358400)||day%daySeconds){server.send(400,"text/plain","UTC-Tag ungueltig");return false;}
    if(!manifestReady){server.send(202,"application/json","{\"preparing\":true,\"read\":0,\"bytes\":0}");return false;}
    uint32_t size=0;
    {
        DiskGuard guard;
        if(!sdReady||sdMaintenance){server.send(503,"text/plain","SD nicht bereit");return false;}
        const auto known=daySizes.find(day);
        const uint32_t now=time(nullptr);
        if(known!=daySizes.end()&&now>=day+2*daySeconds)size=known->second;
        else{
            auto source=SD.open(sourcePath(day),FILE_READ);
            if(!source&&!bootHash(day)){server.send(404,"application/json","{\"missing\":true}");return false;}size=source?source.size():0;
            source.close();
        }
        if(activeDay!=day){reader.hold(day);cache=SD.open(cachePath(day),FILE_READ);}
    }
    if(cache&&readAt(cache,0,&h,sizeof h)&&valid(h,cache,day)&&h.sourceBytes==size&&h.bootHash==bootHash(day)){
        if((server.hasArg("version")&&server.arg("version")!=String(h.sourceBytes))||(server.hasArg("boot")&&server.arg("boot")!=String(h.bootHash))){server.send(409,"text/plain","Index geaendert");return false;}
        return true;
    }
    if(!jobs){server.send(503,"text/plain","Leseindex-Task nicht verfuegbar");return false;}
    if(failedDay==day){failedDay=0;server.send(503,"text/plain","Historische Daten konnten noch nicht aufbereitet werden. Erneuter Versuch folgt.");return false;}
    {DiskGuard guard;cache.close();}queue(day);
    String s="{\"preparing\":true,\"read\":"+String(activeDay==day?progress.load():0)+",\"bytes\":"+String(size)+"}";
    server.sendHeader("Retry-After","1");server.send(202,"application/json",s);return false;
}
bool selected(unsigned key){
    const String requested=","+server.arg("keys")+",";
    return server.arg("keys").length()==0||requested.indexOf(","+String(key)+",")>=0;
}
bool range(uint32_t& from,uint32_t& until){
    if(!parameter("from",from,1704067200,4102444800)||!parameter("until",until,1704067201,4102444800)||from>=until){server.send(400,"text/plain","Zeitraum ungueltig");return false;}return true;
}
class JsonStream {
    char buffer[768];size_t used=0;
public:
    JsonStream(){server.setContentLength(CONTENT_LENGTH_UNKNOWN);server.send(200,"application/json","");}
    ~JsonStream(){flush();server.sendContent("");}
    void flush(){if(used){server.sendContent(buffer,used);used=0;}esp_task_wdt_reset();}
    void add(const char* s){const size_t n=strlen(s);if(used+n>sizeof buffer)flush();if(n>sizeof buffer)server.sendContent(s,n);else{memcpy(buffer+used,s,n);used+=n;}}
};
bool readHours(File& cache,unsigned key,Stats* hours){return readAt(cache,statsOffset+key*24*sizeof(Stats),hours,24*sizeof(Stats));}
bool partial(File& cache,const Header& h,unsigned key,unsigned hour,uint32_t from,uint32_t until,Stats& out,Stats* before=nullptr){
    const auto b=h.hours[hour];if(b.first==UINT32_MAX)return true;
    auto sorted=counterIndex(key)>=0?std::unique_ptr<Row[]>(new(std::nothrow) Row[256]):nullptr;
    if(counterIndex(key)>=0&&!sorted)return false;
    size_t sortedCount=0;
    Row rows[64];
    for(uint32_t at=b.first;at<b.end;){
        const size_t n=std::min(uint32_t(64),b.end-at);
        if(!readAt(cache,rowsOffset+size_t(at)*sizeof(Row),rows,n*sizeof(Row)))return false;
        for(size_t i=0;i<n;++i){const auto& r=rows[i];if(r.key!=key||r.t<h.day+hour*3600||r.t>=h.day+(hour+1)*3600)continue;
            if(r.t<from){if(before&&(!before->count||r.t>=before->lastAt)){*before=Stats{};before->add(r.t,r.value);}}
            else if(r.t<until){if(sorted){if(sortedCount>=256){out.flags|=1;continue;}sorted[sortedCount]=r;sorted[sortedCount].flags=sortedCount;++sortedCount;}
                else out.add(r.t,r.value,runtimeKey(key));}
        }at+=n;
    }
    if(sorted){std::sort(sorted.get(),sorted.get()+sortedCount,[](const Row& a,const Row& b){return a.t<b.t||(a.t==b.t&&a.flags<b.flags);});
        for(size_t i=0;i<sortedCount;++i)if(i+1==sortedCount||sorted[i+1].t!=sorted[i].t)out.add(sorted[i].t,sorted[i].value,runtimeKey(key));}
    return true;
}
void meta(){uint32_t day;Header h;CacheReader reader;File f;if(!openReady(day,h,f,reader))return;
    String s="{\"version\":1,\"bytes\":"+String(h.sourceBytes)+",\"bootHash\":"+String(h.bootHash)+",\"rows\":"+String(h.rows)+",\"keys\":[";
    for(unsigned k=0;k<keyCount;++k){if(k)s+=',';s+='"';s+=keyName(k);s+='"';}s+="],\"hours\":[";
    for(unsigned hour=0;hour<24;++hour){if(hour)s+=',';s+='[';s+=String(h.hours[hour].first);s+=',';s+=String(h.hours[hour].end);s+=']';}s+="]}";
    server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",s);
}
void summary(){uint32_t day,from,until;Header h;CacheReader reader;File f;if(!range(from,until)||!openReady(day,h,f,reader))return;
    String json;
    if(!json.reserve(1000)){server.send(503,"text/plain","Nicht genug Speicher fuer Zaehlerantwort");return;}
    json='[';bool comma=false;Stats hours[24];
    for(unsigned k=0;k<heatingMetricCount;++k){const auto a=heatingMetrics[k].address;if(a!=0x088A&&a!=0x08A7&&a!=0x7574)continue;
        if(!readHours(f,k,hours)){server.send(503,"text/plain","Zaehlerindex konnte nicht gelesen werden");return;}
        Stats values,before;
        for(unsigned hour=0;hour<24;++hour){const auto& s=hours[hour];if(!s.count)continue;const uint32_t begin=day+hour*3600,end=begin+3600;
            if(end<=from){before=Stats{};before.add(s.lastAt,s.last);}
            else if(begin>=from&&end<=until)merge(values,s,runtimeKey(k));
            else if(begin<until&&!partial(f,h,k,hour,from,until,values,&before)){server.send(503,"text/plain","Zaehlerabschnitt nicht lesbar");return;}
        }
        if(values.count&&values.firstAt==from){before=Stats{};before.add(values.firstAt,values.first);}
        char part[320];snprintf(part,sizeof part,"%s[\"0x%04X\",[%lu,%.12g],[%lu,%lu,%.12g,%lu,%.12g,%.12g,%lu,%lu]]",comma?",":"",a,
            (unsigned long)before.lastAt,double(before.last),(unsigned long)values.count,(unsigned long)values.firstAt,double(values.first),
            (unsigned long)values.lastAt,double(values.last),values.positive,(unsigned long)values.resets,(unsigned long)values.flags);
        if(!json.concat(part)){server.send(503,"text/plain","Zaehlerantwort nicht vollstaendig");return;}comma=true;
    }json+=']';server.send(200,"application/json",json);
}
void raw(){uint32_t day,cursor;Header h;CacheReader reader;File f;if(!parameter("cursor",cursor,0,UINT32_MAX)){server.send(400,"text/plain","Cursor ungueltig");return;}if(!openReady(day,h,f,reader))return;
    if(cursor>h.rows){server.send(409,"text/plain","Index geaendert");return;}
    const uint32_t end=std::min(h.rows,cursor+512);
    server.sendHeader("X-Next-Cursor",String(end));server.sendHeader("X-Source-Bytes",String(h.sourceBytes));
    server.sendHeader("Cache-Control","private, max-age=86400");
    const bool filtered=server.arg("keys").length()>0;
    server.setContentLength(filtered?CONTENT_LENGTH_UNKNOWN:size_t(end-cursor)*sizeof(Row));server.send(200,"application/octet-stream","");
    Row rows[64];
    bool keep[keyCount];for(unsigned k=0;k<keyCount;++k)keep[k]=selected(k);
    for(uint32_t at=cursor;at<end;){const size_t n=std::min(uint32_t(64),end-at);if(!readAt(f,rowsOffset+size_t(at)*sizeof(Row),rows,n*sizeof(Row)))break;
        size_t used=0;for(size_t i=0;i<n;++i)if(rows[i].key<keyCount&&keep[rows[i].key])rows[used++]=rows[i];
        if(used)server.sendContent(reinterpret_cast<char*>(rows),used*sizeof(Row));at+=n;esp_task_wdt_reset();
    }if(filtered)server.sendContent("");
}
void bins(){uint32_t day,from,until;Header h;CacheReader reader;File f;if(!range(from,until)||!openReady(day,h,f,reader))return;
    const bool coarse=server.arg("coarse")=="1";
    server.sendHeader("Cache-Control","private, max-age=86400");
    JsonStream json;json.add("[");bool comma=false;Stats hours[24];
    for(unsigned k=0;k<keyCount;++k){if(!selected(k))continue;
        auto emit=[&](uint32_t begin,const Stats& s,bool raw=false){if(!s.count)return;char p[320];
            snprintf(p,sizeof p,"%s[%u,%lu,%lu,%lu,%lu,%.10g,%.8g,%.8g,%.8g,%.8g,%.10g,%lu,%lu,%lu,%u]",comma?",":"",k,
                (unsigned long)begin,(unsigned long)s.count,(unsigned long)s.firstAt,(unsigned long)s.lastAt,s.sum/s.count,
                double(s.minimum),double(s.maximum),double(s.first),double(s.last),s.positive,(unsigned long)s.resets,(unsigned long)s.flags,(unsigned long)s.maxGap,raw?1:0);
            json.add(p);comma=true;};
        if(coarse&&!stateKey(k)&&counterIndex(k)<0){
            Stats parts[3];if(!readAt(f,partsOffset+k*3*sizeof(Stats),parts,sizeof parts))return;
            for(unsigned p=0;p<3;++p){const unsigned a=p==0?0:p+21,b=p==0?22:p+22;const uint32_t begin=day+a*3600,end=day+b*3600;
                if(begin>=until||end<=from)continue;
                if(begin>=from&&end<=until)emit(begin,parts[p]);
                else {if(!readHours(f,k,hours))return;
                    for(unsigned hour=a;hour<b;++hour){const uint32_t at=day+hour*3600;if(at>=until||at+3600<=from)continue;
                        Stats s;if(at>=from&&at+3600<=until)s=hours[hour];else if(!partial(f,h,k,hour,from,until,s))return;emit(at,s);}
                }
            }
        }else{
            if(!readHours(f,k,hours))return;
            for(unsigned hour=0;hour<24;++hour){const uint32_t at=day+hour*3600;if(at>=until||at+3600<=from)continue;
                Stats s;if(at>=from&&at+3600<=until)s=hours[hour];else if(!partial(f,h,k,hour,from,until,s))return;
                const uint32_t gap=k<heatingMetricCount?heatingMetrics[k].interval/1000*3+30:180;
                const bool discontinuous=s.maxGap>gap;
                if(!((stateKey(k)||counterIndex(k)>=0)&&discontinuous))emit(at,s);
                if(s.count&&((stateKey(k)&&(s.minimum!=s.maximum||discontinuous))||(counterIndex(k)>=0&&(s.resets||discontinuous)))){
                    const auto b=h.hours[hour];Row rows[64];
                    for(uint32_t offset=b.first;offset<b.end;){const size_t n=std::min(uint32_t(64),b.end-offset);
                        if(!readAt(f,rowsOffset+size_t(offset)*sizeof(Row),rows,n*sizeof(Row)))return;
                        for(size_t i=0;i<n;++i){const auto& r=rows[i];if(r.key==k&&((r.flags&1)||counterIndex(k)>=0||discontinuous)&&r.t>=std::max(at,from)&&r.t<std::min(at+3600,until)){
                            Stats edge;edge.add(r.t,r.value);emit(r.t,edge,true);}}
                        offset+=n;
                    }
                }
            }
        }
    }json.add("]");
}
void days(){
    if(!manifestReady){server.send(202,"application/json","{\"preparing\":true}");return;}
    {DiskGuard guard;if(!sdReady||sdMaintenance){server.send(503,"text/plain","SD nicht bereit");return;}}
    JsonStream json;json.add("[");bool comma=false;uint32_t cursor=0;
    for(;;){uint32_t day,bytes,boot;
        {DiskGuard guard;auto entry=daySizes.upper_bound(cursor);if(entry==daySizes.end())break;day=entry->first;bytes=entry->second;boot=bootHash(day);}
        char p[64];snprintf(p,sizeof p,"%s[%lu,%lu,%lu]",comma?",":"",(unsigned long)day,(unsigned long)bytes,(unsigned long)boot);json.add(p);comma=true;cursor=day;
    }json.add("]");
}
void begin(){
    jobs=xQueueCreate(4,sizeof(uint32_t));
    initialized=true;
    server.on("/api/archive/meta",HTTP_GET,meta);server.on("/api/archive/summary",HTTP_GET,summary);
    server.on("/api/archive/days",HTTP_GET,days);
    server.on("/api/archive/raw",HTTP_GET,raw);server.on("/api/archive/bins",HTTP_GET,bins);
}
}
