def u32(x): return x & 0xffffffff
def sx(x,n):
    x &= (1<<n)-1
    return (x^(1<<(n-1)))-(1<<(n-1))
