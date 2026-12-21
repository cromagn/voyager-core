# v0.15 — real hyperbolic functions

## Historical context

The HP-15C Owner's Handbook, section 2 (p. 28), documents the direct
and inverse hyperbolic keys and their independence from angular mode.
The HP-15C Advanced Functions Handbook (August 1982, accuracy appendix)
provides further context: https://literature.hpcalc.org/items/80

William E. Egbert's "Personal Calculator Algorithms IV: Logarithmic
Functions", HP Journal, April 1978, pp. 29–32, describes the historical
logarithmic and exponential methods reused by these paths:
https://vtda.org/pubs/HP_Journal/HP_Journal_1978-04.pdf#page=29

The precise hyperbolic composition and edge behavior below are our
reconstruction from the user-supplied HP-15C ROM, not a claim that
Egbert authored these specific routines or that a historical paper
describes every step.

## Reconstructed algorithms

Let a = abs(x), e = exp(a), u = e - 1. The identities describe the
intent of the extended decimal paths, not a sequence of rounded
public API calls.

| Function | Numerical identity |
|---|---|
| SINH | sign(x) * (u + u/e) / 2 |
| COSH | (e + 1/e) / 2 |
| TANH | sign(x) * (u + u/e) / (e + 1/e) |
| ASINH | sign(x) * ln(1 + a + a²/(1 + sqrt(1+a²))) |
| ACOSH | ln(1 + (x-1) + sqrt((x-1)*(x+1))) |
| ATANH | sign(x) * ln(1 + 2*a/(1-a)) / 2, for a < 1 |

The S4 EXP path retains an extended residual corresponding to exp(a)-1;
the inverse routines use a shared logarithmic entry for ln(1+y).
Avoiding premature subtraction or addition of unity matters for small
arguments. Intermediate calculations are packed decimal using the existing
NUT-style ALU, extended arithmetic, square root, EXP and LN kernels.
Calculator stack/RAM transfers become local scratch words. No host
floating point, libm, dynamic allocation or runtime ROM interpreter.

| ROM addresses | Native stage |
|---|---|
| 0CBA–0CED | Direct hyperbolic functions, sign and common ratio |
| 0CEE–0CFE | ACOSH reduction |
| 0CFF–0D1D | ATANH reduction and unit endpoint |
| 0D1E–0D32 | ASINH reduction |
| 1400–140B | Zero and tiny-argument shortcut |
| 11DF–120A, 11C4–11CA | EXP extended residual path |
| 12ED–1308 | LN(1+y) entry and small-argument path |
| 1159–116F | Shared range handling |

Original decoded instructions are retained as comments adjacent to
the C stages in math/trans.c. They are historical evidence, not
recovered HP source comments.

## Observed compatibility details

- For |x| < 1e-7, odd hyperbolic functions return x and COSH returns 1.
- ATANH(±1) saturates at ±9.999999999e99, setting sticky flag 9.
  ATANH outside the unit interval normally returns domain error.
- ACOSH(-1e14) and ACOSH(-1e99) returned zero in the reference
  executions, rather than a domain error. This behavior appears to
  result from cancellation in the finite-precision reduction.
  It is preserved deliberately, not treated as a mathematically
  valid real-valued inverse cosh.
- Hyperbolic functions are dimensionless and do not take an angular mode.

## Validation

1,284 actual Nonpareil reference executions using the HP-15C ROM
(header dated 2004-01-25; SHA-256 of the reconstructed text file:
dea4e861ad2aaa2bba49b5ea4e313a04f4fac9a4abf2516284ecc0f6f394568a).
214 cases per function (182 DEG, 16 RAD, 16 GRAD), spanning signs,
small magnitudes down to 1e-99, near-unit and overflow boundaries,
large magnitudes up to 9.999999999e99, and seeded random inputs.

Every packed final result, status and fresh flag9 matches:
904 successful cases, 136 overflows and 244 domain errors.
The native replay additionally tests invalid inputs, null arguments,
unchanged output on errors and sticky flag9. The full existing
regression suite passes.

Run:
```sh
make test
python3 tests/test_hyperbolic.py
python3 tools/trace_hyperbolic.py /path/to/harness /path/to/15c.rom /path/to/ncd reference/hyperbolic/results.json
```

The optional generator uses the headless harness interface in
tests/nonpareil/trans_trace.c (F=f, E=g, H=GTO/HYP, e=EEX).
The campaign used the existing Nonpareil reference binary with
those keyboard mappings; the ROM was unchanged. ROM and executable
are not added in this release. Results are sampled final-output
comparisons, not exhaustive proofs, per-instruction hyperbolic
state comparisons or physical-calculator validation.

Real mode only; complex functions and the calculator application
layer remain future work. License/provenance status is unchanged:
see NOTICE.md and THIRD_PARTY.md.
