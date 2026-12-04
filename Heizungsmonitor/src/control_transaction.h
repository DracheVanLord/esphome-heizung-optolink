#pragma once
#include "schedule.h"
// Transport-independent, prepared for a future approved hardware adapter.
// Production firmware deliberately supplies no F4 adapter until field approval.
// Each operation executes once; no automatic retry or rollback.
enum class WriteResult { Denied, Invalid, ReadFailed, Changed, BackupFailed, WriteUncertain, ReadbackFailed, Mismatch, Verified };
struct ScheduleChange {unsigned group,day;uint8_t expected[8],desired[8];};
template<class Transport> WriteResult applyScheduleDay(Transport& io,const ScheduleChange& change,bool authorized,bool confirmed){
    if(!authorized || !confirmed || !io.profileApproved())return WriteResult::Denied;
    const auto addr=scheduleAddress(change.group,change.day);
    if(!addr || !validScheduleDay(change.desired))return WriteResult::Invalid;
    uint8_t before[8],after[8];
    if(!io.read(addr,before,8))return WriteResult::ReadFailed;
    if(memcmp(before,change.expected,8))return WriteResult::Changed;
    if(!io.backup(addr,before,change.desired,8))return WriteResult::BackupFailed;
    const bool ack=io.writeOnce(addr,change.desired,8);
    // Always try to observe the real state even when the ACK was lost.
    if(!io.read(addr,after,8)){io.record(addr,WriteResult::ReadbackFailed,nullptr);return WriteResult::ReadbackFailed;}
    const auto result=memcmp(after,change.desired,8)?WriteResult::Mismatch:ack?WriteResult::Verified:WriteResult::WriteUncertain;
    io.record(addr,result,after);return result;
}
