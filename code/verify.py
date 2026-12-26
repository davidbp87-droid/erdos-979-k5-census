#!/usr/bin/env python3
"""Independent checker: (1) recompute census in pure Python for X=10^12 and
compare with the C program's stored output for that bound;
(2) enumerate all representations of every listed multi>=3 value at X=10^13
by recursion over primes and check counts; (3) check hist/least consistency."""
import itertools, collections, sys
def primes(n):
    s=[True]*(n+1); s[0]=s[1]=False
    for i in range(2,int(n**.5)+1):
        if s[i]:
            for j in range(i*i,n+1,i): s[j]=False
    return [i for i,v in enumerate(s) if v]
def parse(path):
    d={'multi':{},'hist':{},'least':{}}
    for line in open(path):
        p=line.split()
        if p[0] in ('X','primes','tuples'): d[p[0]]=int(p[1])
        elif p[0]=='multi': d['multi'][int(p[1])]=int(p[2])
        elif p[0]=='hist': d['hist'][int(p[1])]=int(p[2])
        elif p[0]=='least': d['least'][int(p[1])]=int(p[2])
    return d
# (1) python census at 1e12
X=10**12; pw=[p**5 for p in primes(300) if p**5<X]
c=collections.Counter()
for t in itertools.combinations_with_replacement(pw,5):
    s=sum(t)
    if s<X: c[s]+=1
hist=dict(sorted(collections.Counter(c.values()).items()))
least={r:min(n for n,v in c.items() if v>=r) for r in range(1,max(c.values())+1)}
d12=parse('data/census_1e12.txt')
assert d12['tuples']==sum(c.values()) and d12['hist']==hist and d12['least']==least, '1e12 mismatch'
print('python census 1e12 agrees:',hist,least)
# (2)(3) main census
d=parse(sys.argv[1] if len(sys.argv)>1 else 'data/census_1e13.txt')
assert sum(m*v for m,v in d['hist'].items())==d['tuples']
assert d['multi']=={n:m for n,m in d['multi'].items() if m>=3}
pr=primes(400)
def reps(n):
    out=[]
    def rec(start,left,rem,acc):
        if left==0:
            if rem==0: out.append(tuple(acc))
            return
        for i in range(start,len(pr)):
            v=pr[i]**5
            if left*v>rem: break
            acc.append(pr[i]); rec(i,left-1,rem-v,acc); acc.pop()
    rec(0,5,n,[]); return out
for n,m in sorted(d['multi'].items()):
    r=reps(n); assert len(r)==m,(n,m,r)
    print('multi',n,m,r)
# least values must themselves have >=r reps, checked by enumeration
for r,n in sorted(d['least'].items()):
    assert len(reps(n))>=r,(r,n)
print('PASS census checks; hist',d['hist'],'least',d['least'])
