#include <assert.h>
#include "stalled_network.h"
int main(){
    StalledNetwork state;
    for(uint32_t t=15000;t<30000;t+=5000)assert(!state.observe(t,t,true,0,10749));
    assert(state.observe(30000,30000,true,0,10749));
    for(uint32_t t=35000;t<75000;t+=5000){
        assert(!state.observe(t,t,true,1,10749));
        assert(!state.observe(t,t,false,0,10749));
        assert(!state.observe(t,500,true,0,10749));
        assert(!state.observe(t,t,true,0,0));
    }
    assert(!state.observe(80000,30000,true,0,123));
    assert(!state.observe(100000,50000,true,0,123));
    assert(!state.observe(105000,55000,true,0,123));
    assert(!state.observe(110000,60000,true,0,123));
    assert(state.observe(115000,65000,true,0,123));
    for(unsigned i=0;i<4;i++)assert(state.observe(0xfffff000u+i*5000,35000,true,0,123)==(i==3));
}
