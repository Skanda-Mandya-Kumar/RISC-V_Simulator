from .bits import u32,sx
def alu(f,a,b,alt=False):
    return u32([a-b if alt else a+b,a<<(b&31),int(sx(a,32)<sx(b,32)),int(a<u32(b)),a^b,(sx(a,32) if alt else a)>>(b&31),a|b,a&b][f])
