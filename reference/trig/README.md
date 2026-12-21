# Real SIN, COS, TAN — v0.11

## Sources and scope

William E. Egbert, “Personal Calculator Algorithms II: Trigonometric
Functions,” Hewlett-Packard Journal, June 1977, pp. 17–20.
https://vtda.org/pubs/HP_Journal/HP_Journal_1977-06.pdf#page=17

The article explains decimal angle reduction, pseudo-division by elementary
arctangents, shift/add pseudo-multiplication of the resulting digits, and
generation of sine/cosine from tangent or cotangent. It predates the 15C.
The precise firmware instructions and intermediate widths in this version
were recovered from the user's supplied HP-15C ROM disassembly.

| ROM addresses | Purpose |
|---|---|
| 0FD5–0FDA, 2829–2837 | operation flags and angle mode; replaced by native arguments |
| 061F–0699 | sign/quadrant reduction and conversion to radians; degree/grad paths differ from radian path |
| 05DF–061B | BCD table of elementary arctangents |
| 069A–06B5 | residual angle scaling and pseudo-division |
| 06B6–06D8 | decimal shift/add pseudo-multiplication |
| 06D9–06F2, 071B–0723 | tangent/cotangent, near-zero and singularity paths |
| 06F3–06FE, 21FF–2211 | sine/cosine reconstruction: square, add one, square root, reciprocal, sign |
| 2818–2828 | original 13-digit pi/4 constant (0.7853981633975) |
| 1159–116F | range handling, including saturation and flag 9 |

The ROM paths reuse the same BCD arithmetic, not host libm. The generated
static C control-flow lift is limited to the real numeric region. It calls
the existing structured multiplication, division, normalization, addition,
and prepared SQRT helpers at original entry points. No ROM image, CPU
instruction fetch/dispatch, keyboard or physical RAM is needed at runtime.
The remaining local scratch array reproduces temporary register exchanges
in 101E–1034; it does not emulate the RPN stack.

This is an initial native trig translation, not a fully structured
high-level refactor of all trig loops. The generated C is intentionally
labelled by ROM address to preserve auditability. Complex numbers and
inverse/hyperbolic trig are not implemented. Unsupported edges fail closed.

## Validation

999 captured real-mode Nonpareil key operations (333 for each function,
111 per operation/mode; 990 distinct function/mode/input tuples).
Result word, numeric status and flag 9 agree in every case:
928 normal, 64 underflow, 7 overflow. These include quadrants, negative
arguments, exact and nearby poles, very small numbers and exponents up
to 99. Results are compared after original range handling, not to the
host's mathematical library. In particular TAN(90 DEG) saturates and
sets flag 9; SIN(0 DEG) has an internal underflow path but returns zero.

This is an output-level differential test against recorded Nonpareil
runs, not an instruction-by-instruction comparison or physical-calculator
test. Large radian arguments may lose substantial accuracy owing to
finite-precision reduction; reproducing the ROM is not proof of
mathematical accuracy for every input.

The original ROM was not altered. The headless tracer used the g-shift
harness (E = g key), then 7, 8, 9 to select DEG, RAD, GRAD. The actual
packed input at 061F is recorded, not a conversion from the key string.
The previous tracer sources are retained under tests/nonpareil.
Regenerate the captures:
    python3 tools/trace_trig.py TRACE_GSHIFT ROM NCD reference/trig/results.json
Regenerate the static lift (ROM in address:word format):
    python3 tools/lift_trig.py ROM > math/trig_lift.inc
Test: make test

## v0.12 refactor

The preceding description documents v0.11; in v0.12 the generated static
lift is no longer compiled. math/trig.c now has structured stages
prepare_angle, choose_angle_scale, reduce_quadrants,
reduce_octant_and_convert, prepare_residual, pseudo_divide,
pseudo_multiply, form_ratio and finish_trig. Auxiliary functions load
BCD constants and prepare the shared extended arithmetic. All original
NUT opcodes, pointer operations and control-flow annotations for these
paths are embedded in block comments immediately before the C stage.
The old generated C and its wrapper are preserved as line comments in
v0.11-lift.c.txt and v0.11-wrapper.c.txt. The old lift generator is kept
for historical reproducibility; it has no role in the v0.12 build.
The source is still deliberately register/ALU-oriented to preserve the
decimal semantics rather than use C floating point. A local ALU-operation
budget guards against unforeseen loops (it is not a NUT cycle counter).

Verified 999 original captured results and 43,173 additional calculations
against v0.11, with status and sticky overflow flag matched. The latter
are compatibility tests using the previous C implementation as oracle,
not further Nonpareil captures. Real input only, no hardware test or
exhaustive proof. See regression-v0.12.txt for the executed tests.
