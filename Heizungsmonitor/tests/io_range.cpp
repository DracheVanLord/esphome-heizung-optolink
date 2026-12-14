#include "io_range.h"
#include <cassert>
#include <initializer_list>
int main(){
    ByteRange r{};
    for(auto h:{"bytes=5-9","bytes=5-","bytes=5-12","bytes=-5"}){
        assert(parseByteRange(h,10,r)&&r.first==5&&r.length==5);
    }
    for(auto h:{"bytes=-0","bytes=0-8,9-9","bytes=10-","bytes=5-4",
                "bytes=0-1 ","bytes=4294967296-","bytes=-","bytes=2","bytes=0-4294967296"}){
        assert(!parseByteRange(h,10,r));
    }
    assert(!parseByteRange("bytes=0-",0,r));
    assert(parseByteRange("bytes=-12",10,r)&&!r.first&&r.length==10);
    assert(parseByteRange("bytes=0-4294967295",UINT32_MAX,r)&&r.length==UINT32_MAX);
}
