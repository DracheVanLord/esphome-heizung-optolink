#pragma once
#include "packed_day.h"
extern std::atomic<uint32_t> freeMiB;
bool viewWorkerIdle();
struct PackJob {
    DayEncoder encoder;
    uint8_t input[2048],output[1024];
    File source,dest;
    String date,path,part;
    uint32_t size=0,read=0,crc=0,outSize=0,started=0;
    unsigned used=0;
    bool flush(){
        if(!used)return true;
        DiskGuard guard;
        if(dest.write(output,used)!=used)return false;
        outSize+=used;used=0;
        return true;
    }
    bool put(uint8_t b){
        output[used++]=b;
        return used<sizeof output||flush();
    }
    bool word(uint32_t n){
        for(int i=0;i<4;i++)if(!put(uint8_t(n>>(8*i))))return false;
        return true;
    }
    bool step(){
        if(!size||read>=size)return false;
        const size_t n=std::min(sizeof input,size_t(size-read));
        {DiskGuard lock;if(!sdReady||sdMaintenance||ioRead(source,input,n)!=n)return false;}
        crc=esp_rom_crc32_le(crc,input,n);
        auto emit=[&](uint8_t b){return put(b);};
        for(size_t i=0;i<n;++i)if(!encoder.push(date.c_str(),input[i],emit))return false;
        read+=n;
        if(read<size)return true;
        if(!encoder.finish(emit)||!word(size)||!word(crc)||!flush())return false;
        DiskGuard lock;
        source.close();dest.close();
        File test=SD.open(part,FILE_READ);
        bool ok=outSize>8&&test&&test.size()==outSize;test.close();
        return ok&&SD.rename(part,path);
    }
};
std::unique_ptr<PackJob> packing;
uint32_t lastPackMs=0,lastPackBytes=0,packFailedAt=0;
void packTick(){
    if(!packing)return;
    // Logging and TCP need headroom. Leave the source untouched on pressure.
    if(heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<12288&&
       uint32_t(millis()-packing->started)<15000)return;
    const bool ok=uint32_t(millis()-packing->started)<30000&&packing->step();
    if(ok&&packing->read<packing->size)return;
    DiskGuard lock;
    lastPackMs=millis()-packing->started;
    lastPackBytes=ok?packing->outSize:0;
    if(!ok){packFailedAt=millis();++io.errors;}
    packing.reset();sdExporting=false;
}
enum class PackState { Ready, Started, Busy, Original };
// Only the main loop starts jobs. A pack file is disposable; the source is read-only.
PackState packedFile(const String& date,File& file,size_t& left,bool background=false,bool cachedOnly=false){
    const time_t now=time(nullptr);tm utc{};gmtime_r(&now,&utc);
    char today[12];strftime(today,sizeof today,"%Y-%m-%d",&utc);
    if(date.length()!=10||date.compareTo(today)>=0||now<1704067200)return PackState::Original;
    const String name="/logs/"+date+".csv";
    FILINFO info{};
    DiskGuard guard;
    if(!sdReady||sdMaintenance||sdExporting)return PackState::Busy;
    if(name.length()!=20||f_stat(("0:"+name).c_str(),&info)!=FR_OK||
       info.fsize<65536||info.fsize>16777216)return PackState::Original;
    left=info.fsize;
    char path[80];
    const int n=snprintf(path,sizeof path,"/logs/.view-v1/%s-%u-%u.p3",date.c_str(),unsigned(left),
                         unsigned((uint32_t(info.fdate)<<16)|info.ftime));
    if(n<=0||size_t(n)>=sizeof path)return PackState::Original;
    if(SD.exists(path)){
        if(background)return PackState::Ready;
        file=ioOpen(path);left=file?file.size():0;
        return left>8?PackState::Ready:PackState::Original;
    }
    if(cachedOnly||freeMiB<64||(packFailedAt&&millis()-packFailedAt<60000))return PackState::Original;
    if(!viewWorkerIdle()||archiveIndexBusy||
       heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<34816)return PackState::Busy;
    if(!SD.exists("/logs/.view-v1")&&!SD.mkdir("/logs/.view-v1"))return PackState::Original;
    std::unique_ptr<PackJob> job(new(std::nothrow) PackJob);
    if(!job)return PackState::Busy;
    job->started=millis();job->date=date;job->path=path;job->part=job->path+".part";
    if(job->date!=date||job->path!=path||job->part.length()!=size_t(n)+5)return PackState::Busy;
    job->size=left;job->source=ioOpen(name);
    if(!job->source||job->source.size()!=left)return PackState::Original;
    job->dest=SD.open(job->part,"w");
    if(!job->dest)return PackState::Original;
    packing=std::move(job);sdExporting=true;
    return PackState::Started;
}
void prepareYesterday(){
    static uint32_t checked=0,last=0;
    const uint32_t ms=millis();
    if(ms<75000||ms-last<10000||!sdReady||sdMaintenance||sdExporting||!freeMiB)return;
    const time_t now=time(nullptr);
    if(now<1704153600||now%86400<120||checked==now/86400)return;
    if(!viewWorkerIdle()||archiveIndexBusy||uxQueueMessagesWaiting(csvQueue)||
       heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT)<36864)return;
    last=ms;
    const time_t prior=now-86400;tm utc{};gmtime_r(&prior,&utc);
    char date[12];strftime(date,sizeof date,"%Y-%m-%d",&utc);
    File unused;size_t bytes=0;
    if(packedFile(date,unused,bytes,true)!=PackState::Busy)checked=now/86400;
}
