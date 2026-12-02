#pragma once
#include "memory.hpp"
#include "decode.hpp"
#include "alu.hpp"
#include <array>
struct Core{
 Memory mem;std::array<uint32_t,32> reg{};uint32_t pc=0;uint64_t retired=0;bool halted=false;
 void step(){
 uint32_t w=mem.load(pc,4);Decoded q(w);auto a=reg[q.r],b=reg[q.s];uint32_t next=pc+4,v=0;bool write=true;
 if(w==0x73||w==0x100073){halted=true;return;}
 switch(q.op){
 case 0x33:if(q.g!=0&&!(q.g==32&&(q.f==0||q.f==5)))throw std::runtime_error("ALU");v=alu(q.f,a,b,q.g==32);break;
 case 0x13:if((q.f==1&&q.g!=0)||(q.f==5&&q.g!=0&&q.g!=32))throw std::runtime_error("shift");v=alu(q.f,a,uint32_t(q.i()),q.f==5&&q.g==32);break;
 case 0x37:v=w&0xfffff000;break;
 case 0x17:v=pc+(w&0xfffff000);break;
 case 0x6f:v=next;next=pc+uint32_t(q.j());break;
 case 0x67:if(q.f)throw std::runtime_error("jalr");v=next;next=(a+uint32_t(q.i()))&~1u;break;
 case 0x63:{write=false;bool t=false;switch(q.f){case 0:t=a==b;break;case 1:t=a!=b;break;case 4:t=sx(a,32)<sx(b,32);break;case 5:t=sx(a,32)>=sx(b,32);break;case 6:t=a<b;break;case 7:t=a>=b;break;default:throw std::runtime_error("branch");}if(t)next=pc+uint32_t(q.b());break;}
 case 3:{if(q.f==3||q.f>5)throw std::runtime_error("load");unsigned n=1u<<(q.f&3);v=mem.load(a+uint32_t(q.i()),n);if(q.f<4)v=uint32_t(sx(v,n*8));break;}
 case 0x23:if(q.f>2)throw std::runtime_error("store");mem.store(a+uint32_t(q.st()),1u<<q.f,b);write=false;break;
 case 15:if(q.f)throw std::runtime_error("fence");write=false;break;
 default:throw std::runtime_error("instruction");}
 if(next%4)throw std::runtime_error("target");if(write&&q.d)reg[q.d]=v;pc=next;retired++;
 }
 void run(){for(unsigned i=0;i<100000;i++){step();if(halted)return;}throw std::runtime_error("limit");}
};
