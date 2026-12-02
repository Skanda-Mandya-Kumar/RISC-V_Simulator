#include "core.hpp"
#include <fstream>
#include <iostream>
#include <string>
int main(int argc,char** argv){try{if(argc!=2)throw std::runtime_error("usage: rv32 file.hex");std::ifstream f(argv[1]);if(!f)throw std::runtime_error("open");Core c;std::string w;uint32_t a=0;while(f>>w){c.mem.store(a,4,std::stoul(w,nullptr,16));a+=4;}c.run();std::cout<<"{\"registers\":[";for(unsigned i=0;i<32;i++){if(i)std::cout<<",";std::cout<<c.reg[i];}std::cout<<"],\"pc\":"<<c.pc<<",\"retired\":"<<c.retired<<"}\n";}catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}}
