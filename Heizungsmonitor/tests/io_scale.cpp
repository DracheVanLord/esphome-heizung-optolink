// Host-only, temporary file. No network or SD mount. Uses the firmware parser and reducers.
#include "archive_core.h"
#include <chrono>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace archive_view;
using Clock=std::chrono::steady_clock;
struct Hour { Stats temp; Row edges[2]; };
struct Slice { Stats temp; std::vector<uint32_t> transitions; };
int main(){
    FILE* raw=std::tmpfile();
    FILE* idx=std::tmpfile();
    assert(raw&&idx);
    std::vector<long> starts;
    for(unsigned h=0;h<730*24;++h){
        starts.push_back(ftell(raw));
        Hour bin{};
        for(unsigned m=0;m<60;++m){
            unsigned t=3600*h+60*m;
            if(m==19&&h%2)continue;
            auto emit=[&](unsigned dt,unsigned k,unsigned v){
                assert(fprintf(raw,"%u,test,%u,%u,u\n",t+dt,k,v)>0);
                if(k)bin.edges[dt-1]={1704067200+t+dt,float(v),1,0};
                else bin.temp.add(1704067200+t,float(v));
            };
            emit(0,0,15+(h+m)%12);
            if(m==7){emit(1,1,1);emit(2,1,0);}
        }
        assert(fwrite(&bin,sizeof bin,1,idx)==1);
    }
    fflush(raw);fflush(idx);
    puts("days,hours,method,cache,n,min_ms,median_ms,p95_ms,max_ms");
    for(int days:{1,7,30,90,365,730})for(int hours:{1,24,168,720,2160,8760,17520}){
        if(hours>days*24)continue;
        int first=days*24-hours;
        Slice reference;
        for(int indexed=0;indexed<2;++indexed){
            Slice cache;
            std::vector<double> times[2];
            for(int run=0;run<9;++run)for(int warm=0;warm<2;++warm){
                if(!warm)cache=Slice{};
                auto t=Clock::now();
                Slice s;
                if(warm)s=cache;
                else if(indexed){
                    assert(fseek(idx,long(first*sizeof(Hour)),SEEK_SET)==0);
                    for(int i=0;i<hours;++i){
                        Hour b;
                        assert(fread(&b,sizeof b,1,idx)==1);
                        merge(s.temp,b.temp);
                        for(auto r:b.edges)s.transitions.push_back((r.t-1704067200)*2+unsigned(r.value));
                    }
                }else{
                    assert(fseek(raw,starts[first],SEEK_SET)==0);
                    char line[128];
                    while(fgets(line,sizeof line,raw)){
                        Row r{};
                        assert(parseLine(line,r,[](const char*,const char* k){return k[0]-'0';},1704067200));
                        if(r.t>=1704067200+unsigned(days)*86400)break;
                        if(r.key)s.transitions.push_back((r.t-1704067200)*2+unsigned(r.value));
                        else s.temp.add(r.t,r.value);
                    }
                }
                times[warm].push_back(std::chrono::duration<double,std::milli>(Clock::now()-t).count());
                if(!warm)cache=s;
                if(!indexed&&!run&&!warm)reference=s;
                auto a=reference.temp,b=s.temp;
                assert(s.transitions.size()==size_t(hours)*2&&s.transitions==reference.transitions);
                assert(a.count==b.count&&a.sum==b.sum&&a.minimum==b.minimum&&a.maximum==b.maximum&&a.positive==b.positive&&a.first==b.first&&a.last==b.last&&a.maxGap==b.maxGap&&a.resets==b.resets);
            }
            for(int warm=0;warm<2;++warm){
                auto& v=times[warm];std::sort(v.begin(),v.end());
                printf("%d,%d,%s,%s,9,%.7f,%.7f,%.7f,%.7f\n",days,hours,indexed?"index":"csv",warm?"copy":"empty",v[0],v[4],v[8],v[8]);
            }
        }
    }
    fclose(raw);fclose(idx);
}
