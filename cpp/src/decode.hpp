#pragma once
#include "bits.hpp"
struct Decoded{
 uint32_t w,op,d,f,r,s,g;
 explicit Decoded(uint32_t x):w(x),op(x&127),d((x>>7)&31),f((x>>12)&7),r((x>>15)&31),s((x>>20)&31),g(x>>25){}
 int64_t i()const{return sx(w>>20,12);}
 int64_t st()const{return sx(((w>>25)<<5)|((w>>7)&31),12);}
 int64_t b()const{return sx(((w>>31)<<12)|(((w>>7)&1)<<11)|(((w>>25)&63)<<5)|(((w>>8)&15)<<1),13);}
 int64_t j()const{return sx(((w>>31)<<20)|(((w>>12)&255)<<12)|(((w>>20)&1)<<11)|(((w>>21)&1023)<<1),21);}
};
