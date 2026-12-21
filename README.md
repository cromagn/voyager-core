# HP Core 0.3 — Native NUT ALU, real format and SQRT

Independent native C99 arithmetic library for the HP Voyager project.
Based on documentation, the user's supplied HP-15C ROM disassembly,
captured original firmware execution traces, and historical HP mathematics.
Not an instruction-fetch emulator and not full calculator firmware.


## Native ALU (new in v0.3)

The original v0.2 primitives remain unchanged. The new `nut/alu.c`
implements all 32 class-2 operations through two interfaces:

    nut_alu(&state, NUT_C_INC, NUT_W);
    nut_alu_opcode(&state, 0x22e);

The second API optionally decodes original 10-bit instruction words;
it is not a CPU emulator or a requirement for writing structured C math.
The class-2 encoding is (operation << 5) | (field << 2) | 2.
In addition it supports SETDEC, SETHEX, whole-word AND/OR and RCR.

The representation is a uint64_t with only the low 56 bits used (14
packed nibbles). Hex/decimal mode changes the arithmetic radix without
converting register contents. Carry is local to the result: overflow for
addition, borrow for subtraction, or the Boolean result of a test.
For an invalid operation, field, pointer or noncanonical decimal
arithmetic operand, the new checked entry points return false and leave
the state unchanged. Non-arithmetic bit operations do not require BCD data.

Tests: 142,464 independently evaluated class-2 cases spanning all 256
encodings in each radix, including exhaustive single-nibble operand
pairs; 20,000 logical, rotate and mode cases; negative API tests.
All pre-existing regression tests also pass, including the recorded
Nonpareil SQRT traces. The new ALU tests use a separate Python integer
oracle, not a fresh differential run against Nonpareil. Full behavior
on A-F digits in decimal arithmetic, undocumented silicon quirks,
instruction timing, previous-carry pipeline semantics, peripherals and
the CPU execution loop are outside the current fidelity claim.
Unsigned/signed interpretation and 64-bit HP-16C operations belong
in a future layer above this 56-bit ALU.

Reference: NUT opcode tables and fields, based on Nonpareil:
https://kerouanton.github.io/hp-voyager-internals/hp15c/instruction-set.html

Standalone demo (no math library, no emulator):

    cc -std=c99 -I nut nut/nut.c nut/alu.c examples/alu_demo.c -o alu_demo
    ./alu_demo

## Design (retained from v0.1)

Five logical 56-bit registers A/B/C/M/N, packed in uint64_t; P/Q digit pointers;
eight fields P, X, WP, W, PQ, XS, M, S. PQ extends from P to nibble 13 when
P > Q. Nibble 0 is least-significant. BCD and hexadecimal arithmetic, field-local
carry/borrow, copy/exchange, shifts, comparisons and literal loading.
Outside-field digits are preserved. Decimal operations require canonical
BCD digits in their selected operands. Mixed/noncanonical BCD behavior is not
modeled. The generic API does not enforce each native instruction's operand
restrictions. No implicit global CPU cycle is modeled.

## Numeric format (new)

math/real.h exposes hp_real_encode and hp_real_decode. A word represents:
sign (nibble 13: 0 positive, 9 negative), 10-digit normalized mantissa
(nibbles 12..3), exponent (nibbles 2..0, ten's complement). Exponent range
-99..99, zero is canonical 00000000000000. For example:
02000000000998 represents 2*10^-2; 92000000000000 represents -2.
The API uses a binary integer only for transport and format validation,
not for evaluating the square root.

## Complete real SQRT (new)

math/sqrt.c uses structured C and BCD operations at all stages of the numeric
routine, from entry 0FA3 to normal return (0F10 or 0F13); negative arguments
exit at entry to the ROM's error routine 1385. No libm, no floating point.
The previous normalized function and digit-loop API remain available.

- hp_sqrt_real(word, &result): pure packed HP-real interface; returns
  HP_SQRT_OK, HP_SQRT_DOMAIN (corresponds to HP Error 0), or
  HP_SQRT_INVALID. The caller implements the displayed error.
  Output is not modified on failure.
- hp_sqrt_rom(&state, observer, context, return_pc): lower level routine
  operating on logical NUT state with C=input, decimal mode, P selected,
  canonical input. Observer yields original address and current register
  snapshot; return_pc is an observer label, not a native stack address.

### Address-to-algorithm mapping

| ROM address | Role |
|-------------|------|
| 0FA3–0FAF | Separate mantissa/exponent, reject negative, detect zero |
| 0FB1–0FBF | Scale mantissa by 5; calculate 5 times exponent in a rearranged decimal representation; complement path handles negative exponent |
| 0FC0–0FCA | Use parity; shift appropriate mantissa and exponent fields; build trial seed 5 |
| 0FCB–0FD4 | Trial subtraction, increment, undo borrow, shift, repeat |
| 0F04–0F15 | Round using doubling of three guard digits, restore exponent/sign, canonicalize zero |

Mathematical provenance: William E. Egbert, "Personal Calculator Algorithms I:
Square Roots", HP Journal, May 1977, p. 22 onward:
https://hparchive.com/Journals/HPJ-1977-05.pdf#page=22
The article derives a digitwise update from the difference between squares:
for previous approximation a and next digit b at decade j, the incremental
square is 2*a*b*10^j + (b*10^j)^2. The next digit is chosen so that the
remainder stays nonnegative. The firmware avoids multiplication in the digit
loop by sequential subtraction of incremented trial quantities. The HP
calculator newsletter (June 2008, p. 9) also explains the half-square identity
sum(k-1/2, k=1..n)=n^2/2:
https://h20331.www2.hp.com/Hpsub/downloads/HP_0608_Calc_eNL_Final.pdf#page=9
The mathematical principle matches the loop observed in the HP-15C dump.
The paper predates the 15C; the precise register handling, exponent and
rounding paths are reconstructed from the later ROM, not attributed to
the paper. The overflow-after-rounding path 0F0A–0F0C exists in the disassembly
and is implemented but not exercised by our canonical input tests.

## Build and test

On Linux with a C99 compiler, make, Python 3 (standard library only):

    make test

Embedded compilation uses nut/nut.c, nut/alu.c, math/real.c and math/sqrt.c.
No libm, heap allocation, or emulator required by the library.
The test harness uses Linux shared library/Python ctypes.

- v0.1 tests repeated unchanged: fields, LC/pointers, randomized arithmetic,
  packed input, exact normalized sqrt, 9 digit-loop traces.
- v0.2 full real sqrt: 31,592 positive inputs across all 199 exponents;
  exact integer midpoint oracle for correctly rounded 10-digit result;
  398 negatives, zero, five invalid encodings.
- Full numeric route 0FA3–return or 1385: 11 captured input cases, 2,485 states.
  A/B/C/M/N/P/Q, decimal mode, carry and address match every available
  snapshot. Traces come from Nonpareil, not physical hardware. Selector was
  not recorded in the older traces; P selection is assumed, consistent
  with observed pointer changes. Original caller return address was 0096.
  No exhaustive claim about original ROM is made.

reference/sqrt_traces.zip contains earlier captured CSVs (not a ROM).
reference/hp15c_sqrt.asm contains our previous annotated routine.
tests/results.txt records the run. The original error handler after 1385,
complex-mode SQRT, the RPN stack, matrix operations and display are out of
scope. No performance work was attempted in v0.2.

## Architecture references

- Advanced Software Development Tools Programming Manual, TEF instructions
  (p. 44 printed), field definition, PQ behavior, arithmetic status:
  https://literature.hpcalc.org/community/hp41-adv-software-dev.pdf#page=50
- ProtoSYSTEM Owner's Manual, class 2 fields:
  https://literature.hpcalc.org/community/hp41-protosystem.pdf#page=15

Next: reconstruct multiplication and division from original ROM and
historical literature, preserving decimal precision and rounding.
