#include <cassert>
#include <cstdio>
#include <array>
#include "auth_core.h"
#include "control_transaction.h"
struct FakeTransport {
    bool approved=true,readOk=true,backupOk=true,ack=true,mismatch=false;
    int writes=0,reads=0,backups=0,records=0;
    uint8_t current[8]={0x2b,0x40,255,255,255,255,255,255};
    bool profileApproved(){return approved;}
    bool read(uint16_t,uint8_t* out,size_t n){++reads;memcpy(out,current,n);return readOk;}
    bool backup(uint16_t,const uint8_t*,const uint8_t*,size_t){++backups;return backupOk;}
    bool writeOnce(uint16_t,const uint8_t* desired,size_t n){++writes;if(!mismatch)memcpy(current,desired,n);return ack;}
    void record(uint16_t,WriteResult,const uint8_t*){++records;}
};
int main(){
    AdminSession s;s.active=true;s.created=s.touched=0xffff0000;
    assert(s.valid(0x10000));assert(!s.valid(uint32_t(s.touched+1200000)));
    s.touched=uint32_t(s.created+28799999);assert(s.valid(s.touched));assert(!s.valid(uint32_t(s.created+28800000)));
    assert(authEqual("abc","abc",3));assert(!authEqual("abc","abd",3));
    AuthThrottle throttle;assert(!throttle.wait(5));
    for(unsigned i=0;i<5;++i){throttle.start(i*3000);throttle.result(false,i*3000);}
    assert(throttle.wait(15000)==297000);assert(!throttle.wait(312000));
    throttle.result(true,312000);assert(!throttle.wait(314000));
    assert(scheduleAddress(0,0)==0x2000 && scheduleAddress(1,6)==0x3030);
    assert(scheduleAddress(2,0)==0x2100 && scheduleAddress(3,6)==0x2230);
    assert(!scheduleAddress(4,0) && !scheduleAddress(0,7));
    uint8_t raw[8];assert(parseScheduleHex("00c0ffffffffffff",raw));
    assert(!parseScheduleHex("00c1ffffffffffff",raw));assert(!parseScheduleHex("2b402c50ffffffff",raw));
    assert(!parseScheduleHex("ff00ffffffffffff",raw));assert(!parseScheduleHex("0006ffffffffffff",raw));
    ScheduleChange c{0,0,{0x2b,0x40,255,255,255,255,255,255},{0x30,0x48,255,255,255,255,255,255}};
    FakeTransport io;assert(applyScheduleDay(io,c,false,true)==WriteResult::Denied && !io.writes);
    io.approved=false;assert(applyScheduleDay(io,c,true,true)==WriteResult::Denied && !io.reads);
    io.approved=true;io.backupOk=false;assert(applyScheduleDay(io,c,true,true)==WriteResult::BackupFailed && !io.writes);
    io.backupOk=true;io.current[0]=0;assert(applyScheduleDay(io,c,true,true)==WriteResult::Changed && !io.writes);
    io={};io.mismatch=true;assert(applyScheduleDay(io,c,true,true)==WriteResult::Mismatch && io.writes==1 && io.records==1);
    io={};io.ack=false;assert(applyScheduleDay(io,c,true,true)==WriteResult::WriteUncertain && io.writes==1 && io.reads==2);
    io={};assert(applyScheduleDay(io,c,true,true)==WriteResult::Verified && io.writes==1 && io.reads==2);
    puts("Session expiry/wrap, throttle, schedule validation and single-write/readback preparation passed.");
}
