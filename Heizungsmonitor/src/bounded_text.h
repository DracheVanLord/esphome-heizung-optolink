#pragma once
#include <cstddef>
#include <cstring>

// Non-owning, fail-closed text builder for the one shared main-loop TX buffer.
// Overflow never exposes a partial JSON document to a caller.
class BoundedText {
    char* bytes;
    size_t capacity, used=0;
    bool complete=true;
public:
    BoundedText(char* storage,size_t size):bytes(storage),capacity(size){if(size)bytes[0]=0;}
    void append(const char* text,size_t size){
        if(!complete)return;
        if(!capacity||size>=capacity-used){complete=false;return;}
        std::memcpy(bytes+used,text,size);used+=size;bytes[used]=0;
    }
    BoundedText& operator+=(const char* text){append(text,std::strlen(text));return *this;}
    BoundedText& operator+=(char ch){append(&ch,1);return *this;}
    BoundedText& operator=(const char* text){used=0;complete=true;if(capacity)bytes[0]=0;return *this+=text;}
    size_t length()const{return complete?used:0;}
    const char* c_str()const{return complete?bytes:"";}
};
