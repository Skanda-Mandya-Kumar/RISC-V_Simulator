class Predictor:
    def __init__(self,n=256):
        self.table=[1]*n; self.total=self.misses=0
    def update(self,pc,taken):
        i=(pc//4)%len(self.table); p=self.table[i]>=2
        self.total+=1; self.misses+=p!=taken
        self.table[i]=min(3,self.table[i]+1) if taken else max(0,self.table[i]-1)
        return p
