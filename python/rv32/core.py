from .bits import u32,sx
from . import decode as D
from .alu import alu
from .memory import Memory
class Core:
    def __init__(self):
        self.mem=Memory(); self.reg=[0]*32; self.pc=0; self.retired=0; self.halted=False
    def step(self):
        w=self.mem.load(self.pc,4); op,d,f,r,s,g=D.decode(w)
        a,b=self.reg[r],self.reg[s]; nxt=u32(self.pc+4); v=None
        if w in (0x73,0x100073): self.halted=True; return
        if op==0x33 and (g==0 or (g==32 and f in (0,5))): v=alu(f,a,b,g==32)
        elif op==0x13:
            if (f==1 and g!=0) or (f==5 and g not in (0,32)): raise ValueError('illegal shift')
            v=alu(f,a,D.i(w),f==5 and g==32)
        elif op==0x37: v=w&0xfffff000
        elif op==0x17: v=self.pc+(w&0xfffff000)
        elif op==0x6f: v=nxt; nxt=u32(self.pc+D.j(w))
        elif op==0x67 and f==0: v=nxt; nxt=u32(a+D.i(w))&~1
        elif op==0x63:
            if {0:a==b,1:a!=b,4:sx(a,32)<sx(b,32),5:sx(a,32)>=sx(b,32),6:a<b,7:a>=b}[f]: nxt=u32(self.pc+D.b(w))
        elif op==3:
            n={0:1,1:2,2:4,4:1,5:2}[f]; v=self.mem.load(u32(a+D.i(w)),n)
            if f<4: v=sx(v,n*8)
        elif op==0x23: self.mem.store(u32(a+D.s(w)),{0:1,1:2,2:4}[f],b)
        elif op==15 and f==0: pass
        else: raise ValueError('illegal instruction')
        if nxt%4: raise ValueError('misaligned target')
        if d and v is not None: self.reg[d]=u32(v)
        self.pc=nxt; self.retired+=1
    def run(self,limit=100000):
        for _ in range(limit):
            self.step()
            if self.halted: return
        raise RuntimeError('instruction limit')
