#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>
struct Memory{
 std::vector<uint8_t> data=std::vector<uint8_t>(65536);
 void check(uint32_t a,unsigned n){if(a%n||uint64_t(a)+n>data.size())throw std::runtime_error("address");}
 uint32_t load(uint32_t a,unsigned n){check(a,n);uint32_t v=0;for(unsigned i=0;i<n;i++)v|=uint32_t(data[a+i])<<(8*i);return v;}
 void store(uint32_t a,unsigned n,uint32_t v){check(a,n);for(unsigned i=0;i<n;i++)data[a+i]=uint8_t(v>>(8*i));}
};
