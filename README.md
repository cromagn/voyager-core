# HP Core 0.1 — NUT Arithmetic Core

Independent native C99 arithmetic library, based on the documented architecture
and on our prior reverse engineering of the user's HP-15C ROM dump. This is
not an instruction-fetch emulator and is not full calculator firmware.

## Design

- Five logical 56-bit registers A/B/C/M/N, packed in uint64_t.
- P/Q digit pointers with active pointer selection and modulo-14 movement.
- Eight arithmetic fields P, X, WP, W, PQ, XS, M, S. PQ extends from P to
  nibble 13 when P > Q. Nibble 0 is least-significant.
- BCD (radix 10) and hexadecimal (radix 16), field-local carry/borrow,
  field copy/exchange, shifts, comparisons, literal loading.
- Digits outside the active destination field are unchanged; carry in these
  API functions models the specified operation rather than a CPU cycle.
- Arithmetic in decimal mode currently requires valid decimal digits in
  the selected operands. Mixed/noncanonical BCD behavior is not modeled.
- The API permits any register operands; it intentionally does not enforce
  every machine-instruction operand restriction. Callers manage CPU state.

## Square root

math/sqrt.c ports the digit loop from 0FCB–0FD4 (initial entry at 0FD3 and
exit at 0FAF) as ordinary structured C with packed BCD primitives. Optional
observer exposes states at corresponding ROM addresses only for validation.
No instruction dispatch or program counter is necessary for calculation.

hp_sqrt_normalized accepts a packed ten-digit mantissa m and exponent parity
e in {0,1}; x = m * 10^(e-9), x in [1,100).
Raw output is a packed 13-digit integer scaled by 10^12, rounded output
is a packed ten-digit integer scaled by 10^9. The initial scaling by 5,
shifts, digit extraction and rounding are performed in BCD.
The wrapper replicates the normalized calculation, not yet the full ROM
entry and finalizer, sign handling, exponent processing, or error behavior.
Stack X/Y/Z/T and LAST X will be part of the future RPN engine, not included
in this release. No claim is made of exhaustive ROM equivalence.

## Build and test

On Linux with a C99 compiler, make, Python 3 (standard library only):

    make test

For the embedded project, compile nut/nut.c and math/sqrt.c with the target
compiler. They require no libm or dynamic allocation. The validation harness
currently uses a Linux shared library and Python ctypes.

Validation:
1. Exhaustive pointer combinations for all eight field selections.
2. Independent integer arithmetic oracle (radix 10/16) for randomized
   field operations, including preservation, shifts and flags.
3. Independent exact integer sqrt / midpoint oracle for normalized input.
4. Captured original firmware traces from the previous HP-15C analysis
   (Nonpareil headless emulator, user's ROM). Compare EVERY observed state
   of A/B/C/M/N/P/Q, decimal flag and carry and corresponding source address
   throughout the digit loop, including branch states. No active pointer
   selector was recorded in the older traces; P selection is assumed for
   this routine, consistent with the observed pointer changes.
   These are emulator observations, not measurements on original hardware.
   Negative and zero cases do not enter the loop and are not compared.

reference/sqrt_traces.zip contains the captured CSV files, not a full ROM.
reference/hp15c_sqrt.asm contains our previous annotated routine.
tests/results.txt records the run. Sources and trace data are from this
project, no external emulator source is bundled.

## Architecture references

- Advanced Software Development Tools Programming Manual, TEF instructions
  (p. 44 printed), field definition, PQ behavior, arithmetic status:
  https://literature.hpcalc.org/community/hp41-adv-software-dev.pdf#page=50
- ProtoSYSTEM Owner's Manual, class 2 fields:
  https://literature.hpcalc.org/community/hp41-protosystem.pdf#page=15

The mathematical core is currently based on the disassembly and dynamic
traces, not yet independently matched to a historical algorithm paper.
Future work: verify full SQRT entry/finalization and then reconstruct
multiply/divide and transcendental routines from documentation and ROM.
