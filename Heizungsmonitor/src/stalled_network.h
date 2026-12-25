#pragma once
#include <stdint.h>

// Called only with fresh TCP snapshots from lwIP. No heap or extra RTOS task.
struct StalledNetwork {
    uint32_t first=0,previous=0;
    unsigned samples=0;
    void reset(){samples=0;}
    bool observe(uint32_t now,uint32_t idle,bool lowMemory,unsigned established,uint32_t queued){
        if(!lowMemory || established || !queued || idle<15000){reset();return false;}
        if(!samples || now-previous>12000){first=previous=now;samples=1;return false;}
        if(now-previous<3000)return false;
        previous=now;
        if(++samples>=4 && now-first>=15000){reset();return true;}
        return false;
    }
};
