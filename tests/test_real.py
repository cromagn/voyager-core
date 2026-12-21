#!/usr/bin/env python3
"""Check complete real SQRT against exact integer arithmetic and original traces."""
from test_core import *
class Real(C.Structure):
    _fields_=[('mantissa',U),('exponent',C.c_int),('negative',C.c_bool)]
encode=setup('hp_real_encode',[Real,C.POINTER(U)],C.c_bool)
decode=setup('hp_real_decode',[U,C.POINTER(Real)],C.c_bool)
full=setup('hp_sqrt_rom',[S,CB,C.c_void_p,C.c_uint],C.c_int)
real_sqrt=setup('hp_sqrt_real',[U,C.POINTER(U)],C.c_int)
def numeric():
    rng=random.Random(15016)
    edges=[10**9,10**9+1,2000000000,4000000000,9000000000,2500000000,9999999998,9999999999]
    pairs=[(m,e) for m in edges for e in range(-99,100)]
    pairs.extend((rng.randrange(10**9,10**10),rng.randrange(-99,100)) for _ in range(30000))
    rounded_up=0;rounded_down=0
    for m,e in pairs:
        x=U();assert encode(Real(m,e,False),C.byref(x))
        part=Real();assert decode(x.value,C.byref(part))
        assert (part.mantissa,part.exponent,part.negative)==(m,e,False)
        y=U();assert real_sqrt(x.value,C.byref(y))==0,(m,e,hex(x.value))
        assert decode(y.value,C.byref(part))
        assert part.exponent==e//2 and not part.negative,(m,e,part.exponent)
        n=m*10**(9+e%2)
        r=part.mantissa
        assert (2*r-1)**2<4*n<(2*r+1)**2,(m,e,r)
        floor=math.isqrt(n)
        rounded_up+=r>floor;rounded_down+=r==floor
    print(f'Complete SQRT: {len(pairs)} valid positive cases, all 199 exponents; rounded up {rounded_up}, down/exact {rounded_down}, PASS')
    # Negative cases and canonical zero
    for e in range(-99,100):
        for m in (10**9,9999999999):
            x=U();assert encode(Real(m,e,True),C.byref(x));y=U(12345)
            assert real_sqrt(x.value,C.byref(y))==1 and y.value==12345
    y=U(12345);assert real_sqrt(0,C.byref(y))==0 and y.value==0
    for x in (0xA0000000000000,0x10000000000000,0x01000000000100,0x01000000000900,0x00000000000001):
        y=U(12345);assert real_sqrt(x,C.byref(y))==2 and y.value==12345,hex(x)
    print('Domain/error interface: 398 negative inputs, zero, 5 invalid encodings, PASS')

def traces():
    total=0;cases=0
    with zipfile.ZipFile(ROOT/'reference'/'sqrt_traces.zip') as z:
      for name in sorted(z.namelist()):
        if not name.startswith('sqrt') or not name.endswith('.csv') or name=='sqrt_validation.csv':continue
        rows=list(csv.DictReader(io.TextIOWrapper(z.open(name))))
        first=next(i for i,r in enumerate(rows) if r['pc']=='0fa3')
        last=next(i for i in range(first+1,len(rows)) if rows[i]['pc'] in ('0096','1385'))
        expected=[(int(r['pc'],16),state(r)) for r in rows[first:last+1]]
        a,b,c,m,n,p,q,decimal,carry=expected[0][1]
        s=State(a,b,c,m,n,p,q,False,bool(decimal),bool(carry))
        got=[]
        @CB
        def observer(pc,ptr,ctx):
            t=ptr.contents
            got.append((pc,(t.a,t.b,t.c,t.m,t.n,t.p,t.q,int(t.decimal),int(t.carry))))
        status=full(C.byref(s),observer,None,0x0096)
        assert status==(1 if expected[-1][0]==0x1385 else 0),name
        for i,(g,w) in enumerate(zip(got,expected)):
            assert g==w,(name,i,g,w)
        assert len(got)==len(expected),(name,len(got),len(expected))
        print(f'{name}: {len(got)} snapshots, final C={s.c:014X}, status={status}')
        cases+=1;total+=len(got)
    assert cases==11
    print(f'Full routine trace: {cases} inputs, {total} snapshots, zero mismatches')
if __name__=='__main__':
    traces();numeric()
