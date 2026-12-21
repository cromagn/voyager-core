"""Replayed original Nonpareil snapshots and independent decimal oracle."""
from test_real import *
from decimal import Decimal, localcontext, ROUND_HALF_UP
import collections
import importlib.util
spec=importlib.util.spec_from_file_location('reference_validation', ROOT/'tests/nonpareil/muldiv/validate.py')
ref=importlib.util.module_from_spec(spec);spec.loader.exec_module(ref)
mul=setup('hp_mul_real',[U,U,C.POINTER(U)],C.c_int)
div=setup('hp_div_real',[U,U,C.POINTER(U)],C.c_int)
def word(m,e,neg=False):
    x=U();assert encode(Real(m,e,neg),C.byref(x));return x.value
def oracle(m,e,neg,n,f,sgn,divide):
    if divide and not n:return 1,None
    if not m or not n:return 0,0
    with localcontext() as ctx:
        ctx.prec=100
        x=Decimal(m).scaleb(e-9);y=Decimal(n).scaleb(f-9)
        v=x/y if divide else x*y
        v=v.quantize(Decimal(1).scaleb(v.adjusted()-9),rounding=ROUND_HALF_UP)
        exponent=v.adjusted()
        if exponent>99:return 3,None
        if exponent< -99:return 4,None
        return 0,word(int(v.scaleb(9-exponent)),exponent,neg!=sgn)
def numeric_md():
    rng=random.Random(1505)
    edge=[1000000000,1000000001,2000000000,5000000000,9999999998,9999999999]
    cases=[(m,e,i%2==0,n,f,i%3==0) for i,(m,n) in enumerate((m,n) for m in edge for n in edge) for e in (-99,-98,-1,0,1,98,99) for f in (-99,-98,-1,0,1,98,99)]
    cases += [(1000000001,0,False,1500000000,0,False),(1000000003,0,True,1500000000,0,False),(1000000001,0,False,2000000000,0,False)]
    cases += [(1000000000,e,False,3000000000,0,True) for e in range(-99,100)]
    cases += [(0,0,False,1000000000,e,False) for e in range(-99,100)]
    cases += [(1000000000,e,True,0,0,False) for e in range(-99,100)]
    cases += [(0,0,False,0,0,False)]
    cases += [(rng.randrange(10**9,10**10),rng.randrange(-99,100),bool(rng.randrange(2)),rng.randrange(10**9,10**10),rng.randrange(-99,100),bool(rng.randrange(2))) for _ in range(20000)]
    totals=collections.Counter(); diff=[]
    for args in cases:
        m,e,neg,n,f,sgn=args
        y,x=word(m,e,neg),word(n,f,sgn)
        for name,fn,divide in [('MUL',mul,False),('DIV',div,True)]:
            want,expected=oracle(*args,divide)
            out=U(12345);got=fn(y,x,C.byref(out))
            assert got==want,(name,args,got,want,hex(out.value))
            if got==0 and out.value!=expected:
                diff.append((name,args,hex(out.value),hex(expected)))
            elif got:assert out.value==12345
            totals[name,got]+=1
    print('Independent decimal oracle:',dict(totals))
    print('Numerical differences:',len(diff),diff[:10])
    assert not diff
    for fn in (mul,div):
        for bad in (0xA0000000000000,0x10000000000000,0x01000000000100,0x01000000000900,0x00000000000001):
            for y,x in ((bad,word(10**9,0)),(word(10**9,0),bad)):
                out=U(12345);assert fn(y,x,C.byref(out))==2 and out.value==12345
        assert fn(0,0,None)==2
    print('Invalid encodings, null output and unchanged output on errors: PASS')
def recorded_results():
    def from_keys(keys):
        mant,sep,exponent=keys.partition('e')
        val=Decimal(mant.rstrip('-'))
        if mant.endswith('-'):val=-val
        if sep:
            e=int(exponent.rstrip('-'))
            val=val.scaleb(-e if exponent.endswith('-') else e)
        if not val:return 0
        e=val.copy_abs().adjusted()
        return word(int(val.copy_abs().scaleb(9-e)),e,val<0)
    functions={op:setup(name,[S,CB,C.c_void_p],C.c_int) for op,name in [('17','hp_mul_rom'),('12','hp_div_rom')]}
    @CB
    def noop(pc,s,ctx):pass
    count=0
    with open(ROOT/'reference/muldiv/validation.csv') as file:
        for row in csv.DictReader(file):
            if row['result']!='PASS':continue
            y,x=map(from_keys,row['keys'].split('E'))
            state=State(y,0,x,0,0,0,0,False,True,False)
            status=functions[row['operation']](C.byref(state),noop,None)
            assert status==0 and state.c==int(row['output_C'],16),(row,hex(state.c),status)
            count+=1
    assert count==238
    print(f'Recorded Nonpareil results: {count} packed results identical (including unbounded exponent kernel)')
def replay():
    total=0
    for op in ('17','12'):
        with open(ROOT/'reference/muldiv'/f'trace_{op}.csv') as f: rows=list(csv.DictReader(f))
        count,status,result=ref.validate(rows,op)
        assert not status
        total+=count
        print(f'Replayed actual Nonpareil {op}: {count} instruction snapshots, result {result}')
    print(f'Integrated replay: {total} instruction snapshots, plus final states, zero mismatches')
if __name__=='__main__':
    replay();recorded_results();numeric_md()
