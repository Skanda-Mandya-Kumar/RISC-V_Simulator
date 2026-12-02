#pragma once
#include <cstdint>
inline int64_t sx(uint32_t x,unsigned n){uint64_t m=uint64_t(1)<<(n-1);return int64_t((uint64_t(x)&(2*m-1))^m)-int64_t(m);}
