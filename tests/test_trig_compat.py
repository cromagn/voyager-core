"""Differential check against a compiled v0.11 library.
Usage: python3 tests/test_trig_compat.py /path/to/v0.11/libhpcore.so
Uses the exact same packed BCD inputs, not binary floating point."""
from test_trig import *
import sys
def main(path):
    old=C.CDLL(path)
    ref={}
    for name in native:
        func=getattr(old,'hp_calc_'+name)
        func.argtypes=[U,C.c_int,F,C.POINTER(U)]
        func.restype=C.c_int
        ref[name]=func
    rng=random.Random(151512)
    values=[(10**9,e,neg) for e in range(-99,100) for neg in (False,True)]
    values += [(9999999999,e,neg) for e in range(-99,100) for neg in (False,True)]
    values += [(rng.randrange(10**9,10**10),rng.randrange(-99,100),bool(rng.randrange(2))) for _ in range(3100)]
    # Angles with modest exponent, including nearby multiples of 45 DEG.
    values += [(rng.randrange(10**9,10**10),rng.randrange(-4,8),bool(rng.randrange(2))) for _ in range(900)]
    words=[0]
    for m,e,neg in values:
        x=U();assert encode(Real(m,e,neg),C.byref(x));words.append(x.value)
    counts=collections.Counter()
    for x in words:
        for mode in range(3):
            for op,fn in native.items():
                a,b=U(12345),U(12345);initial=bool(rng.randrange(2));f,g=Flags(initial),Flags(initial)
                got=fn(x,mode,C.byref(f),C.byref(a))
                want=ref[op](x,mode,C.byref(g),C.byref(b))
                assert (got,a.value,f.flag9)==(want,b.value,g.flag9),(op,mode,hex(x),got,hex(a.value),want,hex(b.value))
                counts[op,mode]+=1
    print('v0.11 vs structured trig:',sum(counts.values()),'exact matches',dict(counts))
if __name__=='__main__':main(sys.argv[1])
