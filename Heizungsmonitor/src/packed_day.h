#pragma once
#include <cstdint>
#include <cstring>

// P1: preserve original bytes including decimals, mixed units, UTF-8 and line endings.
// Never convert measurement values to floats. Dictionary slots contain suffixes after Z.
struct DayEncoder {
    struct Slot { uint8_t n=0,key=0;char data[64]; } slots[40]{};
    // Plan rows would otherwise evict the common sensor lines. Keep their
    // variable portion byte-exact and reference only identical earlier tails.
    struct Plan { char key[5],value[5];uint8_t length; } plans[112];
    unsigned planCount=0,nextPlan=0;
    char line[256];
    unsigned used=0,count=0,previous=0;
    template<class Put> bool push(const char* date,uint8_t byte,Put& put){
        line[used++]=char(byte);
        if(byte!='\n'&&used<sizeof line)return true;
        const unsigned n=used;used=0;
        auto raw=[&](){
            if(!put(255)||!put(uint8_t(n-1)))return false;
            for(unsigned i=0;i<n;++i)if(!put(line[i]))return false;
            return true;
        };
        if(n<24||n>84||memcmp(date,line,10)||line[10]!='T'||line[13]!=':'||
           line[16]!=':'||line[19]!='Z'||line[20]!=',')return raw();
        auto two=[&](unsigned i){
            if(line[i]<'0'||line[i]>'9'||line[i+1]<'0'||line[i+1]>'9')return 99;
            return (line[i]-'0')*10+line[i+1]-'0';
        };
        unsigned h=two(11),m=two(14),s=two(17);
        if(h>23||m>59||s>59)return raw();
        const unsigned t=h*3600+m*60+s;
        const char* tail=line+20;
        unsigned len=n-20,key=0,commas=0;
        while(key<len&&commas<3)if(tail[key++]==',')++commas;
        if(commas!=3)return raw();
        auto emitHeader=[&](uint8_t tag){
            if(!put(tag))return false;
            if(t-previous<255){if(!put(uint8_t(t-previous)))return false;}
            else if(!put(255)||!put(uint8_t(t))||!put(uint8_t(t>>8))||!put(uint8_t(t>>16)))return false;
            previous=t;
            return true;
        };
        constexpr char head[]=",optolink,plan_",end[]=".0000,raw_pair\n";
        constexpr unsigned start=sizeof head-1,number=start+8,minimum=number+sizeof end-1;
        if(len>minimum&&len<=minimum+5&&!memcmp(tail,head,start)&&
           tail[start+4]=='_'&&tail[start+5]=='p'&&tail[start+7]==','&&
           !memcmp(tail+len-(sizeof end-1),end,sizeof end-1)){
            const char k[]={tail[start],tail[start+1],tail[start+2],tail[start+3],tail[start+6]};
            const unsigned vlen=len-minimum;
            unsigned pos=nextPlan;
            for(unsigned n=0;n<planCount;++n){
                if(pos>=planCount)pos=0;
                if(!memcmp(plans[pos].key,k,5))break;
                ++pos;
            }
            if(pos>=planCount||memcmp(plans[pos].key,k,5)){
                if(planCount==112)return raw();
                pos=planCount++;
                memcpy(plans[pos].key,k,5);plans[pos].length=0;
            }
            nextPlan=pos+1;
            auto& entry=plans[pos];
            if(entry.length==vlen&&!memcmp(entry.value,tail+number,vlen))
                return emitHeader(uint8_t(128+pos));
            entry.length=vlen;memcpy(entry.value,tail+number,vlen);
            if(!emitHeader(240)||!put(pos)||!put(len))return false;
            for(unsigned i=0;i<len;++i)if(!put(tail[i]))return false;
            return true;
        }
        unsigned id=0;
        while(id<count&&(slots[id].key!=key||memcmp(slots[id].data,tail,key)))++id;
        if(id==40)return raw();
        Slot& slot=slots[id];unsigned prefix=0,suffix=0;
        while(prefix<len&&prefix<slot.n&&tail[prefix]==slot.data[prefix])++prefix;
        while(prefix+suffix<len&&prefix+suffix<slot.n&&tail[len-1-suffix]==slot.data[slot.n-1-suffix])++suffix;
        bool same=prefix==len&&len==slot.n;
        if(!emitHeader(uint8_t(id+(same?0:64))))return false;
        if(!same){
            if(!put(prefix)||!put(suffix)||!put(len-prefix-suffix))return false;
            for(unsigned i=prefix;i<len-suffix;++i)if(!put(tail[i]))return false;
            if(id==count)++count;
            slot.n=len;slot.key=key;memcpy(slot.data,tail,len);
        }
        return true;
    }
    template<class Put> bool finish(Put& put){
        if(!used)return true;
        if(!put(255)||!put(used-1))return false;
        for(unsigned i=0;i<used;++i)if(!put(line[i]))return false;
        return true;
    }
};
