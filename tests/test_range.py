"""Range checker: live original ROM/Nonpareil, replay, exhaustive BCD exponent test."""
from test_real import *
from decimal import Decimal
import subprocess, collections
class Flags(C.Structure):
    _fields_=[('flag9',C.c_bool)]
F=C.POINTER(Flags)
raw=setup('hp_range_rom',[S,C.POINTER(C.c_bool),CB,C.c_void_p],C.c_int)
apply=setup('hp_range_apply',[U,F,C.POINTER(U)],C.c_int)
clear=setup('hp_calc_clear_flag9',[F])
ops={k:setup('hp_calc_'+n,[U,U,F,C.POINTER(U)],C.c_int) for k,n in [('15','add'),('14','sub'),('17','mul'),('12','div')]}
sq=setup('hp_calc_sqrt',[U,F,C.POINTER(U)],C.c_int)
def snap(pc,s):
    return (pc,s.a,s.b,s.c,s.m,s.n,s.p,s.q,int(s.decimal),int(s.carry))
def tup(r):
    return tuple(int(r[x],16) for x in ('pc','A','B','C','M','N'))+tuple(int(r[x]) for x in ('p','q','decimal','carry'))
def enc(m,e,n=False):
    x=U();assert encode(Real(m,e,n),C.byref(x));return x.value
def parse(x):
    a,_,e=x.partition('e')
    val=Decimal(a.rstrip('-'))*(-1 if a.endswith('-') else 1)
    if e:val=val.scaleb(int(e.rstrip('-'))*(-1 if e.endswith('-') else 1))
    if not val:return 0
    return enc(int(val.copy_abs().scaleb(9-val.adjusted())),val.adjusted(),val<0)
def compare(rows,keys,op):
    i=next(i for i,r in enumerate(rows) if r['pc']=='1159' and r['stk0']=='1002')
    end=next(j for j in range(i+1,len(rows)) if rows[j]['pc']=='1002')
    r=rows[i]
    s=State(*[int(r[x],16) for x in ('A','B','C','M','N')],int(r['p']),int(r['q']),False,bool(int(r['decimal'])),bool(int(r['carry'])))
    seen=[]
    @CB
    def obs(pc,p,ctx):seen.append(snap(pc,p.contents))
    s0=C.c_bool(False)
    status=raw(C.byref(s),C.byref(s0),obs,None)
    exp=[tup(r) for r in rows[i:end]]
    assert seen==exp,(keys,op,seen,exp)
    assert snap(0x1002,s)==tup(rows[end])
    check=next(r for r in rows[end:] if r['pc']=='1004')
    assert s0.value==bool(int(check['carry']))
    writes=[r for r in rows[end:] if r['pc']=='1011']
    assert bool(writes)==s0.value
    if writes:
        assert writes[0]['ram']=='01a' and int(writes[0]['C'],16)>>16&15==2
    f=Flags(False);out=U(12345)
    args=[parse(x) for x in keys.split('E')]
    got=sq(args[0],C.byref(f),C.byref(out)) if op=='13' else ops[op](*args,C.byref(f),C.byref(out))
    assert (got,out.value,f.flag9)==(status,s.c,s0.value),(keys,op,got,hex(out.value),status,hex(s.c))
    return len(seen),status,s.c,rows[i:(next(j for j in range(end,len(rows)) if rows[j]['pc']=='1011')+1 if writes else end+3)]
def live(exe,rom,ncd):
    r=random.Random(1507)
    cases=['1E1','1E1-','0E1','1E0','0E0','9e99E9e99','9-e99E9-e99','1e99E1e99','1e99E1e99-','1e99-E1e99-','1e99-E1e99','1e99E1e99-','1.000000001e99-E1e99-','9.999999999e99E5e89','9.999999999e99-E5e89-','1e99-E1','1e99E1','9e99-E9e99-','9-e99E9e99','1-e99-E1e1-','1e98E9.999999999e1','1e98E1e2','1e99-E1e1-','1e99-E1e1']
    for _ in range(45):
        def n():
            return str(r.randrange(1,10))+'.'+str(r.randrange(10**9)).zfill(9)+('-' if r.randrange(2) else '')+'e'+str(r.choice([0,1,2,49,50,98,99]))+('-' if r.randrange(2) else '')
        cases.append(n()+'E'+n())
    counts=collections.Counter()
    with zipfile.ZipFile(ROOT/'reference/range/traces.zip','w',zipfile.ZIP_DEFLATED) as z,open(ROOT/'reference/range/validation.csv','w') as f:
        writer=csv.writer(f);writer.writerow(['trace','keys','op','states','status','result'])
        jobs=[(keys,op) for keys in dict.fromkeys(cases) for op in ops if not(op=='12' and parse(keys.split('E')[1])==0)]
        jobs += [(k,'13') for k in ['0','1','2','9','1e99','1e99-','9.999999999e99','9.999999999e99-']]
        for i,(keys,op) in enumerate(jobs):
            p=subprocess.run([exe,rom,ncd,keys,op],capture_output=True,text=True,check=True)
            rows=list(csv.DictReader(io.StringIO(p.stdout)))
            n,status,result,cut=compare(rows,keys,op)
            name=f'{i:03d}.csv';out=io.StringIO();w=csv.DictWriter(out,fieldnames=rows[0].keys());w.writeheader();w.writerows(cut)
            z.writestr(name,out.getvalue());writer.writerow([name,keys,op,n,status,f'{result:014x}'])
            counts[str(status)]+=1;counts['states']+=n
    print('LIVE',dict(counts))
def replay():
    counts=collections.Counter()
    with zipfile.ZipFile(ROOT/'reference/range/traces.zip') as z, open(ROOT/'reference/range/validation.csv') as f:
        for record in csv.DictReader(f):
            rows=list(csv.DictReader(io.TextIOWrapper(z.open(record['trace']))))
            n,status,result,_=compare(rows,record['keys'],record['op'])
            assert (n,status,result)==(int(record['states']),int(record['status']),int(record['result'],16))
            counts[str(status)]+=1;counts['states']+=n
    print('REPLAY',dict(counts))
def exhaustive():
    count=0
    for prior in (False,True):
      for e in range(-499,500):
        for negative in (False,True):
          for m in (0,1000000000,1234567890,9999999999):
            x=int(f'{9 if negative else 0}{m:010d}{e%1000:03d}',16)
            out=U(333);f=Flags(prior)
            status=apply(x,C.byref(f),C.byref(out))
            expected=0 if not m or -99<=e<=99 else (3 if e>99 else 4)
            want=0 if not m or expected==4 else enc(9999999999,99,negative) if expected==3 else x
            assert (status,out.value,f.flag9)==(expected,want,prior or expected==3),(hex(x),status,expected,hex(out.value))
            count+=1
    f=Flags(False);out=U(99)
    assert ops['17'](enc(1000000000,99),enc(1000000000,1),C.byref(f),C.byref(out))==3 and f.flag9
    assert ops['17'](enc(1000000000,-99),enc(1000000000,-1),C.byref(f),C.byref(out))==4 and f.flag9 and out.value==0
    assert ops['15'](enc(1000000000,0),enc(1000000000,0),C.byref(f),C.byref(out))==0 and f.flag9
    prev=out.value
    assert ops['12'](prev,0,C.byref(f),C.byref(out))==1 and f.flag9 and out.value==prev
    assert sq(enc(1000000000,0,True),C.byref(f),C.byref(out))==5 and f.flag9 and out.value==prev
    clear(C.byref(f));assert not f.flag9
    for invalid in [0xa,0x10000000000100,0x01000000000500,0x00010000000000]:
        # first non-BCD, second invalid sign, third ambiguous exponent, fourth unnormalized
        assert apply(invalid,C.byref(f),C.byref(out))==2 and out.value==prev and not f.flag9
    print('EXHAUSTIVE', count,'raw exponent/sign/mantissa/flag combinations; sticky flag and error checks OK')
if __name__=='__main__':
    if len(sys.argv)==4:live(*sys.argv[1:])
    replay();exhaustive()
