"""Compare calculator APIs against a separately built baseline shared library.

Run after make: python3 tests/compare_numeric.py /absolute/path/to/old/libhpcore.so
"""
import ctypes as C
import random
import sys
from pathlib import Path
from test_trans import Flags, Real, U, encode, lib

BINARY = "add sub mul div pow".split()
ANGULAR = "sin cos tan asin acos atan".split()
UNARY = "sqrt ln exp log10 exp10 sinh cosh tanh asinh acosh atanh".split()


def inputs(rng):
    yield 0
    for exponent in range(-99, 100):
        for mantissa in (1000000000, 9999999999, rng.randrange(10**9, 10**10)):
            for negative in (False, True):
                word = U()
                if not encode(Real(mantissa, exponent, negative), C.byref(word)):
                    raise ValueError("Invalid generated operand")
                yield word.value


def bind(library, name):
    op = getattr(library, 'hp_calc_' + name)
    operands = [U, U] if name in BINARY else [U]
    if name in ANGULAR:
        operands.append(C.c_int)
    op.argtypes = operands + [C.POINTER(Flags), C.POINTER(U)]
    op.restype = C.c_int
    return op


def evaluate(op, args, sticky):
    flags, result = Flags(sticky), U(12345)
    status = op(*args, C.byref(flags), C.byref(result))
    return status, result.value, flags.flag9


def main(baseline):
    if Path(baseline).samefile(lib._name):
        raise ValueError("Use a separate baseline build")
    old = C.CDLL(str(Path(baseline).resolve()))
    rng = random.Random(1516)
    words = list(inputs(rng))
    count = 0
    for name in BINARY + UNARY + ANGULAR:
        before, after = bind(old, name), bind(lib, name)
        for word in words:
            if name in ANGULAR:
                cases = [(word, mode) for mode in range(3)]
            elif name in BINARY:
                cases = [(word, rng.choice(words)), (word, word)]
            else:
                cases = [(word,)]
            for args in cases:
                sticky = bool(rng.getrandbits(1))
                want = evaluate(before, args, sticky)
                got = evaluate(after, args, sticky)
                if got != want:
                    raise AssertionError((name, args, sticky, want, got))
                count += 1
    print(count, "exact status, packed output and flag comparisons passed")


if __name__ == "__main__":
    main(sys.argv[1])
