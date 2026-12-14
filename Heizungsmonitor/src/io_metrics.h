#pragma once
#include <ff.h>
#include <esp_rom_crc.h>
#include <memory>
#include "io_range.h"
// The SD card is the only FatFs volume. LittleFS uses a different VFS.
struct LogDirectory {
    FF_DIR dir{};
    FILINFO info{};
    bool opened=false,failed=false;
    bool open(){DiskGuard lock;return opened=f_opendir(&dir,"0:/logs")==FR_OK;}
    bool next(){
        DiskGuard lock;
        if(!opened||f_readdir(&dir,&info)!=FR_OK){failed=true;return false;}
        return info.fname[0]!=0;
    }
    void close(){if(opened){DiskGuard lock;f_closedir(&dir);opened=false;}}
    ~LogDirectory(){close();}
};
struct IoMetrics{
    std::atomic<uint32_t> reads{0},readBytes{0},readUs{0},opens{0},openUs{0},seeks{0},seekUs{0};
    std::atomic<uint32_t> writeBytes{0},writeUs{0},lastWriteUs{0},sent{0},errors{0},hits{0},misses{0};
    std::atomic<uint32_t> maxCollectGap{0},maxLockUs{0},buildMs{0},scanMs{0},rows{0},retries{0};
    std::atomic<uint32_t> hz{0},qualified{0},active{0};
    uint32_t rates[4]{},randomUs[4]{},openProbe[4]{};
} io;
inline void peakIo(std::atomic<uint32_t>& dest,uint32_t n){
    uint32_t old=dest.load();while(old<n&&!dest.compare_exchange_weak(old,n)){}
}
inline File ioOpen(const String& path,const char* mode=FILE_READ){
    uint32_t start=micros();auto file=SD.open(path,mode);++io.opens;io.openUs+=micros()-start;return file;
}
inline size_t ioRead(File& f,uint8_t* buf,size_t n){
    uint32_t start=micros();size_t got=f.read(buf,n);io.readUs+=micros()-start;++io.reads;
    if(got<=n)io.readBytes+=got;
    if(got!=n)++io.errors;
    return got;
}
inline bool ioSeek(File& f,size_t pos){
    if(f.position()==pos)return true;
    uint32_t start=micros();bool ok=f.seek(pos);io.seekUs+=micros()-start;++io.seeks;
    if(!ok)++io.errors;
    return ok;
}
// Startup only. Compare the same read-only FAT file at all rates before
// allowing the first write. Time open, sequential and non-sequential reads separately.
inline void qualifyCard(){
    if(!sdReady||io.hz!=1000000)return;
    String path;
    {LogDirectory d;if(!d.open())return;
        while(d.next()){
            String name=d.info.fname;
            if(name.length()==14&&name.endsWith(".csv")&&d.info.fsize>=65536){
                path="/logs/"+name;break;
            }
        }
    }
    if(!path.length())return;
    std::unique_ptr<uint8_t[]> buffer(new(std::nothrow) uint8_t[4096]);
    if(!buffer)return;
    const uint32_t rates[]={1000000,4000000,10000000,20000000};
    uint32_t reference=0,best=0,refSize=0;
    auto mount=[](uint32_t hz){
        SD.end();sdReady=SD.begin(sdCsPin,SPI,hz,"/sd",6,false)&&SD.cardType()!=CARD_NONE;
        io.hz=sdReady?hz:0;return sdReady.load();
    };
    for(unsigned i=0;i<4;i++){
        if(i&&!mount(rates[i]))break;
        bool ok=true;
        for(unsigned pass=0;pass<2&&ok;pass++){
            uint32_t t=micros();File f=SD.open(path,FILE_READ);io.openProbe[i]+=micros()-t;
            if(!f||f.size()<65536){ok=false;break;}
            if(!i&&!pass)refSize=f.size();
            if(refSize!=f.size()){ok=false;break;}
            uint32_t crc=0,us=0;
            for(unsigned k=0;k<8;k++){
                t=micros();size_t got=f.read(buffer.get(),4096);us+=micros()-t;
                if(got!=4096){ok=false;break;}
                crc=esp_rom_crc32_le(crc,buffer.get(),4096);
            }
            if(us)io.rates[i]+=uint32_t(32768ULL*1000000/us)/2;
            for(uint32_t pos:{refSize-4096,refSize/2,8192u}){
                t=micros();
                if(!f.seek(pos)||f.read(buffer.get(),4096)!=4096){ok=false;break;}
                io.randomUs[i]+=micros()-t;
                crc=esp_rom_crc32_le(crc,buffer.get(),4096);
            }
            if(!i&&!pass)reference=crc;
            if(crc!=reference)ok=false;
            f.close();
        }
        Serial.printf("SD IO hz=%u open_us=%u seq_Bps=%u random4k_us=%u match=%u\n",rates[i],io.openProbe[i]/2,io.rates[i],io.randomUs[i]/6,ok);
        if(!ok)break;
        best=i;io.qualified=rates[i];
    }
    if(!sdReady||io.hz!=rates[best])mount(rates[best]);
    if(!sdReady)mount(1000000);
}
