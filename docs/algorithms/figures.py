"""Run from the repository root after make. Matplotlib is for documentation only."""
from pathlib import Path
from decimal import Decimal as D, getcontext
import ctypes as C
import sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tests'))
from test_trans import Flags, F, U, Real, encode, decode, setup, CB, State, full

getcontext().prec = 60
plt.rcParams.update({'svg.fonttype':'none', 'svg.hashsalt':'voyager',
                     'font.size':11, 'axes.spines.top':False, 'axes.spines.right':False,
                     'axes.edgecolor':'#64748b', 'text.color':'#122e47'})
teal, amber, navy = '#007970', '#bd5019', '#1d456b'

def pack(x):
    x = D(x)
    w = U()
    m = abs(x).scaleb(9-x.adjusted())
    assert m == int(m) and encode(Real(int(m), x.adjusted(), x < 0), C.byref(w))
    return w.value

def run(name, *numbers, mode=None):
    types, args = [U]*len(numbers), list(map(pack,numbers))
    if mode is not None:
        types.append(C.c_int)
        args.append(mode)
    fn = setup('hp_calc_'+name, types+[F,C.POINTER(U)], C.c_int)
    f, out, p = Flags(False), U(12345), Real()
    status = fn(*args, C.byref(f), C.byref(out))
    if status in (1,2,5):
        assert out.value == 12345
        return status, f.flag9, None
    assert decode(out, C.byref(p))
    return status, f.flag9, D(-p.mantissa if p.negative else p.mantissa).scaleb(p.exponent-9)

def value(name,*xs,mode=None):
    status,flag,y = run(name,*xs,mode=mode)
    assert status in (0,4) and not flag
    return y

def plot(title, xlabel, ylabel):
    fig,ax = plt.subplots(figsize=(9.6,4.0),layout='constrained')
    ax.set_title(title,loc='left',pad=14,weight='bold',fontsize=15)
    ax.set(xlabel=xlabel,ylabel=ylabel)
    ax.grid(axis='y',alpha=.25)
    ax.set_axisbelow(True)
    return fig,ax

def save(fig,name):
    fig.savefig(here/(name+'.svg'),metadata={'Date':None})
    plt.close(fig)

state = State(c=pack(2),decimal=True)
trace = []
@CB
def observe(pc,s,ctx):
    r = s.contents
    if pc in (0x0fcc,0x0fcd,0x0fce,0x0fcf):
        trace.append(f'{pc:04X} {r.p:2} {r.a:014X} {r.c:014X} {int(r.carry)}')
assert full(C.byref(state),observe,None,0)==0
(here/'sqrt2.txt').write_text('PC   PT A              C              carry\n'+'\n'.join(trace)+'\n')
digits = [sum(t.startswith(f'0FCC {p:2} ') for t in trace)-1 for p in range(12,-1,-1)]
assert ''.join(map(str,digits))=='1414213562373'
fig,ax=plot('Square root of 2  /  cost of each digit','Active pointer P, in execution order','Trial subtractions')
ax.bar(range(13),digits,color=teal,label='Accepted')
ax.bar(range(13),[1]*13,bottom=digits,color=amber,label='Borrow, then restore')
ax.set_xticks(range(13),range(12,-1,-1))
for i,n in enumerate(digits):
    ax.text(i,n/2,str(n),color='white',ha='center',va='center',weight='bold')
ax.legend(ncols=2,loc='upper left')
ax.set_ylim(0,10)
save(fig,'digits')

fig,ax=plot('One early rounding changes the result','Integer exponent x','Error in units of the final decimal place')
xs=list(range(1,17))
for label,color,off,fn in [('Extended power',teal,-.19,lambda x:value('pow',2,x)),
    ('Public LN, MUL, EXP',amber,.19,lambda x:value('exp',value('mul',x,value('ln',2))))]:
    err=[float((fn(x)-2**x).scaleb(9-D(2**x).adjusted())) for x in xs]
    ax.bar([x+off for x in xs],err,width=.38,label=label,color=color)
    ax.scatter([x+off for x in xs],err,color=color,s=15)
ax.set_xticks(xs)
ax.legend()
save(fig,'powers')

fig,ax=plot('A full turn from a 45-degree kernel','Input in degrees','Value')
xs=list(range(361))
for i in range(8):
    if i%2==0:ax.axvspan(i*45,(i+1)*45,color='#e7eff6')
for op,color in [('sin',teal),('cos',amber)]:
    ax.plot(xs,[float(value(op,x,mode=0)) for x in xs],label=op.upper(),color=color,lw=2.3)
ax.set_xticks(range(0,361,45))
ax.set_xlim(0,360)
ax.legend(ncols=2,loc='lower left')
save(fig,'octants')

fig,ax=plot('Cancellation near zero','k, where x = 10 raised to the power −k','Computed sinh(x) / x')
xs=list(range(5,15))
for label,color,fn in [('Native SINH',teal,lambda x:value('sinh',x)),
    ('Rounded exponentials',amber,lambda x:value('div',value('sub',value('exp',x),value('exp',-x)),2))]:
    ax.plot(xs,[float(fn(D(10)**-k)/D(10)**-k) for k in xs],marker='o',label=label,color=color,lw=2)
ax.legend(loc='lower left')
ax.set_xticks(xs)
ax.set_ylim(-.12,1.15)
save(fig,'small')

cases = [('add','1','.0000000005'),('sub','1','.9999999999'),('mul',23,14),
         ('div',22,7),('sqrt',2),('ln','2.2'),('exp',2),('log10',1000),('exp10',3),
         ('pow',2,3),('pow',-2,3),('pow',0,0),('div',1,0),('div','1e-99',10),
         ('mul','1e99',10),('sqrt',-1),('ln',0)]
cases += [(op,x) for op,x in zip('sin cos tan tan asin acos atan'.split(),[150,150,45,90,'.5','-.5',1])]
cases += [(op,'.5') for op in 'sinh cosh tanh asinh atanh'.split()]
cases += [('acosh',2),('acosh','-1e14'),('atanh',1),('atanh',2),('sinh',231),('tanh','1e99')]
rows=['# Native examples','', 'Generated by [figures.py](figures.py). Angles use DEG. Each call starts with flag 9 clear. A dash means that the output sentinel was preserved.','',
      '| Call | Result | Status | Flag 9 |','|---|---:|---|---|']
for name,*args in cases:
    mode=0 if name in 'sin cos tan asin acos atan'.split() else None
    st,flag,y=run(name,*args,mode=mode)
    status=['OK','DIVZERO','INVALID','OVERFLOW','UNDERFLOW','DOMAIN'][st]
    rows.append(f"| {name}({', '.join(map(str,args))}) | {(y or 0) if y is not None else '—'} | {status} | {int(flag)} |")
(here/'examples.md').write_text('\n'.join(rows)+'\n')
