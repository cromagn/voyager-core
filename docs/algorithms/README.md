# Inside Voyager Core
## How the HP-15C real algorithms work, digit by digit

**Edition 0.18** · [NUT processor architecture](../nut/README.md) · [v0.17 numerical baseline](https://github.com/cromagn/voyager-core/tree/ff6efd0578319b30de5c46b943fa99bc9b580cd3) · [35 native examples](examples.md) · [Register trace](sqrt2.txt) · [Rebuild the figures](#reproduction)

How does a calculator take a square root when its arithmetic unit can only add, subtract, compare and move digits? Start with [the square-root loop](#square-root). For the precision story, compare [powers](#powers) with [hyperbolic functions](#hyperbolic-functions). For implementation work, start with [the decimal machine](#the-decimal-machine).

| Question | Chapter | Implementation |
|---|---|---|
| What does a register mean? | [Words, pointers and ALU](#the-decimal-machine) | [nut.c](../../nut/nut.c), [alu.c](../../nut/alu.c) |
| What happens to discarded digits? | [Rounding and range](#rounding-and-range) | [range.c](../../math/range.c) |
| How do signs and scales interact? | [Addition and subtraction](#addition-and-subtraction) | [addsub.c](../../math/addsub.c) |
| How much work does each digit cost? | [Multiplication and division](#multiplication-and-division) | [muldiv.c](../../math/muldiv.c) |
| How does a trial term grow? | [Square root](#square-root) | [sqrt.c](../../math/sqrt.c) |
| How can shifts implement a transcendental function? | [LN and EXP](#logarithms-and-exponentials), [LOG, 10^x and y^x](#powers) | [trans.c](../../math/trans.c) |
| How does a rotation become a number? | [SIN, COS, TAN](#circular-functions), [ASIN, ACOS, ATAN](#inverse-circular-functions) | [trig.c](../../math/trig.c) |
| Why keep the small difference from one? | [SINH, COSH, TANH and inverses](#hyperbolic-functions) | [trans.c](../../math/trans.c) |
| What exactly has been checked? | [Evidence](#validation), [running the code](#reproduction) | [tests](../../tests/) |

### Reading the C by register role

The v0.16 refactor keeps the public API and the recorded observer boundaries. Start with the numerical stages below. Follow the individual field operations when investigating a carry or a specific trace row. Register roles apply **within a stage** and can change at its next handoff.

| Stage | Reads and preserves | Working registers and result |
|---|---|---|
| `hp_rom_add_from_10c3` | Input metadata A/M and magnitudes B/C | Order pairs, complement C if needed and align it using P. A receives the sum, C its metadata, then normalization returns the number in C. |
| `accumulate_product_digit` | B multiplicand, M sign and scale | Shift A right and add B once per unit consumed from C[P]. The final decrement borrows. |
| `extract_quotient_digit` | B divisor, M metadata, P position | Repeatedly reduce A, accumulating successful trials in C[P]. Restore the overshoot, then multiply the remainder by ten. |
| `extract_root_digit` | P position, B/M/N unchanged | A is the scaled remainder. C combines the prefix and trial. Advance the trial only after a successful subtraction. |
| `count_log_factors` | B logarithmic weight, P position | Reduce A and count in C[P]. Restore the rejected subtraction before the next weight. |
| `reduce_log_decade` | P position | B backs up A. M backs up C during trial scaling. The caller restores A from B on rejection. |
| `decompose_angle` and `reconstruct_vector` | Angle mode and quadrant flags | A is the angular residual, B the current weight, C the counts. Reconstruction reuses B as a snapshot and M as a vector component. |
| `reduce_inverse_vector` and `accumulate_inverse_angle` | Saved sign and complement flags | A/C hold the components, B retains the pre-trial value, M keeps counts. Convert counts and a residual into angle weights. |
| `hyper_direct` | Original input in N | Use extended scratch operands for the exponential, residual and difference. The calculator adapter restores odd-function signs and applies range to C. |

Carry is transient. A failed trial modifies the working register before the corrective addition or restore. Replacing the trial with an early comparison can change the observed states even if the final digits match.

### Counting terms in decimal

In [decimal_digits.h](../../math/decimal_digits.h), `count_fitting_terms` answers one question. How many times can we subtract the current term before the residual goes negative? For example, with 23 and a fixed divisor of 7, the residual visits 16, 9 and 2. A fourth trial borrows. Adding 7 back recovers 2, and the next division step starts with 20. The digit is 3.

The square root uses the same loop with a growing term. Each success updates C, so the next subtraction must read the new value. Freezing the initial term would turn this into ordinary division. EXP and circular functions keep their weight fixed for one count and let the caller change scale. Multiplication runs a separate addition loop, consuming units of a multiplier digit.

[decimal_backend.h](../../math/decimal_backend.h) binds these actions to packed BCD fields, carry handling, step budgets and trace addresses. The ROM listings remain beside the C stages. The public interfaces are unchanged.

### Signed sums and rounding

Follow [addsub.c](../../math/addsub.c) from `hp_rom_add_from_10c3`. Both operations use the same sum after subtraction reverses the sign of X. A bias of 500 makes signed decimal exponents sortable. Compare mantissas only when exponents tie. If either operand is zero, skip alignment and still remove the bias.

For unlike signs, complement the smaller magnitude. If the exponents differ, reserve an extra decimal place before shifting. This matters for cancellation such as 1 − 0.9999999999, where the answer is 0.0000000001. [addsub_backend.h](../../math/addsub_backend.h) tracks the sign extension and the point where no working digits remain.

In [muldiv.c](../../math/muldiv.c), normalization moves the first significant digit into place and adjusts the exponent. Zero bypasses the shift loop. Rounding doubles the three guard digits. A carry means the discarded part is at least half a unit in the last place. Increment the magnitude once. If all ten digits roll over, restore a leading one and increase the exponent. For example, 9.999999999 + 0.0000000005 rounds to 10. The register transitions are in [rounding_backend.h](../../math/rounding_backend.h).

To compare a build with v0.17, compile that revision in a separate directory and run `python3 tests/compare_numeric.py /path/to/old/libhpcore.so` from the current build. The deterministic sample checks the output word, status and flag 9 across all 22 calculator functions. Run `python3 tests/compare_digit_traces.py /path/to/old/libhpcore.so` for pre-step register snapshots and exit states of ADD, SUB, MUL, DIV, SQRT and EXP. Trig has no such observer. Use `make test` separately for the historical traces and independent oracles.

### Reading the evidence

Three layers appear throughout this guide. **Identities** explain the mathematics in exact arithmetic. **ROM addresses** identify the instructions behind the reconstruction. **Measurements** come from the C implementation or the recorded Nonpareil campaigns, as indicated. Diagrams simplify control flow. They omit many exchanges, pointer operations and shortcuts. The four plots are computed from native calls or observer events by [figures.py](figures.py).

The project preserves numeric behavior in portable C99. The caller supplies arguments, angular mode and persistent flags. Local scratch words replace selected calculator memory transfers. The native library needs no instruction fetch loop, ROM image or host math library. The physical keyboard, display, user RPN stack, complex mode, matrices and program execution remain outside this edition.

## The decimal machine

A host `uint64_t` holds a 56-bit word. Read the hexadecimal printout as fourteen four-bit cells. Digit 0 is on the right. A canonical public real has this layout.

```text
index       13    12 11 10  9  8  7  6  5  4  3     2  1  0
field        S    └──────────── M ─────────────┘    └── X ─┘
−0.0125      9     1  2  5  0  0  0  0  0  0  0     9  9  8
             │     └─────── 1.250000000 ───────┘       −2
          negative
```

For mantissa integer m and exponent e the magnitude is **m × 10^(e−9)**. Sign 9 negates it. Negative exponents use ten's complement modulo 1000, so 998 means −2. The public exponent codes are 000–099 and 901–999. A nonzero mantissa starts with 1–9. Zero is the all-zero word. [real.c](../../math/real.c) rejects malformed words, including signed zero, nondecimal digits and unnormalized nonzero inputs. Internal registers can temporarily give those same positions quite different meanings.

| Resource | Role in the numerical kernels |
|---|---|
| A, B, C | Working words. At common binary entries A holds Y and C holds X. During division A becomes the remainder, B the divisor and C the quotient. |
| M, N registers | Saved metadata, operands or intermediates. N often preserves the original argument. Register M and field M are distinct. |
| P, Q, PT | Two digit indices and the selected index. Increment and decrement wrap modulo 14. |
| Carry | Addition carry, subtraction borrow or comparison result. Read the branch immediately following the operation. |
| Decimal mode | Selects digit arithmetic. Changing mode leaves stored bits intact. |
| Flag 9 | Persistent calculator overflow indicator in the caller's flags structure, independent of carry. |

### Fields and operations

| Field | Inclusive positions | Example use |
|---|---|---|
| P | PT only | Increment one quotient digit |
| X | 0–2 | Exponent or three guard digits |
| WP | 0–PT | Shift the moving end of a trial term |
| W | 0–13 | Full remainder subtraction |
| PQ | P–Q if Q ≥ P, otherwise P–13 | Bounded digit slice |
| XS | 2 | Exponent hundreds digit |
| M | 3–12 | Ten-digit mantissa |
| S | 13 | Number sign |

For a class-2 word, bits 9–5 select the operation, bits 4–2 select the field and the low bits are binary 10. For example, hexadecimal 222 selects operation 17 and field 0, so `C=C+1 P` increments only the selected cell. The [operation enumeration](../../nut/nut.h) groups naturally into these families.

| Decimal selector | Action |
|---|---|
| 0–8 | Clear A/B/C, exchange AB/AC/BC, or copy A→B, B→C, C→A |
| 9–14 | Add B or C to A, increment A, subtract B or C, decrement A |
| 15–21 | Double C, add A, increment, form A−C, decrement, form −C or −C−1 |
| 22–27 | Test B, C or A for nonzero, compare A with C or B, or test A ≠ C |
| 28–31 | Shift A/B/C right or A left by one cell |

In a three-digit field, decimal 099 + 1 gives 100. Hexadecimal 099 + 1 gives 09A. Decimal 000 − 1 gives 999 and borrow. Arithmetic starts at the low end and propagates within the field. The initial increment or decrement is explicit. Fields outside the destination slice survive. The ALU also exposes logical operations, rotation and a selectable legacy logic quirk. The real API accepts only valid decimal encodings even though the low-level ALU can process other nibble patterns.

## Rounding and range

```mermaid
flowchart TD
    A[Extended magnitude] --> B[Normalize and save exponent]
    B --> C{Double the three guard digits}
    C -->|Carry| D[Increment mantissa]
    C -->|No carry| F[Restore sign and exponent]
    D --> E{Mantissa carry?}
    E -->|Yes| G[Start at 1 and increment exponent]
    E -->|No| F
    G --> F
    F --> H[Canonicalize zero]
    H --> I[Apply calculator range policy]
```

At the common finalizer around `0F04–0F15`, the low three cells temporarily contain guard digits g. Doubling g in a field of width three produces a carry exactly when g ≥ 500. Thus 499 stays down and 500 rounds the magnitude up. This is half-up on the retained digits. For negative values the sign is restored afterward. If 9.999999999 rounds up, the normalized result becomes 1.000000000 at the next exponent. The test `1 + 5e−10` returns 1.000000001. The rule cannot recover digits already lost in an earlier calculation.

The range path at `1159–116F` runs after rounding. For the [calculator API](../../math/range.h), initialize `hp_calc_flags f = {0};` once per calculator and retain it across calls.

| Status | Value written | Effect on flag 9 |
|---|---|---|
| OK (0) | Canonical result | Preserve |
| DIVZERO (1), INVALID (2), DOMAIN (5) | Leave output unchanged | Preserve |
| OVERFLOW (3) | Signed 9.999999999 × 10^99 | Set |
| UNDERFLOW (4) | Zero | Preserve |

A later successful calculation keeps a previous overflow visible until `hp_calc_clear_flag9(&f)`. Inspect the status even for zero. For example, a tiny nonzero quotient can underflow, and recorded SIN(0 DEG) also takes an underflow path. The lower-level `hp_mul_real` and `hp_div_real` leave the output unchanged on range errors. Choose the interface deliberately. [Range evidence](../../reference/range/README.md)

## Addition and subtraction

SUB enters at `10BE` and complements the single sign cell of X using −C−1. Modulo ten this maps 0 to 9 and 9 to 0. ADD starts at `10BF`. Both then use the same path.

1. Add 500 modulo 1000 to each exponent. The encodings 998 and 001 become 498 and 501, so unsigned comparison orders −2 before +1.
2. Separate signs and mantissas. Order magnitudes by exponent, then by mantissa for equal exponents. The larger magnitude determines the sign if the operands oppose one another.
3. For opposite signs, form the ten's complement of the smaller magnitude. Preserve an extra decade where the different-exponent path allows it. Right-shift the smaller operand with sign extension until the scales match.
4. Add once across the working word at `10FE`. Remove the bias, normalize the result, handle cancellation and finalize.

**Why alignment matters.** For 1 − 0.9999999999, align the operands as 1.0000000000 and 0.9999999999. The difference is 0.0000000001. Normalization moves the surviving digit ten places to the left and subtracts ten from the exponent. Rounding the smaller aligned operand to ten significant positions on the larger operand's grid would erase the answer. [ADD/SUB trace notes](../../reference/addsub/README.md)

## Multiplication and division

Both kernels separate sign and exponent before working on magnitudes. Multiply adds exponents, divide subtracts them. The normalization shift can change that provisional exponent. A negative result requires opposite operand signs, except that zero is canonical.

### Multiplication by digit counts

At `0EE1–0EEE`, the kernel prepares B as multiplicand, C as multiplier, A as accumulator and M as saved metadata. At `0EEF–0EF6` it advances P from 0 to 12, including three low zero cells. Each position shifts the accumulator right, then repeated additions of B consume the current multiplier digit. The terminating decrement borrows and leaves 9 in that cell. The original multiplier is destroyed.

For **23 × 14**, the units digit requests four additions of 23 and the tens digit requests one. The schoolbook interpretation is 92 + 230 = 322. In the actual fixed-width recurrence the accumulator shifts right between positions, giving the earlier partial product one tenth of the weight of the next. The exponent and normalization recover the decimal scale. The number of additions varies with the digit sum, so equal-width inputs can take different amounts of work.

### Restoring division

```mermaid
flowchart LR
    A[Set digit count to zero] --> B[Subtract divisor]
    B --> C{Borrow?}
    C -->|No| D[Increment digit]
    D --> B
    C -->|Yes| E[Add divisor back once]
    E --> F[Shift remainder left]
    F --> G{More positions?}
    G -->|Yes| A
    G -->|No| H[Normalize and round]
```

For positive divisor B and scaled partial dividend R, a completed digit q satisfies **R = qB + r**, with 0 ≤ r < B. The next partial dividend is 10r. The failed subtraction finds the upper bound without a separate comparison. Restoring B is essential before the shift.

| 22 / 7, ordinary decimal scale | R | Accepted subtractions | Restored r |
|---|---:|---:|---:|
| Units | 22 | 3 | 1 |
| Tenths | 10 | 1 | 3 |
| Hundredths | 30 | 4 | 2 |
| Thousandths | 20 | 2 | 6 |
| Ten-thousandths | 60 | 8 | 4 |

The loop at `0F79–0F80` walks P from 12 to 0, allowing thirteen working digits. The API returns **3.142857143**. A zero divisor is intercepted before the loop. [MUL/DIV evidence](../../reference/muldiv/README.md)

## Square root

A useful way to see the connection with division is to ask what gets subtracted. Division has a fixed divisor. Square root needs a trial term that grows as the candidate root grows.

For x = m × 10^e with 1 ≤ m < 10, write e = 2k + b with b either 0 or 1. The root is sqrt(m × 10^b) × 10^k. For e = −3, k = −2 and b = 1. This is why simply truncating a negative exponent divided by two can give the wrong scale.

Let p be the integer prefix of the root. Appending digit d increases the square from (10p)² by **20pd + d²**. The increase from d to d+1 is **20p + 2d + 1**. Successive trials differ by two. Half-scaling makes that difference one, which explains how a single selected-cell increment can update the trial. The register implementation combines this scaling with decimal position shifts and a seed of 5.

| Digit of sqrt(2) | Prefix p before digit | Available remainder after bringing down a pair | Chosen d | Cost d(20p+d) | Remainder |
|---|---:|---:|---:|---:|---:|
| Units | 0 | 2 | 1 | 1 | 1 |
| Tenths | 1 | 100 | 4 | 96 | 4 |
| Hundredths | 14 | 400 | 1 | 281 | 119 |
| Thousandths | 141 | 11900 | 4 | 11296 | 604 |

This table uses ordinary longhand scaling. The firmware maintains a moving decimal field. Its register values can be inspected separately in the [native pre-instruction trace](sqrt2.txt).

```mermaid
flowchart TD
    A[0FD3 Shift C right within WP] --> B[0FCC Subtract C from A]
    B --> C{0FCD Borrow?}
    C -->|No| D[0FCB Increment C at PT]
    D --> B
    C -->|Yes| E[0FCE Restore A]
    E --> F[0FCF Shift A left]
    F --> G{0FD0 Is PT zero?}
    G -->|No| H[0FD2 Decrement PT]
    H --> A
    G -->|Yes| I[0FAF Enter rounding]
```

At the first `0FCC` for sqrt(2), A is `01000000000000` and C is `00500000000000`. One subtraction succeeds. Incrementing at position 12 raises C to `01500000000000`. The next subtraction wraps A to `99000000000000` with borrow. Adding C back restores `00500000000000`. Only one trial succeeded, so the first digit is 1.

![Accepted and rejected square-root trials by pointer position](digits.svg)

Read the white numbers left to right. The accepted trial counts spell **1414213562373**. Each orange cap is one failed trial. The first ten digits give 1.414213562 and the remaining 373 leave it unchanged. These are counts of subtractions, not processor clock cycles. See [hp_sqrt_digits](../../math/sqrt.c) and [the disassembly](../../reference/hp15c_sqrt.asm).

## Logarithms and exponentials

The key observation is that multiplying a decimal quantity v by **1 + 10^(−j)** costs a shift and an addition. A small set of factors therefore has two useful representations. The multiplicative representation is cheap to apply to v. The additive representation is its logarithm, which can be accumulated or subtracted.

| Factor | Equivalent update | Approximate natural-log weight |
|---|---|---:|
| 10 | Shift left a decade | 2.302585092994 |
| 2 | v + v | 0.693147180560 |
| 1.1 | v + v/10 | 0.0953101798043 |
| 1.01 | v + v/100 | 0.00995033085317 |
| 1.001 | v + v/1000 | 0.000999500333084 |

These are readable approximations. The [weight table and captured words](../../reference/transcendental/README.md) show how the ROM constructs decade-scaled digits at `1228–1285`. Reading those scratch words with the public real decoder would assign the wrong scale.

```mermaid
flowchart TD
    A[LN of a positive number] --> B[Separate decimal exponent]
    B --> C[Reduce mantissa with decimal factors]
    C --> D[Accumulate corresponding log weights]
    D --> E[Combine exponent term and residual]
    F[EXP of a real number] --> G[Separate multiples of ln 10]
    G --> H[Subtract smaller log weights]
    H --> I[Rebuild product with shifts and adds]
    I --> J[Correct residual and restore scale]
    E --> K[Extended result or public rounding]
    J --> K
```

### LN from factor counts

If x = m × 10^k, then ln(x) = k ln(10) + ln(m). Suppose the reduced mantissa is expressed as a product of elementary factors with counts q and a leftover factor 1+r. Its logarithm is the sum of count times weight plus ln(1+r). If a reduction multiplies toward a target, the corresponding log contributions must be subtracted when undoing that step.

For example, **2.2 = 2 × 1.1**. Adding the first two relevant weights gives approximately 0.788457360364, which rounds to the native 0.7884573604. This factorization illustrates the identity. Actual digit decisions depend on the working scale and the direction of reduction.

At `12BD`, `ln_core` checks the real input. Zero and negatives yield DOMAIN. Follow `ln_reduce_digits` through `12D3–1315`, then `ln_weights`, `ln_exponent_weight` and `ln_finish` in the accumulation region. At `1361–1367` each count controls repeated addition of a weight. The near-one path retains the small increment. This matters because the relative error in ln(x) can grow rapidly as x approaches 1.

### EXP from the same weights

Write x = k ln(10) + r. Removing q copies of a weight w from r decreases the remaining exponent by qw. Multiplying the partial result by its factor q times compensates exactly in real arithmetic. The useful invariant is **partial product × exp(remaining exponent) × 10^k = exp(x)**. A finite remainder still needs correction after the last stored weight.

For exp(2), two copies of ln(2) leave about 0.61370564. Six copies of ln(1.1) then leave about 0.04184456. The product at this illustrative point is 4 × 1.1^6 = 7.086244. Further factors and the remaining exponential bring the native result to **7.389056099**. The C stages are `exp_prepared`, `exp_pseudodivide` at `1193–11DB` and `exp_reconstruct` around `11E5–1211`. Sign, reciprocal, extreme scale and tiny input have separate branches. A very negative exponent can return zero with UNDERFLOW, while a large positive one saturates.

## Powers

| Public operation | Mathematical reduction | Internal handoff |
|---|---|---|
| LOG, `hp_calc_log10` | ln(x) / ln(10) | `0F89–0F90` sends the extended LN mantissa to division at `0F63` |
| 10^x, `hp_calc_exp10` | exp(x ln(10)) | `0EBB–0EC3` uses saved x and the decimal constant |
| y^x, `hp_calc_pow` | exp(x ln(abs(y))) with a separate sign | `1286–12AC` checks the base, `134E–135A` recovers the product before public rounding |

Zero raised to a positive exponent gives zero. Zero raised to zero or a negative exponent gives DOMAIN. A negative base requires an integral exponent. The C adapter inspects the decimal digits for integrality and parity. With an odd exponent the result is negative. Thus (−2)^3 = −8, while (−2)^0.5 has no real result. The public argument order is base Y, exponent X.

![Errors at integer powers of two for extended and publicly rounded computations](powers.svg)

The chart uses exact integers 2^x for x = 1 through 16. Divide the signed difference by 10^(floor(log10(2^x))−9) to express it in units of the last retained place. The teal dots at zero are actual measurements. At x = 3, the public LN → MUL → EXP sequence returns 8.000000003. The extended path returns 8.000000000. At x = 16 the rounded sequence is seven last places high. This small experiment isolates the cost of exposing intermediate results. Other inputs can show different errors. [Power research notes](../../reference/power/README.md)

## Circular functions

The direct functions share a reduced angle and a ratio. The three angle modes use 360 degrees, 2π radians or 400 gradians per turn. Keep the original mode during reduction. Converting a huge degree argument to radians first would introduce π approximation error before extracting the quadrant.

![Native sine and cosine at whole degrees with alternating octants](octants.svg)

Shading alternates every 45°. For 150° the reduced angle is 30°. In the second quadrant sine is positive and cosine negative, so the two outputs are 0.5000000000 and −0.8660254038. For 60°, using the complement 30° interchanges sine and cosine. Reflections, signs and reciprocals let a small local calculation cover the full circle.

### From an angle to a ratio

1. **Reduce.** At `061F–0699`, `prepare_angle`, `choose_angle_scale`, `reduce_quadrants` and `reduce_octant_and_convert` retain the sign and complement decisions. The constant at `2818–2828` represents π/4 as 0.7853981633975. Degree and gradian reductions differ from the radian path.
2. **Count rotations.** At `069A–06B5`, subtract the current arctangent weight until a borrow, restore once, save the count and rescale. The counts form a pseudo-quotient. Each position describes a different elementary angle, so interpreting the digits as an ordinary decimal angle would be incorrect.
3. **Reconstruct.** At `06B6–06D8`, `reconstruct_vector` consumes those counts with decimal shifts and additions or subtractions. The residual participates in reconstruction.
4. **Select the output.** At `06D9–06F2` and `071B–0723`, `form_ratio` handles tangent, cotangent, tiny angles and poles. The paths around `06F3–06FE` and `21FF–2211` reuse square, add-one, root and reciprocal operations. `finish_trig` restores the selected signs and output.

For a geometric interpretation let h = 10^(−j). An elementary step sends (u,v) to (u−hv, v+hu), using both **old** coordinates. This rotates by atan(h) and scales both coordinates by sqrt(1+h²). The common scale cancels in v/u. For example, (1,0) becomes (1,0.1) and then (0.99,0.2) after two steps at h = 0.1. The ratio 0.2/0.99 is tan(2 atan(0.1)). This model explains the shift/add method. The native implementation folds scaling into register operations.

From t = tan(a), the positive local cosine is 1/sqrt(1+t²) and the local sine is t times that cosine. A cotangent representation exchanges their roles. The selected octant determines which component to return. TAN(90 DEG) saturates and raises flag 9. Large radian arguments can lose substantial phase information during finite-precision reduction. [Direct trigonometric evidence](../../reference/trig/README.md)

## Inverse circular functions

The inverse problem starts with a ratio and seeks its angle. A reverse elementary step sends (u,v) to (u+hv, v−hu). Reducing the second component toward zero records how much rotation was required. The scale of the vector again drops out. A trial that overshoots must be undone or rejected before trying a finer step.

```mermaid
flowchart TD
    A[Real argument] --> B{Function family}
    B -->|ATAN| C[Reduce magnitude above one by reciprocal]
    B -->|ASIN or ACOS| D[Check unit interval and endpoints]
    D --> E[Form square root of the factored difference]
    E --> F[Choose ratio and complement]
    C --> G[Vector reduction]
    F --> G
    G --> H[Accumulate angle weights and residual]
    H --> I[Restore quadrant and convert units]
```

- **ATAN** is odd. For a > 1, atan(a) = π/2 − atan(1/a). The reciprocal keeps the working ratio small. The unit case uses π/4. The principal output lies between −π/2 and π/2.
- **ASIN** uses a = |x| and b = sqrt((1−a)(1+a)). Its first-quadrant angle has coordinates (b,a). Restore the input sign to obtain a result in [−π/2, π/2]. Factoring keeps the small difference from one explicit near the endpoints.
- **ACOS** uses the complementary angle for nonnegative x. For negative x, use π − acos(|x|). The range is [0, π]. At x = −0.5 the answer is 120° rather than the acute 60°.

For ASIN and ACOS, |x| > 1 returns DOMAIN. Handle x = 0 and |x| = 1 before forming a potentially singular ratio. In DEG, asin(1) = 90, acos(1) = 0 and acos(−1) = 180. The same geometry gives 100, 0 and 200 in GRAD.

Follow `inverse_kernel` at `0529–055A`, `inverse_sincos_reduce` around `059A–05B2`, `inverse_vector` at `055B–058A` and `inverse_finish` around `058B–0599` and `05B4–05DE`. The tail includes a residual division before final angle reconstruction. [Inverse trigonometric evidence](../../reference/inverse-trig/README.md)

## Hyperbolic functions

These six functions use dimensionless inputs. The shared reduction at `1400–140B` recognizes zero and magnitudes below 10^−7. In that region the odd functions return x and COSH returns 1. ACOSH still takes its own path. For example, the relative correction to sinh(x) begins with x²/6, far below ten-digit precision in that interval.

### Direct functions and cancellation

Let a = |x|, E = exp(a) and u = E−1. For a small positive a, E and 1/E both round toward unity. Their difference can lose most or all of its significant digits. The identity **E−1/E = u + u/E** turns that subtraction into an addition of two small quantities. It helps only when u itself has survived the exponential computation. The S4 path in `exp_round` preserves this residual for the odd functions.

| Function | Positive magnitude path at 0CBA–0CED | Sign |
|---|---|---|
| SINH | (u + u/E) / 2 | Restore x sign |
| COSH | (E + 1/E) / 2 | Positive |
| TANH | (u + u/E) / (E + 1/E) | Restore x sign |

![Near-zero cancellation in native SINH and a formula using rounded public EXP calls](small.svg)

Each sample uses x = 10^(−k). The vertical axis divides the computed result by x, so a good small-argument result lies close to 1. The orange curve evaluates (EXP(x)−EXP(−x))/2 through separate public calls. At k = 10, the positive exponential rounds to 1 while the negative one still rounds to 0.9999999999. The ratio falls to 0.5. At k = 11 both round to 1 and the difference vanishes. The teal curve in this range also benefits from the tiny-input shortcut. The graph measures the complete native path, so it cannot isolate the residual correction alone.

### Inverse functions and the increment of a logarithm

The internal entry at `12ED` accepts an increment for ln(1+z). This lets the caller carry z separately when adding it to one would discard useful digits.

| Function | Increment z | Finish | ROM |
|---|---|---|---|
| ASINH | a + a²/(1+sqrt(1+a²)) | Restore sign after ln(1+z) | 0D1E–0D32 |
| ACOSH | (x−1) + sqrt((x−1)(x+1)) | ln(1+z) | 0CEE–0CFE |
| ATANH | 2a/(1−a) | Halve ln(1+z), restore sign | 0CFF–0D1D |

For ASINH, multiplying sqrt(1+a²)−1 by its conjugate gives a²/(sqrt(1+a²)+1). This avoids a subtraction between nearly equal values. For ACOSH, the factor x−1 carries the distance to the endpoint. For ATANH(0.5), z = 2, yielding ln(3)/2 = 0.5493061443.

**Compatibility warning.** The mathematical real domain of ACOSH is x ≥ 1. The reference returns zero with OK for −10^14 and −10^99, consistent with cancellation during reduction. Voyager preserves those observations. Applications requiring strict mathematical domains should check x before calling. ATANH(±1) saturates with the corresponding sign and flag 9. ATANH(2) returns DOMAIN. SINH(231) overflows while TANH(10^99) returns 1. [Hyperbolic evidence](../../reference/hyperbolic/README.md)

## Validation

| Evidence | What it checks | What it cannot establish |
|---|---|---|
| Integer SQRT oracle | Square inequalities around the rounded root, across all 199 public exponents | Every mantissa |
| ADD/SUB, MUL/DIV and LN/EXP trace campaigns | Selected register states and branch decisions at logical ROM addresses | Timing or the full calculator state |
| 807 power, 999 circular, 1,080 inverse circular and 1,284 hyperbolic reference cases | Recorded final values, status and flag behavior | Identical intermediate steps for every function |
| Independent Decimal tests where supplied | Numerical error against higher precision | Exact compatibility with every historical quirk |
| Four figures in this guide | Specific native examples and the SQRT observer | A new independent emulator campaign |

The [test directory](../../tests/) separates these checks. Earlier research notes describe their respective releases. Some describe generated code later replaced by structured C. Use the current C sources for the refactored control flow. A match with Nonpareil is evidence about the tested ROM behavior. These campaigns do not establish exhaustive correct rounding or physical hardware equivalence.

## Reproduction

Run from the repository root on Linux with a C99 compiler, Make and Python 3. Matplotlib is required only to regenerate illustrations. Use Python with assertions enabled.

```sh
make
make test
python3 docs/algorithms/figures.py
```

The generator imports the project's ctypes definitions, calls the built shared library and rewrites four SVGs, [the examples](examples.md) and [the trace](sqrt2.txt). Decimal inputs are packed through the C encoder. Binary plotting coordinates are formed only after numerical evaluation. Matplotlib and font versions may affect SVG layout. The trace samples four logical PCs before each instruction. Count the rows at 0FCC for each PT and subtract one for the rejected trial. The result should read 1414213562373.

### Minimal calculator call

```c
#include "hp_core.h"

int main(void) {
    hp_calc_flags flags = {0};
    nut_word x, result;
    hp_real_parts p;
    if (!hp_real_encode((hp_real_parts){2000000000ULL, 0, false}, &x))
        return 1;
    if (hp_calc_sqrt(x, &flags, &result) != HP_MD_OK)
        return 2;
    if (!hp_real_decode(result, &p))
        return 3;
    return !(p.mantissa == 1414213562ULL && p.exponent == 0 &&
             !p.negative && !flags.flag9);
}
```

Save as `example.c` at the root and run `cc -std=c99 -I. example.c math/*.c nut/*.c -o example && ./example`. A successful check exits with code zero.

### Historical reading

William E. Egbert's *Personal Calculator Algorithms* series explains the mathematical lineage. Read [I · Square Roots](https://vtda.org/pubs/HP_Journal/HP_Journal_1977-05.pdf#page=22), [II · Trigonometric Functions](https://vtda.org/pubs/HP_Journal/HP_Journal_1977-06.pdf#page=17), [III · Inverse Trigonometric Functions](https://vtda.org/pubs/HP_Journal/HP_Journal_1977-11.pdf#page=22) and [IV · Logarithmic Functions](https://vtda.org/pubs/HP_Journal/HP_Journal_1978-04.pdf#page=29). The [HP-15C Advanced Functions Handbook](https://literature.hpcalc.org/items/80) supplies calculator-specific context. These references predate or accompany the product. The address mapping comes from the supplied dump and the reconstruction work. Authorship of individual firmware routines remains unassigned.

See the [repository notice](../../NOTICE.md) and [third-party notes](../../THIRD_PARTY.md) for provenance and license scope.
