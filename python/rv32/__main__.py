import sys,json
from .core import Core
c=Core()
with open(sys.argv[1]) as f:
    for i,w in enumerate(f.read().split()): c.mem.store(i*4,4,int(w,16))
c.run()
print(json.dumps(dict(registers=c.reg,pc=c.pc,retired=c.retired)))
