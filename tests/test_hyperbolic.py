from test_trans import *
import collections,json
native={n:setup('hp_calc_'+n,[U,F,C.POINTER(U)],C.c_int)
        for n in ('sinh','cosh','tanh','asinh','acosh','atanh')}

def run():
    data=json.loads((ROOT/'reference/hyperbolic/results.json').read_text())
    counts=collections.Counter();fail=[]
    for case in data:
        op=case['op'];f=Flags(False);out=U(12345)
        status=native[op](int(case['x'],16),C.byref(f),C.byref(out))
        want=(case['status'],int(case.get('result',hex(12345)),16),case['flag9'])
        got=(status,out.value,f.flag9)
        counts[op,status]+=1
        if got!=want:fail.append((op,case['keys'],case['mode'],case['x'],got,want))
        f=Flags(True);out=U(12345)
        assert native[op](int(case['x'],16),C.byref(f),C.byref(out))==case['status']
        assert f.flag9 and out.value==want[1]
    for failure in fail[:60]:print(failure)
    print('Exact matches',len(data)-len(fail),'/',len(data),dict(counts))
    assert not fail,len(fail)
    for op in native.values():
        for x in (0xA0000000000000,0x01000000000100,0x00000000000001):
            f=Flags(False);out=U(12345)
            assert op(x,C.byref(f),C.byref(out))==2
            assert out.value==12345 and not f.flag9
        f=Flags(False);out=U(12345)
        assert op(0,None,C.byref(out))==2 and out.value==12345
        assert op(0,C.byref(f),None)==2 and not f.flag9
    print('Sticky flag 9, unchanged output on errors, invalid/null arguments: PASS')

if __name__=='__main__':run()
