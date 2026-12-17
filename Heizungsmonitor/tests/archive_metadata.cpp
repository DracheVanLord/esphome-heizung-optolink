#include "archive_metadata.h"
#include <cassert>
#include <map>

static int remaining=-1;
bool allow(){if(remaining<0)return true;if(!remaining)return false;--remaining;return true;}
int main(){
    {
        const uint32_t today=1797465600u;
        ArchiveMap stale;
        assert(stale.set(today-86400,1634));
        assert(stale.set(today-5*86400,12345));
        unsigned calls=0;
        auto currentFiles=[&](uint32_t day,uint32_t& bytes){
            ++calls;
            if(day==today){bytes=1100000;return true;}
            if(day==today-86400){bytes=1600000;return true;}
            return false;
        };
        assert(refreshRecentArchiveDays(stale,today+12*3600,currentFiles));
        assert(calls==3&&stale.size()==3);
        assert(stale.find(today)->second==1100000);
        assert(stale.find(today-86400)->second==1600000);
        assert(stale.find(today-5*86400)->second==12345);
        assert(!stale.count(today-2*86400));
        calls=0;
        assert(refreshRecentArchiveDays(stale,0,currentFiles)&&calls==0);
        ArchiveMap failed(allow);remaining=0;
        assert(!refreshRecentArchiveDays(failed,today,currentFiles));
        assert(failed.size()==0);remaining=-1;
    }
    ArchiveList<uint32_t> list(allow);
    for(unsigned i=0;i<150;++i)assert(list.push_back(i));
    unsigned n=0;for(auto value:list)assert(value==n++);assert(n==150);
    remaining=0;assert(!list.push_back(999));assert(list.size()==150);
    ArchiveList<uint32_t> replacement;assert(replacement.push_back(999));
    replacement.swap(list);assert(list.size()==1&&*list.begin()==999&&replacement.size()==150);
    replacement.clear();assert(replacement.begin()==replacement.end());
    ArchiveMap actual(allow);std::map<uint32_t,uint32_t> expected;
    remaining=-1;
    for(unsigned i=0;i<1500;++i){const auto key=(i*173)%367;assert(actual.set(key,i));expected[key]=i;}
    auto a=actual.begin();for(auto item:expected){assert(a!=actual.end());assert(a->first==item.first&&a->second==item.second);++a;}assert(a==actual.end());
    for(unsigned key=0;key<380;++key){
        auto aa=actual.find(key);auto ee=expected.find(key);assert((aa==actual.end())==(ee==expected.end()));
        aa=actual.upper_bound(key);ee=expected.upper_bound(key);assert((aa==actual.end())==(ee==expected.end()));
        if(ee!=expected.end())assert(aa->first==ee->first);
    }
    remaining=0;const auto count=actual.size();assert(!actual.set(999,12));assert(actual.size()==count&&!actual.count(999));
    assert(actual.set(5,42));assert(actual.find(5)->second==42); // Existing entries do not allocate.
    ArchiveMap staged(allow);assert(!staged.set(1,1));assert(staged.begin()==staged.end());
    remaining=2;assert(staged.set(9,99)&&staged.set(2,22));assert(!staged.set(7,77));
    // A failed staged snapshot leaves the published snapshot intact.
    assert(actual.find(5)->second==42&&!actual.count(999));
    remaining=-1;assert(staged.set(7,77));actual.swap(staged);
    assert(actual.size()==3&&actual.begin()->first==2&&actual.upper_bound(7)->first==9);
}
