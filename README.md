# Voyager Core

### Preserving the mathematics. Reimagining the machine.

**A native C99 decimal arithmetic core inspired by the Hewlett-Packard Voyager calculators.**

*Dedicated to the engineers who made extraordinary mathematics possible on extraordinarily modest hardware.*

**[Inside the NUT processor](docs/nut/README.md)** · **[Illustrated algorithm guide](docs/algorithms/README.md)** · [35 numerical examples](docs/algorithms/examples.md) · [Square-root register trace](docs/algorithms/sqrt2.txt)

[Project philosophy](#why-voyager-core) · [Architecture](#architecture) · [Current capabilities](#current-capabilities) · [Validation](#validation) · [Getting started](#getting-started) · [Historical references](#historical-references)

> **Status:** v0.18 — experimental real-number arithmetic core, based on the HP-15C numerical routines. Not a complete calculator or a cycle-accurate emulator. Licensing is limited in scope; see [License and provenance](#license-and-provenance).

---

## Why Voyager Core

In 1981 and 1982, Hewlett-Packard introduced the Voyager family of pocket calculators. The HP-11C and HP-12C addressed scientific and financial calculation; the HP-15C extended scientific computing to complex numbers, matrices, numerical integration and equation solving; the HP-16C was designed for computer science and digital electronics. The family also included the HP-10C.

Behind their compact form lay an exceptional collaboration between mathematics, firmware and hardware engineering. Working with small memories, limited computing resources and strict power budgets, HP's engineers designed numerical methods around the capabilities of their machines rather than treating those constraints as an afterthought.

Decimal shifts, additions, trial subtractions, carefully chosen constants and extended intermediate precision made sophisticated mathematical functions practical on a digit-oriented architecture.

Decades later, we can run those calculators in an emulator. But Voyager Core asks a different question:

**What if we preserved the mathematical character of these machines without requiring the original processor to execute their firmware?**

The aim is not merely to obtain the same mathematical answers using today's standard libraries. It is to understand why the original methods worked, preserve the relevant decimal arithmetic and rounding behavior, and express those methods in readable, maintainable C for contemporary hardware.

An emulator preserves a machine as it was. Voyager Core explores how its numerical ideas can live beyond that machine. Both approaches have value.

## Engineering principles

- **Preserve decimal arithmetic.** Binary-coded decimal (BCD) remains the native numerical representation, not a display conversion applied to a binary floating-point calculation.
- **Preserve the algorithms.** Avoid replacing reconstructed routines with host `sqrt()`, `log()`, `sin()` or other libm implementations.
- **Preserve numerical details.** Intermediate digits, carries, borrows, normalization, rounding, overflow and underflow are part of the behavior being studied.
- **Make the code readable.** Use structured C functions, loops and conditionals rather than a runtime ROM interpreter.
- **Keep the historical evidence visible.** Annotated firmware addresses and decoded NUT instructions accompany the corresponding native stages. Modern explanatory comments are our interpretations, not recovered HP source comments.
- **Measure fidelity rather than assume it.** Compare against recorded executions of the original firmware in Nonpareil and, where available, independent numerical oracles.

## Architecture

```text
        Future calculator applications / embedded targets
                            |
                    Public C API (hp_core.h)
                            |
          Calculator range policy and sticky flag 9
                            |
        +------------------------------------------+
        | ADD / SUB   MUL / DIV   SQRT             |
        | LN / EXP    LOG / 10^x / y^x             |
        | SIN / COS / TAN   ASIN / ACOS / ATAN     |
        | SINH / COSH / TANH                       |
        | ASINH / ACOSH / ATANH                    |
        +------------------------------------------+
                            |
          Shared decimal normalization and rounding
                            |
           NUT-inspired digit and field arithmetic
                            |
        A / B / C / M / N   |   P / Q   |   Carry
           14 nibbles per word, decimal or hex mode
                            |
                      Portable C99
```

This is a conceptual view of the layers, not a complete NUT processor block diagram. The arithmetic core uses logical NUT register semantics while replacing instruction fetch, keyboard dispatch, and selected RAM/stack handoffs with native C control flow and arguments.

### A decimal machine at heart

A logical register holds 14 four-bit digits (56 bits), packed in a `uint64_t`. The real-number interface uses the following decimal word format:

| Sign | Normalized mantissa | Exponent |
|:---:|:---:|:---:|
| digit 13 | digits 12–3 | digits 2–0 |
| 0 or 9 | 10 decimal digits | 3 digits, ten's complement |

The canonical public exponent range is −99 to +99. Internal routines retain additional working digits where the original numerical paths require them.

The ALU models all 32 class-2 operations and the eight NUT field selections, including digit-level arithmetic in decimal and hexadecimal modes. Changing radix changes arithmetic semantics, not the existing register contents. This makes the NUT-inspired layer useful independently of the higher-level numerical functions.

See [nut/](nut/), [math/real.h](math/real.h) and the [architecture and test history](#development-history).

## The mathematics worth preserving

### Square root: extracting digits without a multiplier

William E. Egbert's 1977 article on square roots describes an elegant decimal digit-by-digit method. If an approximation is extended by a quantity d, its square increases by

```
(a + d)^2 - a^2 = 2*a*d + d^2
```

The square-root routine can exploit that relationship through trial subtraction and decimal shifts, undoing the last subtraction when it exceeds the remainder. The NUT implementation studied here uses such a loop at ROM addresses 0FCB–0FD4.

The insight is not that square root is difficult on a modern processor. It is that the original engineers turned an apparently expensive calculation into a succession of simple operations suited to the hardware.

See [math/sqrt.c](math/sqrt.c) and the square-root article in [Historical references](#historical-references).

### Logarithms and exponentials: multiplication by shifting and adding

The historical logarithmic algorithms exploit identities such as

```
ln(m * 10^k) = ln(m) + k * ln(10)
m * (1 + 10^-j) = m + m * 10^-j
```

With a small table of logarithmic weights, decimal shifts and accumulations can perform much of the work. The native implementation preserves the reconstructed constant handling, range reduction and residual correction rather than using a general-purpose host logarithm.

See [the LN/EXP reconstruction](reference/transcendental/README.md).

### Trigonometry: building a result from elementary rotations

The historical method reduces the angle, uses elementary arctangent weights and forms the corresponding tangent or cotangent through digit-driven shift/add stages. Sine and cosine reuse the shared arithmetic routines.

The current implementation supports degrees, radians and gradians for real inputs. Finite-precision angle reduction remains an important limitation, particularly for very large radian arguments.

See [the trigonometric reconstruction](reference/trig/README.md).

Inverse trigonometry uses a shared decimal vector-rotation kernel. ASIN and ACOS reuse the extended multiplication, square root and division routines; complementary angles are resolved before the final rounding. See [the inverse trigonometric reconstruction](reference/inverse-trig/README.md).

### Hyperbolic functions: preserving small residuals

SINH, COSH, TANH and their inverses reuse the existing decimal kernels. The reconstructed firmware paths retain the exponential residual and evaluate logarithms of one plus a small increment without premature rounding. Measured compatibility also includes unusual domain-boundary behavior, documented in [the hyperbolic reconstruction](reference/hyperbolic/README.md).

### The value of an extra digit

A particularly revealing regression test compares two ways of evaluating 2 raised to the third power:

| Computation | Recorded result |
|---|---:|
| Native power routine preserving extended intermediate precision | 8.000000000 |
| Separate public LN, MUL and EXP calls, rounding at each stage | 8.000000003 |

The numerical difference is small, but the engineering lesson is substantial: **the precision of an algorithm is determined by the entire calculation path, not only the precision of its final result.**

This is a concrete example from [tests/test_power.py](tests/test_power.py), not a general claim that the historical implementation is always more accurate than modern libraries.

## Current capabilities

| Component | Current scope | Technical documentation |
|---|---|---|
| NUT-inspired ALU | Packed registers, fields, decimal/hex operations | [nut/](nut/) |
| Real representation | Canonical 56-bit packed BCD | [real.h](math/real.h) |
| ADD, SUB | Real arithmetic | [Add/sub](reference/addsub/README.md) |
| MUL, DIV | Real arithmetic | [Mul/div](reference/muldiv/README.md) |
| SQRT | Real square root | [sqrt.c](math/sqrt.c) |
| Range handling | Saturation, underflow, sticky overflow flag | [Range](reference/range/README.md) |
| LN, EXP | Real natural logarithm and exponential | [Transcendental](reference/transcendental/README.md) |
| LOG, 10^x, y^x | Real common logarithm and powers | [Power](reference/power/README.md) |
| SIN, COS, TAN | Real trig; DEG/RAD/GRAD | [Trig](reference/trig/README.md) |
| ASIN, ACOS, ATAN | Real inverse trig; DEG/RAD/GRAD | [Inverse trig](reference/inverse-trig/README.md) |
| SINH, COSH, TANH, ASINH, ACOSH, ATANH | Real hyperbolic functions | [Hyperbolic](reference/hyperbolic/README.md) |
| Historical annotations | ROM-to-C stage mapping throughout existing core | [ROM commentary](reference/rom-comments/README.md) |

The HP-15C is the current numerical reference. The broader Voyager family is a long-term research direction, not a claim of existing HP-11C, HP-12C or HP-16C compatibility.

## Validation

The project uses Eric Smith's [Nonpareil](https://github.com/brouhaha/nonpareil) as an external reference, pinned for the historical campaigns to commit [c347bc1](https://github.com/brouhaha/nonpareil/commit/c347bc1ab20170c253512042f7aac0d952f304ea).

Selected recorded results from previous releases:

| Campaign | Recorded comparisons | Differences |
|---|---:|---:|
| ALU, default and optional legacy-quirk builds (v0.4) | 3,768,448 comparisons | 0 |
| ADD/SUB (v0.6) | 70,185 pre-instruction snapshots | 0 |
| LN/EXP (v0.8) | 507,783 numeric snapshots | 0 |
| LOG / 10^x / y^x (v0.10) | 807 output/status/flag comparisons | 0 |
| SIN/COS/TAN (v0.11–0.12) | 999 captured reference cases | 0 |
| ASIN/ACOS/ATAN (v0.14) | 1,080 captured reference cases (including 300 domain errors) | 0 |
| Hyperbolic functions (v0.15) | 1,284 captured reference cases (including 244 domain errors and 136 overflows) | 0 |
| Structured trig refactor versus v0.11 | 43,173 additional calculations | 0 |

These are different kinds of evidence, not additive counts of unique mathematical inputs. Some releases ran live emulator campaigns; later releases replay retained reference data or compare against earlier C versions. Independent integer and Python Decimal tests provide a separate check where implemented.

The v0.13 documentation pass was recorded as passing all nine default regression scripts, with identical release-library bytes compared with v0.12 under the recorded GCC configuration. The v0.14 native implementation also passes the previous regression suite and the new inverse-trig tests. The v0.15 native implementation passes the complete regression suite including the new hyperbolic tests. Neither these results nor the table above constitute exhaustive verification, physical-silicon validation, or a proof of correctly rounded results for every function.

Evidence and reproduction details: [tests/](tests/), [reference/](reference/), [historical release notes](#development-history).

## Getting started

On Linux, use a C99 compiler, Make and Python 3 (standard library).

```sh
git clone https://github.com/cromagn/voyager-core.git
cd voyager-core
make
make test
```

The default build creates `libhpcore.so`. The native library needs no original ROM image, emulator, binary floating-point math library or heap allocation. Optional fresh firmware-trace capture requires separately obtained reference tools and materials; consult the provenance notes before using or distributing them.

### Example: native decimal arithmetic

```c
#include "hp_core.h"

int main(void)
{
    hp_calc_flags flags = {0};
    nut_word two, three, result;
    hp_real_parts decoded;

    if (!hp_real_encode((hp_real_parts){2000000000ULL, 0, false}, &two) ||
        !hp_real_encode((hp_real_parts){3000000000ULL, 0, false}, &three))
        return 1;

    if (hp_calc_pow(two, three, &flags, &result) != HP_MD_OK)
        return 2;

    if (!hp_real_decode(result, &decoded))
        return 3;

    /* 8.000000000: mantissa 8000000000, exponent 0. */
    return decoded.mantissa == 8000000000ULL &&
           decoded.exponent == 0 && !decoded.negative ? 0 : 4;
}
```

Save as `demo.c` at the repository root and compile:

```sh
cc -std=c99 -O2 -I. demo.c nut/*.c math/*.c -o demo
./demo
```

The public real functions and calculator-level functions have different range-error policies; see [range.h](math/range.h) before integrating the library.

## Repository layout

| Path | Purpose |
|---|---|
| [hp_core.h](hp_core.h) | Public aggregate header |
| [nut/](nut/) | NUT-inspired word operations and ALU |
| [math/](math/) | Native BCD numerical kernels and interfaces |
| [reference/](reference/) | Historical analysis, address maps, traces and method documentation |
| [tests/](tests/) | Regression suites and recorded evidence |
| [tools/](tools/) | Disassembly and historical reconstruction tooling |
| [examples/](examples/) | Small C demonstrations |

## Development history

The repository retains the incremental work from the first digit primitives through real square root, ALU validation, arithmetic, range handling, transcendental functions and the final documentation pass.

- **v0.1–0.4:** digit primitives, real square root, native ALU and differential testing.
- **v0.5–0.7:** multiplication, division, addition, subtraction and calculator-level range policy.
- **v0.8–0.10:** logarithms, exponentials and powers; structured C refactoring and preservation of internal precision.
- **v0.11–0.13:** direct trigonometric functions, structured control flow and annotated historical context throughout the existing core.
- **v0.14:** real inverse trigonometric functions, shared decimal rotation core and 1,080 reference comparisons.

[Read the complete original release notes (v0.1–0.13)](https://github.com/cromagn/voyager-core/blob/573c9b8ca85df659cf777c6990150dacb2a2c8ad/README.md) · [Browse the Git history](https://github.com/cromagn/voyager-core/commits/main/)

- **v0.15:** six real hyperbolic functions, extended EXP residual and LN(1+x) paths, 1,284 reference comparisons.
- **v0.16:** [numerical stages and register roles](docs/algorithms/README.md#reading-the-c-by-register-role), with a repeatable comparison against the previous library.
- **v0.17:** [decimal digit algorithms](docs/algorithms/README.md#counting-terms-in-decimal) with shared restoring subtraction, a separate BCD backend and register trace comparison.
- **v0.18:** [signed sums and rounding](docs/algorithms/README.md#signed-sums-and-rounding) with decimal alignment, normalization and carry handling separated from register operations.

### Research directions

- Complex arithmetic, matrices, numerical integration and equation solving.
- A separate RPN stack, program execution and calculator application layer.
- Appropriate financial and integer-arithmetic layers for other Voyager-inspired applications.
- Embedded-target builds, performance profiling and comparisons with physical calculators.
- Continued provenance review before broader redistribution.

These are proposed directions, not implemented features or committed release dates.

## Historical references

The HP Journal is a remarkable record of the mathematical engineering behind pocket calculators. These publications predate the HP-15C in several cases: they explain the lineage of the methods, not necessarily every instruction in its later firmware.

| Author / publication | Article | Date |
|---|---|---|
| David S. Cochran | [Algorithms and Accuracy in the HP-35](https://shiftleft.com/mirrors/www.hpl.hp.com/hpjournal/72jun/jun72a2.htm) | June 1972, pp. 10–11 |
| William E. Egbert | [Personal Calculator Algorithms I: Square Roots](https://vtda.org/pubs/HP_Journal/HP_Journal_1977-05.pdf#page=22) | May 1977, pp. 22–24 |
| William E. Egbert | [Personal Calculator Algorithms II: Trigonometric Functions](https://vtda.org/pubs/HP_Journal/HP_Journal_1977-06.pdf#page=17) | June 1977, pp. 17–20 |
| William E. Egbert | [Personal Calculator Algorithms III: Inverse Trigonometric Functions](https://vtda.org/pubs/HP_Journal/HP_Journal_1977-11.pdf#page=22) | November 1977, pp. 22–23 |
| William E. Egbert | [Personal Calculator Algorithms IV: Logarithmic Functions](https://vtda.org/pubs/HP_Journal/HP_Journal_1978-04.pdf#page=29) | April 1978, pp. 29–32 |
| Hewlett-Packard | [HP-15C Advanced Functions Handbook](https://literature.hpcalc.org/items/80) | August 1982 |
| Hewlett-Packard | [1983 product catalog](https://hparchive.com/Catalogs/HP-Catalog-1983.pdf#page=587) | 1983 |

Further architectural references include the [HP-41 Advanced Software Development Tools Programming Manual](https://literature.hpcalc.org/community/hp41-adv-software-dev.pdf#page=50) and the [HP-41 ProtoSYSTEM Owner's Manual](https://literature.hpcalc.org/community/hp41-protosystem.pdf#page=15).

## Acknowledgments

Voyager Core is first and foremost a tribute to the Hewlett-Packard mathematicians, hardware designers, firmware engineers, documentation authors and test engineers of the 1970s and 1980s.

Special recognition goes to **David S. Cochran** and **William E. Egbert**, whose published work offers a window into the numerical ingenuity of that era. Their names are cited for their documented contributions; this project does not attempt to assign authorship of individual HP-15C ROM routines without evidence.

Thanks also to Eric L. Smith and the Nonpareil contributors, the calculator preservation community, and the archives that keep original technical literature accessible.

The best way to honor those engineers is not simply to remember their machines, but to study their decisions with care, document what we can verify, and keep their ideas understandable to the next generation.

## License and provenance

The [MIT license](LICENSE) applies only to original material explicitly covered by the scope in [NOTICE.md](NOTICE.md). It is **not** a blanket license for the repository.

HP firmware excerpts, translations of protected expression, Nonpareil-related assets and components pending provenance review are excluded from that grant. See [THIRD_PARTY.md](THIRD_PARTY.md) for additional information. Historical snapshots remain available, but their public presence does not establish permission to redistribute protected third-party works.

Voyager Core is an independent research project, not affiliated with or endorsed by Hewlett-Packard.

---

*Preserve the ideas. Understand the algorithms. Carry the engineering forward.*
