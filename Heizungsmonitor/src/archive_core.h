#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace archive_view {
constexpr uint32_t magic=0x48564931, version=1, daySeconds=86400;
// Appending CSV records must not starve a reader waiting for a finished index.
struct FinishedIndex {
    uint32_t day=0,bytes=0;
    int64_t finishedUs=0;
    bool usable(uint32_t requested,uint32_t indexed,uint32_t current,int64_t nowUs)const{
        return day!=0&&requested==day&&indexed==bytes&&indexed<current&&
               nowUs>=finishedUs&&nowUs-finishedUs<45000000;
    }
};
inline bool parseBootAnchor(const char* json,uint32_t& epoch,uint32_t& uptime){
    auto space=[](char c){return c==' '||c=='\t'||c=='\r'||c=='\n';};
    auto number=[&](const char* key,uint32_t& value){
        const char* p=std::strstr(json,key);if(!p)return false;
        p+=std::strlen(key);
        while(space(*p))++p;
        if(*p++!=':')return false;
        while(space(*p))++p;
        if(*p<'0'||*p>'9')return false;
        char* end=nullptr;const auto n=std::strtoull(p,&end,10);
        if(n>UINT32_MAX||end==p)return false;
        while(space(*end))++end;
        if(*end!=','&&*end!='}')return false;
        value=uint32_t(n);return true;
    };
    return number("\"utc_epoch_s\"",epoch)&&number("\"uptime_s\"",uptime)&&
        epoch>=1704067200&&uptime<epoch&&epoch-uptime>=1704067200;
}
struct Stats {
    double sum=0, positive=0;
    uint32_t count=0, firstAt=0, lastAt=0, resets=0, flags=0,maxGap=0;
    float first=0,last=0,minimum=0,maximum=0;
    void add(uint32_t t,float value,bool runtime=false) {
        if(!std::isfinite(value))return;
        if(!count){firstAt=lastAt=t;first=last=minimum=maximum=value;}
        else {
            if(t<lastAt)flags|=1; // Never silently trust unordered counter deltas.
            else maxGap=std::max(maxGap,t-lastAt);
            const double delta=double(value)-last;
            if(delta<0)++resets;
            else if(runtime && delta>double(t>=lastAt?t-lastAt:0)/3600+.05)flags|=2;
            else positive+=delta;
            if(t<firstAt){firstAt=t;first=value;}
            if(t>=lastAt){lastAt=t;last=value;}
            minimum=std::min(minimum,value);maximum=std::max(maximum,value);
        }
        sum+=value;++count;
    }
};
inline void merge(Stats& a,const Stats& b,bool runtime=false) {
    if(!b.count)return;
    if(!a.count){a=b;return;}
    if(b.firstAt<a.lastAt)a.flags|=1;
    a.maxGap=std::max({a.maxGap,b.maxGap,b.firstAt>=a.lastAt?b.firstAt-a.lastAt:0});
    const double delta=double(b.first)-a.last;
    if(delta<0)++a.resets;
    else if(runtime && delta>double(b.firstAt>=a.lastAt?b.firstAt-a.lastAt:0)/3600+.05)a.flags|=2;
    else a.positive+=delta;
    a.positive+=b.positive;a.resets+=b.resets;a.flags|=b.flags;
    a.sum+=b.sum;a.count+=b.count;
    if(b.firstAt<a.firstAt){a.firstAt=b.firstAt;a.first=b.first;}
    if(b.lastAt>=a.lastAt){a.lastAt=b.lastAt;a.last=b.last;}
    a.minimum=std::min(a.minimum,b.minimum);a.maximum=std::max(a.maximum,b.maximum);
}
struct Row {uint32_t t;float value;uint16_t key,flags;};
static_assert(sizeof(Row)==12,"Archive row wire format");
// Reconstruct counters one hour at a time instead of reserving a complete
// day's samples. Overflow is explicit; original measurements remain on SD.
template<size_t Capacity> struct CounterHour {
    Row rows[Capacity];size_t used=0;bool overflow=false;
    void add(Row row){
        if(used==Capacity){overflow=true;return;}
        row.flags=used;rows[used++]=row;
    }
    Stats finish(bool runtime){
        std::sort(rows,rows+used,[](const Row& a,const Row& b){return a.t<b.t||(a.t==b.t&&a.flags<b.flags);});
        Stats out;
        for(size_t i=0;i<used;++i)if(i+1==used||rows[i+1].t!=rows[i].t)out.add(rows[i].t,rows[i].value,runtime);
        if(overflow)out.flags|=1;
        return out;
    }
};
struct Bounds {uint32_t first=UINT32_MAX,end=0;};
struct Header {
    uint32_t signature=0,format=version,day=0,keys=0,sourceBytes=0,rows=0;
    uint32_t bootHash=0,counterRows[3]{};
    uint32_t resumeBytes=0;
    Bounds hours[24]{};
};
inline bool leap(int y){return y%4==0 && (y%100!=0 || y%400==0);}
inline uint32_t parseUtc(const char* iso) {
    if(std::strlen(iso)!=20 || iso[4]!='-' || iso[7]!='-' || iso[10]!='T' || iso[13]!=':' || iso[16]!=':' || iso[19]!='Z')return 0;
    for(unsigned i=0;i<19;++i)if(i!=4&&i!=7&&i!=10&&i!=13&&i!=16 && (iso[i]<'0'||iso[i]>'9'))return 0;
    const int y=std::atoi(iso),m=std::atoi(iso+5),d=std::atoi(iso+8),h=std::atoi(iso+11),n=std::atoi(iso+14),s=std::atoi(iso+17);
    constexpr int lengths[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(y<2024||y>2099||m<1||m>12||d<1||d>lengths[m-1]+(m==2&&leap(y))||h>23||n>59||s>59)return 0;
    const auto leaps=[](int year){return (year-1)/4-(year-1)/100+(year-1)/400;};
    uint32_t days=365*(y-1970)+leaps(y)-leaps(1970)+d-1;
    for(int i=1;i<m;++i)days+=lengths[i-1]+(i==2&&leap(y));
    return days*86400u+h*3600u+n*60u+s;
}
// Operates on a bounded mutable CSV line; no Arduino String allocations.
template<class Key> bool parseLine(char* line,Row& row,Key keyOf,uint32_t bootZero=0) {
    char* fields[5]{};fields[0]=line;
    for(unsigned i=1;i<5;++i){
        char* comma=std::strchr(fields[i-1],',');
        if(!comma)return false;
        *comma=0;fields[i]=comma+1;
    }
    if(bootZero){char* end=nullptr;const auto uptime=std::strtoul(fields[0],&end,10);
        if(!*fields[0]||!end||*end||uptime>UINT32_MAX-bootZero)return false;
        row.t=bootZero+uptime;
    }else row.t=parseUtc(fields[0]);
    const int key=keyOf(fields[1],fields[2]);
    if(!row.t||key<0||!*fields[3])return false;
    char* end=nullptr;row.value=std::strtof(fields[3],&end);
    if(!end||*end||!std::isfinite(row.value))return false;
    row.key=uint16_t(key);row.flags=0;return true;
}
}
