# v0.14 — real inverse trigonometric functions

## Historical source

William E. Egbert, “Personal Calculator Algorithms III: Inverse
Trigonometric Functions,” Hewlett-Packard Journal, November 1977,
p. 22 onward: https://vtda.org/pubs/HP_Journal/HP_Journal_1977-11.pdf#page=22

The article explains the decimal vector rotation and the common arctangent
kernel. The precise reduction, digit counts, extended intermediates,
constants and conversions are reconstructed from the user-supplied HP-15C
ROM (header dated 2004-01-25), not from recovered HP C source.

| ROM addresses | Native stage |
|---|---|
| 0FDB–0FE9, 2829 | inverse dispatch and angular mode |
| 0529–055A | sign, zero, unit endpoint, domain, reciprocal |
| 059A–05B2 | asin/acos reduction using sqrt of magnitude of (1+x)*(x-1), then ratio |
| 055B–0568 | fixed-point alignment and tiny argument shortcut |
| 056A–0585 | decimal vector rotation with trial subtraction and shift/add |
| 0586–058A | residual division and pseudo-quotient |
| 058B–0599, 05B4–05B7 | accumulate angle with existing decimal arctangent constants |
| 05B8–05DE | normalization, complement, sign, DEG/RAD/GRAD conversion |
| 1159–116F | range policy shared with other kernels |

The C implementation uses the existing 56-bit packed BCD words and
NUT-style field ALU, including extended internal mantissas and shared
normalization. No libm inverse trigonometric functions, binary floating
point, ROM fetching or instruction interpreter are used. The former
calculator RAM transfers in the reduction are represented by local
scratch words. Existing add/subtract and division entry points are
factored to share their internal stages without public intermediate
rounding.

## Regression evidence

1080 actual reference executions in Nonpareil, with the original ROM
and a retained harness whose E keyboard mapping is g (0x78).
The test covers 120 input sequences per function and angle mode:
420 successful real asin/acos cases, 300 real domain errors,
360 successful atan cases, including signs, zero, endpoints, near-unit
inputs and magnitudes through 10^±99. Every status, packed result (or
unchanged output on error) and fresh flag9 matches. Sticky flag9 and
invalid API inputs are also checked separately by the native tests.

Run:
```sh
make test
python3 tests/test_inverse_trig.py
python3 tools/trace_inverse_trig.py /path/to/gshift_harness /path/to/15c.rom /path/to/ncd reference/inverse-trig/results.json
```

The ROM and reference executable are not added here. The optional generator
expects the same external harness interface as tools/trace_trig.py; see its
docstring. The test replays captured final results, not every intermediate
instruction. This is measured agreement on sampled real inputs, not an
exhaustive proof or a physical-calculator validation. Complex inverse
functions and calculator UI/RPN integration are outside this release.
License/provenance status is unchanged: see NOTICE.md and THIRD_PARTY.md.
