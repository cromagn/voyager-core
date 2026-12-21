# HP Core 0.13 — native BCD real arithmetic

> **Licensing:** MIT applies only to the original components specified in [NOTICE.md](NOTICE.md). HP-derived and third-party material is excluded; see [THIRD_PARTY.md](THIRD_PARTY.md). The repository is not wholly MIT-licensed.

**Release 0.13:** ROM assembly annotations for all existing real arithmetic kernels; no executable changes. Run `make test` from this directory.
Independent native C99 arithmetic library for the HP Voyager project.
Based on documentation, the user's supplied HP-15C ROM disassembly,
captured original firmware execution traces, and historical HP mathematics.
Not an instruction-fetch emulator and not full calculator firmware.



## v0.6: ADD/SUB, original HP real floating-point arithmetic

Added `math/addsub.c` and `math/addsub.h`, exported through `hp_core.h`.
Public calls `hp_add_real(y,x,&result)` and `hp_sub_real(y,x,&result)`
share the canonical 56-bit packed BCD format and range statuses used by
MUL/DIV. The observer-compatible native C numeric routine
`hp_addsub_rom(&state, subtract, observer, context)` begins at
10BF for addition, 10BE for subtraction. It uses structured branches
and ALU primitives, no fetch/decode emulator or floating point.

| ROM address | Role |
|---|---|
| 10BE | Negate sign nibble for subtraction |
| 10BF–10CB | Separate sign/mantissa; bias exponents by +500 |
| 10CC–10E3 | Zero handling; order by exponent then mantissa |
| 10E4–10F0 | Different signs: complement, extra decade when exponents differ |
| 10F1–10FA | Align smaller operand by decimal shift with sign extension |
| 10FB–1106 | Add, remove exponent bias |
| 0EF8–0F1F | Shared normalization and rounding |

The existing MUL normalization and finalizer were factored into private
shared functions (declared in finalize.h), with no intended change
in behavior. SQRT's existing observer path is unchanged.

Validation:
- 406 actual ROM executions (203 ADD + 203 SUB), re-executed with the
  retained pinned Nonpareil harness binary; 70,185 pre-instruction
  register snapshots plus 406 return states, zero mismatches.
- Independent Python Decimal oracle: 26,613 pairs for both ADD and SUB,
  53,226 comparisons, zero differences. All earlier regression suites pass.
- The tests compare the numeric core, not the real physical CPU or UI.
  The original overflow/underflow policy is not implemented; canonical
  API reports statuses without writing output.
- Reference traces, hashes, assembly and live recapture procedure:
  `reference/addsub/`.

## v0.5: integrated multiplication and division

Native C99 implementation of the real numeric routines discovered in the
HP-15C ROM, using the existing v0.4 ALU; no instruction-fetch loop, binary
floating-point or libm. The packed real API is available via `hp_core.h`:

    hp_mul_real(y, x, &result);
    hp_div_real(y, x, &result);  /* Y / X, RPN operand order */
    hp_sqrt_real(x, &result);

All three consume and produce the same canonical 56-bit HP-real format.
The original lower-level MUL/DIV entries remain available in math/muldiv.h
with observers for ROM instruction addresses. The MUL/DIV wrappers validate
canonical inputs and leave output unchanged on error. They return
HP_MD_OK, HP_MD_DIVZERO, HP_MD_INVALID, HP_MD_OVERFLOW, or HP_MD_UNDERFLOW.
The last two represent an explicit library API policy: the rounded result
exponent is outside -99..99. They are NOT an implementation of the HP
calculator's overflow flag, saturation or underflow-to-zero display behavior.
No RPN stack, complex/matrix operations or calculator UI is included.

| Routine | ROM address | Method |
|---|---|---|
| MUL | 0EE1–0EF6 | Decimal digitwise repeated addition |
| DIV | 0F5F–0F84 | Decimal restoring division |
| SQRT | 0FA3–0FD4 | Digitwise trial subtraction |
| Result normalization and rounding | 0F00–0F15, 0F1B–0F1F | Decimal guard digits, half-up rounding |

The finalizer logic is deliberately kept in both modules to retain the
previous SQRT observer behavior without changing that tested path.

### v0.5 actual test results

- All previous `make test` regression suites passed.
- Replayed 444 instruction snapshots (and two return states) from stored
  actual Nonpareil key traces, including A/B/C/M/N/P/Q, decimal and carry.
- All 238 recorded numeric results from the earlier Nonpareil campaign
  reproduced in the integrated C kernel. Previous campaign compared 65,046
  instruction states; these full traces were not all retained, so v0.5
  rechecks 238 final words and the two retained full traces, not 65,046 states.
- Independent Python Decimal oracle: 22,365 operand pairs, both operations
  (44,730 comparisons), no differences, including signs, zero, extreme
  exponents, rounding ties and explicit range statuses. Tests are not
  exhaustive and do not establish silicon equivalence.
- The upstream Nonpareil checkout was not available at integration time;
  the new integration was validated by replay and regression tests, rather
  than a fresh live Nonpareil run. Earlier live campaign artifacts are
  preserved in `reference/muldiv/`.

Run `make test` with GCC and Python 3. To recapture live traces when a
checkout of the pinned Nonpareil version is available:

    make
    python3 tests/nonpareil/muldiv/validate.py /path/to/nonpareil

A standalone example:

    cc -std=c99 -O2 nut/*.c math/*.c examples/math_demo.c -o math_demo
    ./math_demo

## v0.4: differential validation against actual Nonpareil

Reference: Eric Smith's Nonpareil, upstream git commit
`c347bc1ab20170c253512042f7aac0d952f304ea`.
The two CPU/digit source hashes also match the earlier SQRT trace experiment:
- proc_nut.c: ebfc4a5e8784f4c594813b9ac8e0b43e16695c8775ab5cd9f13249657e11ace6
- digit_ops.c: 71dfbf1c437cda8fd8ca91d56e7ca214bbae8ef413662c9b466fe00f060525ad

Reproduce (requires GCC or compatible C compiler and a local checkout):
    
    git clone https://github.com/brouhaha/nonpareil.git
    git -C nonpareil checkout c347bc1ab20170c253512042f7aac0d952f304ea
    tests/nonpareil/run.sh ./nonpareil
    tests/nonpareil/run.sh ./nonpareil quirks
    make test

The headless harness compiles unmodified upstream CPU, digit arithmetic,
LCD and disassembler sources, stubbing unrelated GUI/keyboard/audio glue.
It injects a single instruction at ROM address 0 and calls execute_cycle.
For each step it compares A/B/C/M/N, P/Q, active pointer, decimal mode
and carry. No original calculator ROM is needed for this test.
The upstream code is not redistributed in this archive.

Every class-2 encoding is tested for all 14 x 14 pointer pairs and
both active pointer selections, with four cases (zeros, maximum digits,
two random cases) per combination in each radix/input category.
Each build runs another 180,000 fixed-opcode cases and 500,000 consecutive
ALU instruction steps. Both builds use the same deterministic inputs.
The baseline v0.3 matched 1,264,877 cases and rejected 119,347.
v0.4 matches all 1,884,224 cases per build, including the sequential tests.
Default and NUT_BUGS builds combined: 3,768,448 comparisons, zero mismatches.
There were 11,783 triggers of the optional AND/OR legacy behavior.

Changes:
1. Decimal arithmetic now accepts any 4-bit digit, including A-F.
   The digit computation retains only its low four bits after decimal
   correction. The integer-number encoder/decoder still validates BCD.
2. Optional nut_alu_step(state, context, opcode) models the Nonpareil
   NUT_BUGS logical quirk when context.emulate_logic_quirk is true.
   After a carry with the last arithmetic field ending at digit 13,
   AND/OR can copy the resulting C[0] into A[13] and C[13].
   This extra mode is opt-in; regular mathematical primitives are unchanged.
   Context must be maintained across ALU sequences, not assumed to emulate
   intervening unimplemented non-ALU instructions.

These are differential comparisons against a pinned software model, not
exhaustive tests of every 56-bit operand combination or physical chip.
See tests/nonpareil/*.txt for raw output of the runs. Previous SQRT tests
still pass, including all 199 exponents and recorded execution traces.

## Native ALU (introduced in v0.3, validated and extended in v0.4)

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
For an invalid operation, field, pointer or out-of-range register value,
the checked entry points return false and leave
the state unchanged. Non-arithmetic bit operations do not require BCD data.

Tests: 142,464 independently evaluated class-2 cases spanning all 256
encodings in each radix, including exhaustive single-nibble operand
pairs; 20,000 logical, rotate and mode cases; negative API tests.
All pre-existing regression tests also pass, including the recorded
Nonpareil SQRT traces. The original ALU tests use a separate Python integer oracle. The new
differential suite executes actual Nonpareil CPU cycles (see below).
Instruction timing, undocumented silicon behavior outside the modeled
quirk, full CPU pipeline semantics, peripherals and the execution loop
remain outside our fidelity claim.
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
Outside-field digits are preserved. As of v0.4, decimal operations
also accept noncanonical A-F digits with correction semantics validated
against Nonpareil. The numeric format API still requires valid BCD. The generic API does not enforce each native instruction's operand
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

Embedded compilation uses nut/nut.c, nut/alu.c, math/real.c, math/sqrt.c, math/muldiv.c and math/addsub.c.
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

Next: investigate the transcendental routines, preserving decimal precision and rounding.

## v0.7 — HP-15C range checker and persistent overflow flag

New: math/range.c and math/range.h. Original range routine 1159–116F
uses BCD ALU primitives. No floating-point operations or CPU emulation
are added. Public calculator-level functions hp_calc_add/sub/mul/div/sqrt
apply the original range policy to the rounded numeric core result.
A separate hp_calc_flags object (initialize with {0}) preserves flag 9
across calls; hp_calc_clear_flag9() clears it.

- Overflow: output saturated to +/-9.999999999e99, flag9 set, status
  HP_MD_OVERFLOW. Underflow: output canonical zero, flag9 unchanged,
  status HP_MD_UNDERFLOW. Normal operation leaves flag9 unchanged.
- Domain or divide-by-zero: no change to output or flag, return
  HP_MD_DOMAIN or HP_MD_DIVZERO. Invalid arguments: HP_MD_INVALID.
- Old hp_*_real functions retain previous computational API semantics
  (range failures leave output unchanged). Existing ABI unchanged;
  HP_MD_DOMAIN appended to the status enum for the new calculator API.
- Build embedded programs with math/range.c in addition to earlier files.

    hp_calc_flags flags = {0};
    nut_word a, b, result;
    hp_real_encode((hp_real_parts){1000000000, 99, false}, &a);
    hp_real_encode((hp_real_parts){1000000000, 1, false}, &b);
    hp_md_status status = hp_calc_mul(a, b, &flags, &result);
    /* status=HP_MD_OVERFLOW, result=0x09999999999099, flags.flag9=true */

See reference/range/README.md for ROM analysis and validation scope.
278 live Nonpareil inputs, 2,586 matching states, 15,984 independent
raw range combinations; full regression via make test.

## v0.8 — real natural logarithm and exponential

New: math/trans.c, math/trans.h and generated math/trans_lift.inc.
The build now includes math/trans.c; no libm required. Native C static
control-flow lift of the real numerical ROM regions (1181 EXP, 12BD LN).
The shared logarithm weight accumulation loop is hand-structured.
A full high-level refactor of the remaining kernels is still pending.
See reference/transcendental/README.md for the original HP algorithm,
ROM address mapping, exact BCD constants and reproduction instructions.

    hp_calc_flags flags = {0};
    nut_word x, result;
    hp_real_encode((hp_real_parts){2000000000, 0, false}, &x);
    hp_calc_ln(x, &flags, &result);  /* 0.6931471806 */
    hp_calc_exp(x, &flags, &result); /* 7.389056099 */

696 live Nonpareil operations, 507,783 matching numeric snapshots;
6,843 independent Decimal checks. Existing range/error/flag policies
retained. Replay and regression with make test.

## v0.9 — structured C for LN and EXP

Drop-in upgrade from v0.8. The public API, packed BCD format, range
policy and observer addresses are unchanged. The real-mode kernels now
use ordinary C functions, loops and conditionals without generated
labels, jumps, a CPU interpreter, binary floating point or libm.

- EXP: sign/decade reduction, pseudo-division by logarithm weights,
  shift/add reconstruction, near-zero and large-argument paths.
- LN: domain check, reduction (including a separate near-unity path),
  pseudo-multiplication, residual correction, weighted accumulation.
- Logarithm weights loaded using the original decimal digit sequences.
- Shared private entry points for division, add-one (addition kernel),
  normalization and rounding eliminate previously duplicated ROM lifts.
- The previous generated math/trans_lift.inc stays in the source tree as
  a reference only; the compiler no longer includes it.
- Observer callbacks are intended for inspection, not mutation.
- Internal shared routine loops are bounded by their digit/field logic;
  the transcendental-specific 100,000-observation guard now counts
  local operations only. Raw entry validates the 56-bit register width.

Run `make clean && make test`. For an optional extra differential test,
compile v0.8 separately and run
`python3 tests/test_trans_compat.py /path/to/v0.8/libhpcore.so`.

Scope remains real LN/EXP; complex mode, keyboard dispatch, stack and
physical-hardware verification are not included. Saved Nonpareil traces
are replayed, not regenerated in this release.

## v0.9.1 — integrated distribution

All v0.8 sources and fixtures plus the v0.9 refactor are included. The
v0.9 incremental installation document is retained for historical
reference; it is not needed for this standalone distribution.
No arithmetic changes in this packaging release. The v0.9.1 test log
records a fresh clean build and regression.

## v0.10 — LOG, 10^x and y^x (real mode)

Added `hp_calc_log10(x, &flags, &result)`,
`hp_calc_exp10(x, &flags, &result)` and
`hp_calc_pow(y, x, &flags, &result)`. Existing APIs are unchanged.
LOG and EXP10 have observer-compatible raw entrances (0F89 / 0EBB).
No binary floating-point or libm is used; multiplication/division
entry points and prepared LN/EXP preserve the original internal digits.
For y^x, native parameters replace the stack and RAM handoff; real-mode
sign/parity/domain tests are performed on the packed input. Native
return/status behavior remains the same as the prior calculator API.
See reference/power/README.md for the reconstruction and test scope.

## v0.11 — real SIN, COS, TAN

New public calculator functions, in the same packed BCD format:
    hp_calc_sin(x, HP_ANGLE_DEG, &flags, &result);
    hp_calc_cos(x, HP_ANGLE_RAD, &flags, &result);
    hp_calc_tan(x, HP_ANGLE_GRAD, &flags, &result);

All three angle modes, real input, native C99. No binary floating point
or libm in the arithmetic core. The first native trig lift uses explicit
C control flow and shares the existing structured arithmetic kernels;
the remaining trig-specific loops are still labelled by ROM address.
See reference/trig/README.md for the original HP paper, address mapping,
reproduction steps and limitations. 999/999 captured Nonpareil results,
statuses and flag 9 agree. Regression: make test.

## v0.12 — structured trig with ROM comments

The real trig translation is now ordinary C99: small named functions,
loops, conditionals and shared BCD arithmetic routines. No generated
labels, goto statements, ROM runtime dispatch or floating point. Each
stage in math/trig.c is preceded by the original NUT assembly (address,
10-bit opcode, mnemonic and branches). The complete previous C lift and
wrapper are preserved as comment-only historical files in reference/trig.
No API or number-format changes.

Replayed 999 Nonpareil reference cases; all results, statuses and flag 9
match. A further 43,173 differential calculations against the compiled
v0.11 library matched exactly (all modes, sign, full exponent range,
random mantissas and sticky flags). These are compatibility tests, not
new independent Nonpareil runs nor exhaustive correctness proofs.
Run make test. Optional version comparison:
    python3 tests/test_trig_compat.py /path/to/v0.11/libhpcore.so

## v0.13 — ROM commentary across the entire real arithmetic core

Extends the v0.12 trig documentation convention to all existing mathematical
kernels, including their common decimal primitives. Each ROM-related stage
contains an assembly excerpt decoded directly from the user-supplied dump,
with addresses, opcode words and mnemonic. Two-word instructions are
displayed on one line. Native API adapters are explicitly identified; ISA
examples are not claimed as original callable subroutines. See
reference/rom-comments/README.md for the source map and verification.

Executable source is unchanged relative to v0.12. All nine default
regression scripts passed, replaying retained Nonpareil references and
independent numeric tests. Release builds with assertions disabled
(-DNDEBUG) are byte-identical.
