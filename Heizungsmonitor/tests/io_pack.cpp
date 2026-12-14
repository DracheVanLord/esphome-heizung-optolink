#include "packed_day.h"
#include <cstdio>
#include <cassert>
int main(int argc,char** argv){
    assert(argc==4);
    auto in=fopen(argv[2],"rb"),out=fopen(argv[3],"wb");
    assert(in&&out);
    DayEncoder encoder;
    auto put=[&](uint8_t v){return fputc(v,out)!=EOF;};
    uint32_t size=0,crc=0xffffffff;
    for(int c;(c=fgetc(in))!=EOF;){
        ++size;crc^=c;
        for(int i=0;i<8;i++)crc=(crc>>1)^((crc&1)?0xedb88320:0);
        assert(encoder.push(argv[1],c,put));
    }
    assert(!ferror(in)&&encoder.finish(put));
    for(unsigned i=0;i<4;i++)assert(put(size>>(i*8)));
    for(unsigned i=0;i<4;i++)assert(put(~crc>>(i*8)));
    fclose(in);assert(!fclose(out));
}
