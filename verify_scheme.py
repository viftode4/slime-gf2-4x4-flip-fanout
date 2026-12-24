# Independent check: a scheme file of lines "a b c" (hex bitmasks, a bit i*4+j, b bit j*4+k, c bit i*4+k)
# must sum over GF(2) to the 4x4 matmul tensor. Usage: python3 -I verify_scheme.py FILE
import sys
def load(fn):
    rows=[]
    for line in open(fn):
        if not line.strip() or line.startswith('#'): continue
        a,b,c=(int(x,16) for x in line.split()); rows.append((a,b,c))
    return rows
def check(rows):
    T={}
    for a,b,c in rows:
        for x in range(16):
            if not a>>x&1: continue
            for y in range(16):
                if not b>>y&1: continue
                for z in range(16):
                    if c>>z&1: T[(x,y,z)]=T.get((x,y,z),0)^1
    target={}
    for i in range(4):
        for j in range(4):
            for k in range(4):
                target[(i*4+j,j*4+k,i*4+k)]=1
    keys=set(T)|set(target)
    bad=[k for k in keys if T.get(k,0)!=target.get(k,0)]
    return len(bad)==0, len(rows), len(bad)
ok,r,nb=check(load(sys.argv[1]))
print(f"rank {r} verified={ok} mismatches={nb}")
