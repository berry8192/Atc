import sys, math, glob, os
S='/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/planknob/res'
def load(n):
    d={}
    for l in open(f'{S}/{n}.txt'):
        p=l.split()
        if len(p)<4: continue
        d[p[0]]=(int(p[1]),int(p[2]),float(p[3]), int(p[4]) if len(p)>4 and p[4] else 0, int(p[5]) if len(p)>5 and p[5] else 0)
    return d
base=sys.argv[1]
B=load(base)
for n in sys.argv[2:]:
    if not os.path.exists(f'{S}/{n}.txt'): continue
    X=load(n)
    ks=[k for k in B if k in X]
    ds=[(X[k][1]-B[k][1])/1024 for k in ks]
    m=sum(ds)/len(ds); sd=math.sqrt(sum((d-m)**2 for d in ds)/(len(ds)-1)) if len(ds)>1 else 0
    se=sd/math.sqrt(len(ds))
    w=sum(1 for d in ds if d<0); l=sum(1 for d in ds if d>0)
    E=sum(X[k][0] for k in ks); tm=sum(X[k][2] for k in ks)/len(ks); tb=sum(B[k][2] for k in ks)/len(ks)
    fb=sum(X[k][4] for k in ks)
    print(f'{n:28s} n={len(ks):3d} d={m:+.4f} ±{se:.4f}  W/L={w}/{l}  E={E} fb={fb} mean={sum(X[k][1] for k in ks)/len(ks)/1024:.4f} time={tm:.3f} (base {tb:.3f})')
