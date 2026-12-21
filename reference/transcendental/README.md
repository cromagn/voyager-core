# HP-15C — LN and EXP (v0.8 historical reference)

## Algorithm and historical evidence
William E. Egbert, "Personal Calculator Algorithms IV: Logarithmic
Functions", HP Journal, April 1978, p.29 onward:
https://hparchive.com/Journals/HPJ-1978-04.pdf#page=29

David S. Cochran, "Algorithms and Accuracy in the HP-35", HP Journal,
June 1972:
https://www.hp.com/hpinfo/abouthp/histnfacts/museum/personalsystems/0023/other/0023hpjournal03.pdf

The HP logarithmic method reduces ln(M*10^K) to ln(M)+K*ln(10),
then obtains a sum of known logarithms by decomposing the mantissa.
For an exponential, split x into k*ln(10)+r; construct exp(r)
by subtracting known logarithmic weights and multiplying the
corresponding factors, then apply decimal scaling. Factors such as
1+10^-j can be multiplied by a decimal shift and addition.
These are mathematical explanations, not assertions that the 1978 paper
describes every register or corner case in the later 15C ROM.

The ROM confirms common weights constructed in 1228–1285 (captured at
1257 before BC EX, for EXP(2)). Digits are scaled for the current decade:

| ROM sequence | Packed BCD word before BC EX | Corresponding log |
|---|---|---|
| 1228–1236 | 02302585092994 | ln(10) |
| 124B–1256 | 06931471805600 | ln(2) |
| 1259–1265 | 09531017980433 | ln(1.1) |
| 1266–1270 | 09950330853168 | ln(1.01) |
| 1271–127A | 09995003330835 | ln(1.001) |
| 127B–1281 | 09999500033331 | ln(1.0001) |
| 1282–1285 | 09999950000333 | ln(1.00001) |
| 1247–124A | 09999995000003 | ln(1.000001) |

## Numeric addresses

| Address | Role |
|---|---|
| 1181 | Real EXP entry: C=input |
| 1193–11DB | Scaling, pseudo-division by logarithmic weights |
| 11E5–1211 | Digit-driven shift/add reconstruction |
| 11F5–120A | Final scaling, reciprocal/correction paths |
| 12BD | Real LN entry: C=input |
| 12C3–12C7 | Reject negative input and zero (Error 0) |
| 12D3–1315 | Reduction, pseudo-quotient digits using shift and subtract |
| 1316–1348 | Logarithm weights and residual accumulation, sign/scale |
| 1361–1367 | Accumulate one logarithmic weight B per pseudo-quotient digit |
| 0F43,0F70 | Shared reciprocal/division path |
| 109E | Add one path |
| 0EFF,0F19 | Common normalization/rounding |

## Implementation status
The runtime is C99 using NUT BCD ALU primitives. No libm, binary
floating-point evaluation, ROM image, instruction fetch/decode loop,
or virtual return stack. The translator emits direct C labels/branches
and native subroutine calls, using static carry analysis to remove
impossible edges. The main kernels are a native control-flow lift,
NOT yet a high-level algebraic rewrite. The accumulation loop at
1362 is manually rewritten as structured C in trans.c. This incremental
approach preserves instruction-level observability while preparing for
further refactoring. Entries outside the audited numeric ROM regions
fail with HP_MD_INVALID; a 100,000-step guard prevents hangs.

Regeneration (original ROM required, not included):
    python3 tools/lift_trans.py /path/to/15c.rom > math/trans_lift.inc

API:
    hp_calc_exp(x, &flags, &result);
    hp_calc_ln(x, &flags, &result);

Canonical packed input, same calculator-level policy as v0.7. LN domain
errors preserve output and flag. Raw entry points hp_exp_rom/hp_ln_rom
accept logical NUT state with C=input, decimal=true, P selected,
P,Q in range. Real mode, scratch flags local. Observer optional; address
identifies original instruction/cycle, not an executing NUT CPU.
Public API only needs packed input; irrelevant scratch starts at zero.

## Validation

ROM canonical text SHA256:
dea4e861ad2aaa2bba49b5ea4e313a04f4fac9a4abf2516284ecc0f6f394568a
(including the two comment lines of the supplied dump).
Nonpareil baseline commit c347bc1ab20170c253512042f7aac0d952f304ea.

Live RPN keystrokes: EXP key 0x33; LN g key 0x78 followed by 0x33.
The existing headless tracer could only accept final single key, so for
LN we patched the tracer's ENTER input-character mapping to g shift
(0x84->0x78); not the ROM, emulator core or output. The corresponding
portable source variant is tests/nonpareil/trans_trace.c, to be compiled
against the same Nonpareil sources using the previous harness method.
The empty LCD map disables rendering, not computation.

Replay fixture: independent live captures of 348 inputs for each operation.
For each, compare every original instruction/cycle snapshot of
A/B/C/M/N/P/Q, decimal, carry and PC, plus return state or domain-error
entry. The calculator result and overflow flag are separately compared
against the actual ROM caller after range processing.
- EXP: 264,163 snapshots; 248 normal, 65 overflow, 35 underflow.
- LN: 243,620 snapshots; 216 normal, 132 domain errors.
- 0 mismatches in 507,783 snapshots.

Regenerate the test fixture:
    python3 tools/trace_trans.py /path/to/trace_nut /path/to/trace_shift /path/to/15c.rom /path/to/15c.ncd reference/transcendental/traces.zip

Independent test with Python Decimal at 80 significant digits (6,843
inputs): 2,418 normal EXP, 658 overflow, 644 underflow, 3,123 LN.
Largest sampled errors (in units of the 10th significant digit, ULP
computed using exact result's exponent): 0.502678 EXP and 0.500067 LN.
Not a proof of correct rounding or global accuracy. The reference
comparison is about original firmware fidelity, not making every
result correctly rounded to the mathematical real value.
No claim of exhaustive coverage, physical-silicon validation, complex
functions, LOG, 10^x, y^x, RPN stack, keyboard or LCD behavior.
