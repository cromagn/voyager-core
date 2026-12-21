"""Fresh ROM-caller replay for LOG/10^x/y^x, plus numeric accuracy."""
from test_trans import Flags,F,snap,tup
from test_real import *
from decimal import Decimal,localcontext
import json,collections

ops={op:setup('hp_calc_'+op,([U,U] if op=='pow' else [U])+[F,C.POINTER(U)],C.c_int)
     for op in ('log10','exp10','pow')}
raw={op:setup('hp_'+op+'_rom',[S,CB,C.c_void_p],C.c_int) for op in ('log10','exp10')}

def call(op,x,y=None,flag=False):
    f=Flags(flag);out=U(12345)
    status=ops[op](*([y] if y is not None else []),x,C.byref(f),C.byref(out))
    return status,out.value,f.flag9

def replay():
    with zipfile.ZipFile(ROOT/'reference/power/traces.zip') as z:
        cases=json.loads(z.read('traces.json'))
    counts=collections.Counter()
    for r in cases:
        op=r['op'];x=int(r['x'],16);y=int(r['y'],16) if op=='pow' else None
        expected=(r['status'],int(r['result'],16) if 'result'in r else 12345,r['flag9'])
        got=call(op,x,y)
        assert got==expected,(op,r['keys'],hex(x),hex(y or 0),got,expected)
        assert call(op,x,y,True)==(expected[0],expected[1],True)
        counts[op,'cases']+=1;counts[op,r['status']]+=1
        if not 'rows' in r:continue
        rows=r['rows'];a=rows[0]
        s=State(*[int(a[k],16) for k in ('A','B','C','M','N')],int(a['p']),int(a['q']),False,bool(int(a['decimal'])),bool(int(a['carry'])))
        seen=[]
        @CB
        def obs(pc,p,ctx):seen.append(snap(pc,p.contents))
        status=raw[op](C.byref(s),obs,None)
        exp=[tup(a) for a in rows[:-1]]
        for j,(g,e) in enumerate(zip(seen,exp)):
            assert g==e,(op,r['keys'],j,g,e)
        assert len(seen)==len(exp),(op,r['keys'],len(seen),len(exp),status)
        assert snap(int(rows[-1]['pc'],16),s)==tup(rows[-1]),(op,r['keys'],'final')
        assert status==(5 if r['status']==5 else 0)
        counts[op,'states']+=len(seen)
    print('Nonpareil:',dict(counts))
def pack(d):
    if not d:return 0
    v=abs(d);e=v.adjusted()
    m=int(v.scaleb(9-e))
    return int(f'{9 if d<0 else 0}{m:010d}{e%1000:03d}',16)
def unpack(v):
    if not v:return Decimal(0)
    s=f'{v:014x}'
    e=int(s[11:])
    return Decimal(int(s[1:11])).scaleb((e if e<500 else e-1000)-9)*(-1 if s[0]=='9' else 1)
def numeric():
    rng=random.Random(1016);count=collections.Counter();maxerr={}
    with localcontext() as ctx:
        ctx.prec=80
        for op in ops:
            for i in range(2500):
                if op=='log10':
                    x=Decimal(rng.randrange(10**9,10**10)).scaleb(rng.randrange(-99,100)-9);y=None;exact=x.log10()
                elif op=='exp10':
                    x=Decimal(rng.randrange(-1100000000,1100000001)).scaleb(-7);y=None;exact=Decimal(10)**x
                else:
                    y=Decimal(rng.randrange(10**9,10**10)).scaleb(rng.randrange(-4,5)-9)
                    x=Decimal(rng.randrange(-1000000000,1000000001)).scaleb(-8);exact=y**x
                st,o,f=call(op,pack(x),None if y is None else pack(y))
                if abs(exact)>Decimal('9.999999999e99'):assert st==3 and f
                elif exact and abs(exact)<Decimal('1e-99'):assert st==4 and not o
                else:
                    assert st==0 and not f,(op,y,x,st)
                    error=abs(unpack(o)-exact)/Decimal(1).scaleb(exact.adjusted()-9) if exact else abs(unpack(o))
                    maxerr[op]=max(maxerr.get(op,Decimal(0)),error)
                    assert error<12,(op,y,x,error)
                count[op,st]+=1
    print('Decimal:',dict(count),'max ULP:',maxerr)
def intermediate():
    # HP Journal (Nov 1976) describes exactly this difference.
    two,three,eight=pack(Decimal(2)),pack(Decimal(3)),pack(Decimal(8))
    assert call('pow',three,two)==(0,eight,False)
    ln=setup('hp_calc_ln',[U,F,C.POINTER(U)],C.c_int)
    mul=setup('hp_calc_mul',[U,U,F,C.POINTER(U)],C.c_int)
    exp=setup('hp_calc_exp',[U,F,C.POINTER(U)],C.c_int)
    f=Flags(False);a=U();b=U();c=U()
    assert ln(two,C.byref(f),C.byref(a))==0
    assert mul(a.value,three,C.byref(f),C.byref(b))==0
    assert exp(b.value,C.byref(f),C.byref(c))==0
    assert unpack(c.value)==Decimal('8.000000003')
    for op in ops:
        assert call(op,0xA0000000000000,two if op=='pow' else None)==(2,12345,False)
    print('Extended intermediate: 2^3 = 8; rounded LN/MUL/EXP sequence =',unpack(c.value))
if __name__=='__main__':replay();numeric();intermediate()

