from test_trans import *
from pathlib import Path
import collections,json
native={n:setup('hp_calc_'+n,[U,C.c_int,F,C.POINTER(U)],C.c_int) for n in ('asin','acos','atan')}
def run():
    data=json.loads((ROOT/'reference/inverse-trig/results.json').read_text())
    counts=collections.Counter();fail=[]
    for case in data:
        op=case['op'];mode=case['mode'];f=Flags(False);out=U(12345)
        status=native[op](int(case['x'],16),mode,C.byref(f),C.byref(out))
        want=(case['status'],int(case.get('result',hex(12345)),16),case['flag9'])
        got=(status,out.value,f.flag9)
        counts[op,mode,status]+=1
        if got!=want:fail.append((op,mode,case['keys'],case['x'],got,want))
    for f in fail[:60]:print(f)
    print('Exact matches',len(data)-len(fail),'/',len(data),dict(counts))
    assert not fail, len(fail)
    for case in data:
        f=Flags(True);out=U(12345)
        status=native[case['op']](int(case['x'],16),case['mode'],C.byref(f),C.byref(out))
        assert status==case['status'] and f.flag9
    for op in native.values():
        for x,mode in [(0,3),(0,-1),(0xA0000000000000,0)]:
            f=Flags(False);out=U(12345)
            assert op(x,mode,C.byref(f),C.byref(out))==2
            assert out.value==12345 and not f.flag9
            f=Flags(False);out=U(12345)
        assert op(0,0,None,C.byref(out))==2 and out.value==12345
        assert op(0,0,C.byref(f),None)==2 and not f.flag9
    print('Sticky flag 9 and invalid input/mode/null arguments: PASS')
if __name__=='__main__':run()
