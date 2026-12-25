#include "bounded_text.h"
#include <cassert>
#include <cstring>

int main(){
    char bytes[8];BoundedText text(bytes,sizeof bytes);
    text+="ab";text+='c';assert(text.length()==3&&!strcmp(text.c_str(),"abc"));
    text+="defg";assert(text.length()==7&&!strcmp(text.c_str(),"abcdefg"));
    text+='!';assert(!text.length()&&!strcmp(text.c_str(),""));
    text+="ignored";assert(!text.length());
    text="neu";assert(text.length()==3&&!strcmp(text.c_str(),"neu"));
    text="12345678";assert(!text.length());
    char utf8[16];BoundedText temperature(utf8,sizeof utf8);
    temperature+="20 °C";assert(!strcmp(temperature.c_str(),"20 °C"));
    BoundedText none(nullptr,0);none+="";assert(!none.length());
}
