#pragma once
#include <vector>
#include <algorithm>
#include <cstdint>
#include <stdexcept>
struct Cache{std::vector<std::vector<uint32_t>> rows;unsigned ways,line;uint64_t hits=0,misses=0;
 Cache(unsigned s=64,unsigned w=2,unsigned l=32):rows(s),ways(w),line(l){if(!s||!w||!l)throw std::invalid_argument("geometry");}
 bool access(uint32_t a){auto b=a/line;auto& r=rows[b%rows.size()];auto i=std::find(r.begin(),r.end(),b);bool h=i!=r.end();if(h){hits++;r.erase(i);}else{misses++;if(r.size()==ways)r.erase(r.begin());}r.push_back(b);return h;}
};
