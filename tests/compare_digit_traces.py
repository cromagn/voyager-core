"""Compare the observer-visible digit routines with a separately built library."""
import ctypes as C
from pathlib import Path
import sys

from test_core import CB, S, State, lib


def snapshot(state):
    return tuple(getattr(state, field) for field, _ in State._fields_)


def trace(library, op, x, y):
    state = State(a=y, c=x, decimal=True)
    rows = []

    @CB
    def observe(pc, ptr, context):
        rows.append((pc, snapshot(ptr.contents)))

    routine = getattr(library, f"hp_{op}_rom")
    routine.restype = C.c_int
    routine.argtypes = [S, CB, C.c_void_p]
    args = [C.byref(state), observe, None]
    if op == "sqrt":
        routine.argtypes += [C.c_uint]
        args.append(0xFFFF)
    status = routine(*args)
    return rows, status, snapshot(state)


def main(baseline):
    # Zero, exact squares, repeating quotients, sparse digits and runs of nines.
    values = [0, 0x1000000000000, 0x2000000000000, 0x3000000000000,
              0x4000000000000, 0x1000000001000, 0x9999999999000]
    for op in ("mul", "div", "sqrt", "exp"):
        total = 0
        for x in values:
            for y in values if op in ("mul", "div") else [0]:
                expected = trace(baseline, op, x, y)
                actual = trace(lib, op, x, y)
                if actual != expected:
                    raise AssertionError((op, hex(x), hex(y), "trace or exit mismatch"))
                total += len(actual[0])
        if not total:
            raise AssertionError(f"{op} produced no trace")
        print(f"{op}: {total} matching snapshots")


if __name__ == "__main__":
    main(C.CDLL(str(Path(sys.argv[1]).resolve())))
