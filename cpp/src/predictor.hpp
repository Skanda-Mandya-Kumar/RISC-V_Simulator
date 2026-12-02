#pragma once
#include <vector>
#include <algorithm>
#include <cstdint>
#include <stdexcept>
struct Predictor{std::vector<int> table;uint64_t total=0,misses=0;explicit Predictor(unsigned n=256):table(n,1){if(!n)throw std::invalid_argument("size");}bool update(uint32_t pc,bool t){auto& c=table[(pc/4)%table.size()];bool p=c>=2;total++;misses+=p!=t;c=t?std::min(3,c+1):std::max(0,c-1);return p;}};
