#pragma once
#include "bits.hpp"
#include <stdexcept>
inline uint32_t alu(unsigned f,uint32_t a,uint32_t b,bool alt=false){
 switch(f){case 0:return alt?a-b:a+b;case 1:return a<<(b&31);case 2:return sx(a,32)<sx(b,32);case 3:return a<b;case 4:return a^b;case 5:{unsigned n=b&31;return (a>>n)|((alt&&(a>>31)&&n)?(~uint32_t(0)<<(32-n)):0);}case 6:return a|b;case 7:return a&b;default:throw std::runtime_error("ALU");}
}
