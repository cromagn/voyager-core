"""Optional regression against a compiled, unmodified v0.8 library.

Usage: python3 tests/test_trans_compat.py /path/to/v0.8/libhpcore.so
"""
import ctypes as C
import random
import sys
from pathlib import Path

class Flags(C.Structure):
    _fields_ = [('flag9', C.c_bool)]

def load(path):
    lib = C.CDLL(str(Path(path).resolve()))
    result = {}
    for op in ('ln', 'exp'):
        fn = getattr(lib, 'hp_calc_' + op)
        fn.argtypes = [C.c_uint64, C.POINTER(Flags), C.POINTER(C.c_uint64)]
        fn.restype = C.c_int
        result[op] = fn
    return result

def invoke(fn, x, flag):
    f = Flags(flag)
    out = C.c_uint64(0x123456)
    status = fn(x, C.byref(f), C.byref(out))
    return status, out.value, f.flag9

def main():
    old = load(sys.argv[1])
    new = load(Path(__file__).resolve().parents[1] / 'libhpcore.so')
    rng = random.Random(9015)
    for op in new:
        for i in range(20000):
            if i == 0:
                x = 0
            else:
                mantissa = rng.randrange(10**9, 10**10)
                exponent = rng.randrange(-99, 100) if i % 2 else rng.randrange(-5, 6)
                negative = rng.randrange(2)
                x = int(f'{9*negative}{mantissa:010d}{exponent%1000:03d}', 16)
            flag = bool(i % 2)
            a, b = invoke(old[op], x, flag), invoke(new[op], x, flag)
            assert a == b, (op, hex(x), flag, a, b)
        print(f'{op}: 20,000 v0.8/v0.9 status, packed result and flag comparisons, PASS')

if __name__ == '__main__':
    main()
