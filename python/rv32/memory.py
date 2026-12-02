class Memory:
    def __init__(self): self.data=bytearray(65536)
    def check(self,a,n):
        if a<0 or a+n>len(self.data) or a%n: raise ValueError('invalid address')
    def load(self,a,n):
        self.check(a,n); return int.from_bytes(self.data[a:a+n],'little')
    def store(self,a,n,v):
        self.check(a,n); self.data[a:a+n]=(v&((1<<(8*n))-1)).to_bytes(n,'little')
