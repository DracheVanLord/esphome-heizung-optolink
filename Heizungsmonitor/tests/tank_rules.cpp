#include <cassert>
#include "tank_rules.h"
int main(){
 assert(tank::valid(7,220,0,0)&&tank::valid(7,0,0,0));
 assert(!tank::valid(7,10001,0,0)&&!tank::valid(7,220,1,0));
 uint32_t v=0;
 assert(tank::number("4294967295",v)&&v==UINT32_MAX);
 assert(!tank::number("4294967296",v)&&!tank::number("-5",v)&&!tank::number("1,2",v));
 assert(tank::valid(1,8300,8000,1500)&&!tank::valid(1,8000,8300,0));
 assert(tank::valid(2,0,8000,0)&&!tank::valid(2,10001,8000,0));
 assert(tank::valid(3,10,0,0)&&!tank::valid(3,0,0,0));
 assert(tank::valid(4,1,0,0)&&!tank::valid(4,0,0,0));
 assert(tank::valid(5,0,0,0)&&tank::valid(6,12345,0,0));
}
