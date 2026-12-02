class Cache:
    def __init__(self,sets=64,ways=2,line=32):
        if min(sets,ways,line)<1: raise ValueError('geometry')
        self.rows=[[] for _ in range(sets)]; self.ways=ways; self.line=line; self.hits=self.misses=0
    def access(self,a):
        b=a//self.line; r=self.rows[b%len(self.rows)]; h=b in r
        if h: self.hits+=1; r.remove(b)
        else:
            self.misses+=1
            if len(r)==self.ways: r.pop(0)
        r.append(b); return h
