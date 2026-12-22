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

    signed_sum = op in ("add", "sub")
    name = "addsub" if signed_sum else op
    routine = getattr(library, f"hp_{name}_rom")
    routine.restype = C.c_int
    routine.argtypes = [S, CB, C.c_void_p]
    args = [C.byref(state), observe, None]
    if signed_sum:
        routine.argtypes = [S, C.c_bool, CB, C.c_void_p]
        args.insert(1, op == "sub")
    if op == "sqrt":
        routine.argtypes += [C.c_uint]
        args.append(0xFFFF)
    status = routine(*args)
    return rows, status, snapshot(state)


def main(baseline):
    # Zero, exact squares, repeating quotients, sparse digits and runs of nines.
    values = [0, 0x1000000000000, 0x2000000000000, 0x3000000000000,
              0x4000000000000, 0x1000000001000, 0x9999999999000]
    # Include near cancellation, a half unit at the last retained place,
    # 9.999999999 + 5e-10, and gaps beyond the alignment window.
    magnitudes = values[1:] + [0x4999999999990, 0x5000000000990, 0x5000000001990,
                               0x1000000000987, 0x1000000000901, 0x9999999999099]
    signed = [0] + magnitudes + [v | 0x90000000000000 for v in magnitudes]
    for op in ("add", "sub", "mul", "div", "sqrt", "exp"):
        operands = signed if op in ("add", "sub") else values
        total = 0
        visited = set()
        for x in operands:
            for y in [0] if op in ("sqrt", "exp") else operands:
                expected = trace(baseline, op, x, y)
                actual = trace(lib, op, x, y)
                if actual != expected:
                    raise AssertionError((op, hex(x), hex(y), "trace or exit mismatch"))
                total += len(actual[0])
                visited.update(pc for pc, _ in actual[0])
        if op in ("add", "sub"):
            # Guard decade, discarded operand, rounding carry, zero, left shift.
            missing = {0x10EB, 0x10FA, 0x0F0A, 0x0F11, 0x0F1E} - visited
            if missing:
                raise AssertionError((op, "uncovered paths", missing))
        if not total:
            raise AssertionError(f"{op} produced no trace")
        print(f"{op}: {total} matching snapshots")


if __name__ == "__main__":
    main(C.CDLL(str(Path(sys.argv[1]).resolve())))
