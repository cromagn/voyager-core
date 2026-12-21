#!/usr/bin/env python3
"""Independent numeric oracle + captured firmware execution trace comparison."""
import ctypes as C
import csv, io, random, zipfile, math, sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
lib=C.CDLL(str(ROOT/'libhpcore.so'))
U=C.c_uint64
class State(C.Structure):
    _fields_=[(x,U) for x in 'abcmn']+[(x,C.c_uint8) for x in ('p','q')]+[(x,C.c_bool) for x in ('select_q','decimal','carry')]
S=C.POINTER(State)
class Range(C.Structure):
    _fields_=[('lo',C.c_uint8),('hi',C.c_uint8)]
CB=C.CFUNCTYPE(None,C.c_uint,S,C.c_void_p)
def setup(name,args,ret=None):
    f=getattr(lib,name);f.argtypes=args;f.restype=ret;return f
field=setup('nut_field_range',[S,C.c_int],Range)
add=setup('nut_add',[S,C.POINTER(U),U,U,C.c_int,C.c_bool])
sub=setup('nut_sub',[S,C.POINTER(U),U,U,C.c_int,C.c_bool])
shift=setup('nut_shift',[S,C.POINTER(U),C.c_int,C.c_bool])
copy=setup('nut_copy',[S,C.POINTER(U),U,C.c_int])
exchange=setup('nut_exchange',[S,C.POINTER(U),C.POINTER(U),C.c_int])
testzero=setup('nut_test_zero',[S,U,C.c_int,C.c_bool])
testne=setup('nut_test_ne',[S,U,U,C.c_int])
testlt=setup('nut_test_lt',[S,U,U,C.c_int])
lc=setup('nut_lc',[S,C.c_uint])
incpt=setup('nut_inc_pt',[S])
decpt=setup('nut_dec_pt',[S])
pack=setup('nut_pack',[U,C.POINTER(U)],C.c_bool)
unpack=setup('nut_unpack',[U,C.POINTER(U)],C.c_bool)
sqrt=setup('hp_sqrt_normalized',[U,C.c_uint,C.POINTER(U),C.POINTER(U)],C.c_bool)
digits=setup('hp_sqrt_digits',[S,CB,C.c_void_p],C.c_bool)
rng=random.Random(15015)
def ranges(p,q,sel):
    pt=q if sel else p
    return [(pt,pt),(0,2),(0,pt),(0,13),(p,q if q>=p else 13),(2,2),(3,12),(13,13)]
def word(radix):
    return int(''.join(format(rng.randrange(radix),'x') for _ in range(14)),16)
def val(w,radix):
    return int(format(w,'x'),radix)
def encoded(v,base):
    return int(str(v),16) if base==10 else v
def check_core():
    for p in range(14):
      for q in range(14):
       for sel in (False,True):
        s=State(p=p,q=q,select_q=sel)
        for f,(lo,hi) in enumerate(ranges(p,q,sel)):
            r=field(C.byref(s),f);assert (r.lo,r.hi)==(lo,hi)
        active=q if sel else p
        for literal in (0,9,15):
            s=State(p=p,q=q,select_q=sel,c=0x123456789abcde,carry=True)
            lc(C.byref(s),literal)
            mask=15<<(4*active)
            assert s.c==(0x123456789abcde&~mask)|(literal<<(4*active))
            assert (s.q if sel else s.p)==(active-1)%14 and not s.carry
            incpt(C.byref(s));assert (s.q if sel else s.p)==active
            decpt(C.byref(s));assert (s.q if sel else s.p)==(active-1)%14
    print('Fields: 3136 pointer/field combinations, PASS; LC/pointer: 1176 cases, PASS')
    for base in (10,16):
      for _ in range(50000):
        s=State(p=rng.randrange(14),q=rng.randrange(14),select_q=bool(rng.randrange(2)),decimal=(base==10),carry=True)
        f=rng.randrange(8);lo,hi=ranges(s.p,s.q,s.select_q)[f]
        bits=(hi-lo+1)*4;offset=lo*4;mm=((1<<bits)-1)<<offset;mod=base**(hi-lo+1)
        a,b,d=word(base),word(base),word(base)
        av,bv=val((a&mm)>>offset,base),val((b&mm)>>offset,base)
        one=bool(rng.randrange(2))
        for operation,ref in ((add,av+bv+one),(sub,av-bv-one)):
            z=U(d);s.carry=True;operation(C.byref(s),C.byref(z),a,b,f,one)
            assert z.value==((d&~mm)|(encoded(ref%mod,base)<<offset))
            assert s.carry==(ref<0 or ref>=mod)
        for left in (True,False):
            z=U(a);shift(C.byref(s),C.byref(z),f,left)
            v=(av*base if left else av//base)%mod
            assert z.value==(a&~mm)|(encoded(v,base)<<offset) and not s.carry
        z=U(d);copy(C.byref(s),C.byref(z),a,f);assert z.value==(d&~mm)|(a&mm) and not s.carry
        z,y=U(a),U(b);exchange(C.byref(s),C.byref(z),C.byref(y),f)
        assert z.value==(a&~mm)|(b&mm) and y.value==(b&~mm)|(a&mm) and not s.carry
        for nz in (False,True):
            testzero(C.byref(s),a,f,nz);assert s.carry==((av!=0)==nz)
        testne(C.byref(s),a,b,f);assert s.carry==(av!=bv)
        testlt(C.byref(s),a,b,f);assert s.carry==(av<bv)
    print('Arithmetic / shift / copy / exchange / tests: 100000 randomized scenarios x 10 checks, PASS')
    for x in [0,1,99999999999999]+[rng.randrange(10**14) for _ in range(10000)]:
        w=U();v=U();assert pack(x,C.byref(w)) and unpack(w,C.byref(v)) and v.value==x
    assert not pack(10**14,C.byref(U())) and not unpack(0xa,C.byref(U()))
    print('Packing: 10003 round trips + invalid values, PASS')
def check_sqrt():
    edges=[1000000000,1000000001,2000000000,4000000000,9999999999,9999999998,9000000000,2500000000]
    pairs=[(m,e) for m in edges for e in (0,1)]+[(rng.randrange(10**9,10**10),rng.randrange(2)) for _ in range(20000)]
    for m,e in pairs:
        out,raw=U(),U();assert sqrt(encoded(m,10),e,C.byref(out),C.byref(raw)),(m,e)
        y=val(out.value,10);g=val(raw.value,10)
        n=m*10**(10 if e else 9)
        assert (2*y-1)**2<4*n<(2*y+1)**2,(m,e,y)
        assert g==math.isqrt(n*10**6),(m,e,g)
    print(f'SQRT: {len(pairs)} normalized inputs; exact integer reference for raw 13 digits and rounded 10 digits, PASS')
def state(row):
    return tuple(int(row[x],16) for x in 'ABCMN')+tuple(int(row[x]) for x in ('p','q','decimal','carry'))
def check_traces(path):
    total=0; cases=0
    with zipfile.ZipFile(path) as z:
      for name in sorted(z.namelist()):
        if not name.startswith('sqrt') or not name.endswith('.csv') or name=='sqrt_validation.csv':continue
        rows=list(csv.DictReader(io.TextIOWrapper(z.open(name))))
        first=next((i for i,r in enumerate(rows) if r['pc']=='0fd3' and r['state']=='0'),None)
        if first is None:continue
        last=next(i for i in range(first+1,len(rows)) if rows[i]['pc']=='0faf')
        expected=[(int(r['pc'],16),state(r)) for r in rows[first:last+1]]
        a,b,c,m,n,p,q,decimal,carry=expected[0][1]
        s=State(a,b,c,m,n,p,q,False,bool(decimal),bool(carry))
        got=[]
        @CB
        def observer(pc,ptr,ctx):
            t=ptr.contents
            got.append((pc,(t.a,t.b,t.c,t.m,t.n,t.p,t.q,int(t.decimal),int(t.carry))))
        assert digits(C.byref(s),observer,None),name
        assert len(got)==len(expected),(name,len(got),len(expected))
        for i,(g,w) in enumerate(zip(got,expected)):
            assert g==w,(name,i,g,w)
        cases+=1;total+=len(got)
        print(f'{name}: {len(got)} snapshots match')
    assert cases==9,cases
    print(f'ROM trace comparison: {cases} inputs, {total} snapshots, zero mismatches')
if __name__=='__main__':
    check_core();check_sqrt();check_traces(Path(sys.argv[1]) if len(sys.argv)>1 else ROOT/'reference'/'sqrt_traces.zip')
