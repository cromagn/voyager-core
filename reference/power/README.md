# HP-15C LOG, 10^x and y^x — v0.10

## Documentation
- W. E. Egbert, Personal Calculator Algorithms IV: Logarithmic Functions,
  HP Journal, April 1978, pp. 29–32:
  https://hparchive.com/Journals/HPJ-1978-04.pdf#page=29
- HP Journal, November 1976, p.17: explains why the HP-91 improved
  y^x by retaining more digits between LN, multiplication and EXP:
  https://hparchive.com/Journals/HPJ-1976-11.pdf#page=17

The papers explain the method; the specific Voyager addresses, register
layout and precision paths are reconstructed from the supplied 15C ROM.

## Reconstruction
- LOG: 0F89–0F90 calls LN (12BD), clears M, loads ln(10) with 1228,
  swaps the extended logarithm into B and jumps into division at 0F63.
  A retains its exponent/sign; B has the 13-digit internal mantissa.
  The rounded public LN output C is not reused.
- 10^x: 0EBB–0EC3 uses N (saved x) and the original ln(10) constant,
  loads the extended multiplier entry 0EE3 then goes to 1354.
- y^x: 1286–12AC selects real base, tests integer/parity if negative,
  then calls 12AD (LN with flag 6 set). Zero base branches
  12B3–12BB (0^positive = 0, otherwise error). Nonzero base takes
  134E–1353: native parameter handoff replaces RAM/stack code 1037,
  reusing extended multiplication 0EE5 with LN A/B and exponent C/M.
- Both power paths recover M (pre-rounding product) at 1354,
  adjust for a leading nonzero sign-position digit (1355–135A),
  and enter prepared exponentiation at 1185. They do not consume
  the rounded public multiplication result.

The negative-base integer/parity test is expressed directly on the
canonical decimal digits rather than reproducing the register shifts
at 1290–12A5. Native y^x omits keyboard/complex/RAM/stack dispatch;
there is no claim of instruction-level equivalence for that wrapper.
No changes to the earlier public LN/EXP paths.

## Validation
ROM canonical text SHA256:
dea4e861ad2aaa2bba49b5ea4e313a04f4fac9a4abf2516284ecc0f6f394568a
(Reconstructed from the original disassembly, exact hash match.)
Headless Nonpareil baseline from earlier MUL/DIV harness; a copy of the
tracer executable changed only its 'E' input-key mapping (ENTER 0x84 to
g 0x78) for LOG. The original ROM was not altered. G-shift source
variant is retained in tests/nonpareil/trans_trace.c; ENTER source in
tests/nonpareil/muldiv/muldiv_trace.c. Empty LCD map disables rendering.

Captured real keystroke results after original range handling:
149 LOG + 149 EXP10 + 509 POW, all 807 results/statuses/flag9 identical.
LOG/EXP10 also replay every captured numerical address, carry, A/B/C/M/N,
P/Q and decimal mode, including final state:
102,962 + 137,331 = 240,293 snapshots, no differences.
POW compares output/status/flag9 only, not a full register trace,
because the RPN input handoff was replaced with native arguments.

Reference input words are taken directly from the ROM trace, not parsed
from the textual key sequence (a leading decimal point can reduce the
number of accepted digits). 7,500 additional Decimal checks, 80 digits,
maximum sampled errors (ULP) about 0.503 LOG, 0.574 EXP10, 1.051 POW.
Not a proof of correctly rounded results, global accuracy, or physical
hardware equivalence. Domain/underflow/overflow and sticky flag tested.

Regenerate: python3 tools/trace_power.py TRACE_ENTER TRACE_GSHIFT ROM NCD reference/power/traces.zip
Run: make test

Explicit demonstration: native 2^3 gives 8.000000000; calling the
public rounded LN, MUL, EXP sequentially gives 8.000000003. Both
results are reproducible by the new test suite.
