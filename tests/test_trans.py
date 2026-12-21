from test_real import *
import json,collections
from decimal import Decimal, localcontext
class Flags(C.Structure):
    _fields_=[('flag9',C.c_bool)]
F=C.POINTER(Flags)
native={n:setup('hp_'+n+'_rom',[S,CB,C.c_void_p],C.c_int) for n in ('exp','ln')}
public={n:setup('hp_calc_'+n,[U,F,C.POINTER(U)],C.c_int) for n in ('exp','ln')}
apply=setup('hp_range_apply',[U,F,C.POINTER(U)],C.c_int)
def snap(pc,s):
    return (pc,s.a,s.b,s.c,s.m,s.n,s.p,s.q,int(s.decimal),int(s.carry))
def tup(r):
    return tuple(int(r[x],16) for x in ('pc','A','B','C','M','N'))+tuple(int(r[x]) for x in ('p','q','decimal','carry'))
def compare(case):
    rows=case['rows'];r=rows[0];op=case['op']
    s=State(*[int(r[x],16) for x in ('A','B','C','M','N')],int(r['p']),int(r['q']),False,bool(int(r['decimal'])),bool(int(r['carry'])))
    seen=[]
    @CB
    def obs(pc,p,ctx):seen.append(snap(pc,p.contents))
    status=native[op](C.byref(s),obs,None)
    exp=[tup(r) for r in rows[:-1]]
    for i,(a,b) in enumerate(zip(seen,exp)):
        assert a==b,(case['keys'],op,i,a,b)
    assert len(seen)==len(exp),(case['keys'],op,len(seen),len(exp),status,seen[-1],exp[min(len(seen),len(exp)-1)])
    assert snap(int(rows[-1]['pc'],16),s)==tup(rows[-1]),(case['keys'],op,snap(int(rows[-1]['pc'],16),s),tup(rows[-1]))
    want=5 if case['status']=='domain' else 0
    assert status==want,(case['keys'],op,status,want)
    out=U(12345);f=Flags(False);expected=U(12345);g=Flags(False)
    if status==0:want=apply(s.c,C.byref(g),C.byref(expected))
    got=public[op](int(r['C'],16),C.byref(f),C.byref(out))
    assert (got,out.value,f.flag9)==(want,expected.value,g.flag9),(case['keys'],op,got,want,hex(out.value),hex(expected.value))
    if 'calc_result' in case:
        assert out.value==int(case['calc_result'],16) and f.flag9==case['flag9'],(case['keys'],op,hex(out.value),case['calc_result'])
    return len(seen),want
def main(data):
    counts=collections.Counter()
    for case in data:
        n,st=compare(case);counts[case['op'],'cases']+=1;counts[case['op'],'states']+=n;counts[case['op'],st]+=1
    print(dict(counts))
def numeric():
    rng=random.Random(8016)
    maxerr={n:(Decimal(0),None) for n in public}
    totals=collections.Counter()
    with localcontext() as ctx:
        ctx.prec=80
        for op in public:
            inputs=[]
            for e in range(-99,100):
                for m in (1000000000,1234567890,9999999999):
                    inputs.append((m,e,False))
                    if op=='exp':inputs.append((m,e,True))
            for _ in range(2500):
                e=rng.randrange(-99,100) if op=='ln' else rng.choice([-99,-10,-9,-3,-1,0,1,2,3,99])
                inputs.append((rng.randrange(10**9,10**10),e,op=='exp' and bool(rng.randrange(2))))
            for d in (1,2,3,5,9,10,11,99,100,999,9999,10000,999999):
                inputs.extend([(1000000000+d,0,False),(10000000000-d,-1,False)])
            for m,e,neg in inputs:
                x=U();assert encode(Real(m,e,neg),C.byref(x))
                f=Flags(False);out=U(12345)
                status=public[op](x.value,C.byref(f),C.byref(out))
                v=Decimal(m).scaleb(e-9)*(-1 if neg else 1)
                if op=='exp' and v>Decimal('233'):
                    assert status==3 and f.flag9;totals[op,3]+=1;continue
                if op=='exp' and v<Decimal('-233'):
                    assert status==4 and not f.flag9 and not out.value;totals[op,4]+=1;continue
                exact=v.exp() if op=='exp' else v.ln()
                if abs(exact)>Decimal('9.999999999e99'):
                    assert status==3 and f.flag9;totals[op,3]+=1;continue
                if exact and abs(exact)<Decimal('1e-99'):
                    assert status==4 and not f.flag9 and not out.value;totals[op,4]+=1;continue
                assert status==0 and not f.flag9,(op,m,e,neg,status)
                totals[op,0]+=1
                parts=Real();assert decode(out.value,C.byref(parts))
                got=Decimal(parts.mantissa).scaleb(parts.exponent-9)*(-1 if parts.negative else 1)
                if not exact:
                    assert got==0;continue
                err=abs(got-exact)/Decimal(1).scaleb(exact.adjusted()-9)
                if err>maxerr[op][0]:maxerr[op]=(err,v)
                # Accuracy sanity guard: not a correctly-rounded substitute.
                assert err<12,(op,v,got,exact,err)
    print('Independent Decimal accuracy:',dict(totals))
    print('Maximum error (ULP of exact exponent):',maxerr)
if __name__=='__main__':
    if len(sys.argv)>1: main(json.load(open(sys.argv[1])))
    else:
        with zipfile.ZipFile(ROOT/'reference/transcendental/traces.zip') as z:
            main(json.loads(z.read('traces.json')))
        numeric()
