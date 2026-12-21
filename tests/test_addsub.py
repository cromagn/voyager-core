"""Compare native ADD/SUB to original NUT trace (and public decimal API)."""
from test_real import *
from decimal import Decimal, localcontext, ROUND_HALF_UP
import collections,subprocess
raw=setup('hp_addsub_rom',[S,C.c_bool,CB,C.c_void_p],C.c_int)
addreal=setup('hp_add_real',[U,U,C.POINTER(U)],C.c_int)
subreal=setup('hp_sub_real',[U,U,C.POINTER(U)],C.c_int)
def snap(pc,s):
    return (pc,s.a,s.b,s.c,s.m,s.n,s.p,s.q,int(s.decimal),int(s.carry))
def tup(r):
    return tuple(int(r[x],16) for x in ('pc','A','B','C','M','N'))+tuple(int(r[x]) for x in ('p','q','decimal','carry'))
def compare(rows,subtract):
    entry='10be' if subtract else '10bf'
    i=next(i for i,r in enumerate(rows) if r['pc']==entry)
    r=rows[i];ret=r['stk0']
    end=next(j for j in range(i+1,len(rows)) if rows[j]['pc']==ret)
    s=State(*[int(r[x],16) for x in ('A','B','C','M','N')],int(r['p']),int(r['q']),False,bool(int(r['decimal'])),bool(int(r['carry'])))
    seen=[]
    @CB
    def obs(pc,p,ctx):seen.append(snap(pc,p.contents))
    status=raw(C.byref(s),subtract,obs,None)
    exp=[tup(r) for r in rows[i:end]]
    for j,(a,b) in enumerate(zip(seen,exp)):
        assert a==b,(j,hex(a[0]),hex(b[0]),a,b)
    assert len(seen)==len(exp),(len(seen),len(exp),status)
    assert snap(int(ret,16),s)==tup(rows[end]),(snap(int(ret,16),s),tup(rows[end]))
    return len(seen),s.c
def live(exe,rom,ncd):
    rng=random.Random(1506)
    cases=['12E34','34E12','1E1','1-E1','1E1-','1-E1-','0E1','1E0','0E0',
           '9.999999999E.0000000005','1E.0000000005','1E.00000000005',
           '1E.000000000005','1E.0000000000005','1E.00000000000005',
           '1E.9999999999','1e99E1e99','1e99E1e99-','1e99-E1e99-',
           '9e99E9e99','1.000000001e99E1e99','1.000000001e99-E1e99',
           '1.000000001e99-E1e99-']
    for delta in range(1,16):
        for v in ('1','9.999999999'):
            cases.append('1E'+v+'e'+str(delta)+'-')
    for _ in range(150):
        def n():
            return str(rng.randrange(1,10))+'.'+str(rng.randrange(10**9)).zfill(9)+('-' if rng.randrange(2) else '')+'e'+str(rng.randrange(0,40))+('-' if rng.randrange(2) else '')
        cases.append(n()+'E'+n())
    totals=collections.Counter()
    with zipfile.ZipFile(ROOT/'reference/addsub/traces.zip','w',zipfile.ZIP_DEFLATED) as z,open(ROOT/'reference/addsub/validation.csv','w') as f:
        out=csv.writer(f);out.writerow(['keys','op','states','result'])
        for i,case in enumerate(dict.fromkeys(cases)):
            for op in ('15','14'):
                p=subprocess.run([exe,rom,ncd,case,op],capture_output=True,text=True,check=True)
                rows=list(csv.DictReader(io.StringIO(p.stdout)))
                try: count,result=compare(rows,op=='14')
                except Exception as e: print('FAIL',case,op,e);raise
                z.writestr(f'{i:03d}_{op}.csv',p.stdout)
                totals[op+'_cases']+=1;totals[op+'_states']+=count
                out.writerow([case,op,count,f'{result:014x}'])
    print('LIVE',dict(totals))
def replay():
    totals=collections.Counter()
    with zipfile.ZipFile(ROOT/'reference/addsub/traces.zip') as z:
        for name in z.namelist():
            op=name.split('_')[-1].split('.')[0]
            rows=list(csv.DictReader(io.TextIOWrapper(z.open(name))))
            count,result=compare(rows,op=='14')
            totals[op+'_cases']+=1;totals[op+'_states']+=count
    print('REPLAY',dict(totals))
def numeric():
    def enc(m,e,n):
        x=U();assert encode(Real(m,e,n),C.byref(x));return x.value
    rng=random.Random(606)
    cases=[(rng.randrange(10**9,10**10),rng.randrange(-99,100),bool(rng.randrange(2)),rng.randrange(10**9,10**10),rng.randrange(-99,100),bool(rng.randrange(2))) for _ in range(20000)]
    for e in range(-99,100):
        for delta in (-14,-13,-12,-11,-10,-9,-1,0,1,9,10,11,12,13,14):
            if -99<=e+delta<=99:
                cases.append((1000000000,e,False,9999999999,e+delta,False))
                cases.append((9999999999,e,True,1000000000,e+delta,False))
        cases.extend([(0,0,False,1000000000,e,False),(1000000000,e,True,0,0,False),
                      (1000000001,e,False,1000000000,e,False),
                      (9999999999,e,False,9999999999,e,False)])
    cases.append((0,0,False,0,0,False))
    # Half-ULP ties and just below/above, including exponent boundaries.
    for e in (-99,-98,-10,-1,0,1,10,98,99):
        for m in (1000000000,1000000001,9999999999):
            for m2 in (4999999999,5000000000,5000000001):
                for delta in (-10,-11):
                    if e+delta>=-99:
                        cases.append((m,e,False,m2,e+delta,False))
    totals=collections.Counter();diff=[]
    with localcontext() as ctx:
        ctx.prec=250
        for args in cases:
            m,e,n,m2,e2,n2=args
            y,x=enc(m,e,n),enc(m2,e2,n2)
            v=Decimal(m).scaleb(e-9)*(-1 if n else 1);w=Decimal(m2).scaleb(e2-9)*(-1 if n2 else 1)
            for name,fn,value in [('ADD',addreal,v+w),('SUB',subreal,v-w)]:
                out=U(12345);got=fn(y,x,C.byref(out))
                want=0;expected=0
                if value:
                    a=value.copy_abs();a=a.quantize(Decimal(1).scaleb(a.adjusted()-9),rounding=ROUND_HALF_UP);ex=a.adjusted()
                    if ex>99:want=3
                    elif ex< -99:want=4
                    else:expected=enc(int(a.scaleb(9-ex)),ex,value<0)
                if got!=want or (not got and out.value!=expected):
                    diff.append((name,args,got,want,f'{out.value:014x}',f'{expected:014x}'))
                if got:assert out.value==12345
                totals[name,got]+=1
    print('Independent decimal oracle:',dict(totals),'differences',len(diff))
    print('First differences',diff[:10])
    assert not diff
    for fn in (addreal,subreal):
        for bad in (0xA0000000000000,0x10000000000000,0x01000000000100,0x01000000000900,0x00000000000001):
            for y,x in ((bad,enc(10**9,0,False)),(enc(10**9,0,False),bad)):
                out=U(12345);assert fn(y,x,C.byref(out))==2 and out.value==12345
        assert fn(0,0,None)==2
    print('Invalid encodings, null output and unchanged output on errors: PASS')

if __name__=='__main__':
    if len(sys.argv)>1:live(*sys.argv[1:])
    else:replay();numeric()
