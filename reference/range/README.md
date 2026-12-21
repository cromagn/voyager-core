# HP-15C — exponent range policy

## ROM analysis
At entry to 0x1159 C contains a rounded, normalized result, possibly
with an exponent outside the calculator's normal range. Sign is digit
13, mantissa digits 12..3, exponent digits 2..0 in decimal ten's complement.
The routine works in BCD using the existing ALU, not native C floating point.

| ROM address | Meaning |
|---|---|
| 1159–115B | Zero mantissa: clear all of C |
| 115C–115F | SET DEC, select digit 12, test hundreds digit of exponent |
| 1160–1164 | Negate exponent; valid negative exponent? restore and return |
| 1165–1166 | Double exponent hundreds digit; carry distinguishes positive overflow |
| 1167–1168 | Underflow: C=0 |
| 1169–116C | Overflow: zero digits 0..12, decrement to all nines, zero digit 2, set S0 |
| 116D–116F | Pointer adjustment (P=10 overflow; P=11 underflow), return |

Example: raw +1.8e100 -> exponent 100 -> complement 900;
doubling digit 9 produces carry. Clear digits 0..12, decrement
in decimal to get 09999999999999, clear XS to get 09999999999099.
The sign digit is not touched. Negative exponent -100 (encoded 900)
complements to 100 and doubling digit 1 produces no carry:
the entire result is cleared.

The caller at 1000–1012 calls the range routine, exchanges C/N,
tests scratch S0 and returns immediately if it is clear. Otherwise
it reads RAM register 0x1A via the call to 2946, clears scratch S0,
sets digit 4 to 2, and writes the register at 1011.
Example observed prior RAM value 00000000a00000 -> 00000000a20000.
The C API represents the persistent flag 9 with a bool; no full ROM RAM
layout, stack, keyboard or LCD simulation is implemented.

The HP-15C Owner's Handbook, printed p.61, and Advanced Functions
Handbook, printed p.179, specify saturation and flag 9, underflow to
zero without additional effects and explicit clearing of the flag:
https://literature.hpcalc.org/community/hp15c-oh-en.pdf#page=63
https://literature.hpcalc.org/community/hp15c-afh-en.pdf#page=181

## Validation
Nonpareil commit c347bc1ab20170c253512042f7aac0d952f304ea
ROM SHA256 dea4e861ad2aaa2bba49b5ea4e313a04f4fac9a4abf2516284ecc0f6f394568a
The original ROM is not included. Live test uses actual emulated RPN
keystrokes and checks PC, A/B/C/M/N, P/Q, decimal, carry on entry to
each range instruction and on return, S0 via the test at 1004,
and RAM address/data at 1011 when overflow occurs. The packed calculator
API result and status match the same oracle.
278 cases: 242 normal, 19 overflow, 17 underflow; 2,586 instruction
snapshots, all matching. Raw exhaustive test: 15,984 combinations of
all 999 unambiguous exponents, both signs, four mantissas and both
initial flag states. Explicit sticky-flag and error tests in C.

Live reproduction:
    python3 tests/test_range.py /path/to/trace_nut /path/to/15c.rom /path/to/15c.ncd

See tests/nonpareil/muldiv/muldiv_trace.c for the headless tracer source.
The live run used an empty NCD segment map (no display rendering).
Captured traces are trimmed to the relevant range/caller instructions.
Replay/exhaustive run without external software using make test.
Persistent flag behavior across successive calculator commands is checked
in C and specified by the handbook, not a multi-command live trace.
No test on real hardware. No claim for complex, matrix, STO arithmetic,
full RPN or keyboard/display handling. Exponent 500 is rejected as
ambiguous and unreachable in the currently supported numeric kernels.
