# Inside the NUT processor

[Voyager Core](../../README.md) · [Numerical algorithms](../algorithms/README.md) · [Full-size CPU drawing](architecture.svg) · [Bus timing](word-time.svg)

A single subtraction in the HP-15C square-root routine connects three scales of the machine. The ROM supplies a **10-bit instruction**. The CPU subtracts two **56-bit words**. A **single bit** tells the next instruction whether the subtraction went too far. Follow the green feedback path below to see how arithmetic controls execution.

![Functional view of NUT control, serial arithmetic, registers and external memory](architecture.svg)

**Reading the drawing.** Navy groups control functions. Green shows the arithmetic path and the result of a test. Copper shows communication with companion logic. The two ISA arrows represent different uses of the same serial line. The boxes describe functions, not package boundaries or the transistor layout. Unmarked crossings have no junction. Power, keyboard and display connections are simplified.

The CPU organization follows HP's NUT-family description in the [HP-41 service manual](https://literature.hpcalc.org/community/hp41c41cv41cx-sm-en.pdf#page=12), section II, paragraphs 2-4 through 2-17. The instruction example and ROM layout below use the original HP-15C dump supplied to this project. The HP-41 board, expansion ports and clock frequency are outside the scope of this Voyager drawing.

## How the CPU reaches the next instruction

1. **Address.** The sequencer supplies a 16-bit program word address. The selected ROM responds on ISA. Only populated addresses hold firmware.
2. **Decode.** The CPU interprets the returned 10-bit word. An arithmetic instruction selects an operation and a field. Other words can direct control flow or supply a second word to an instruction.
3. **Execute.** The active field determines which digit positions may change. The serial arithmetic unit adds or subtracts in the selected radix. Carry, borrow or a comparison supplies a condition.
4. **Choose the next address.** A conditional branch can use the preceding condition. A subroutine call saves a return address. A return retrieves it. The square-root loop below uses a short branch and consumes no additional return-stack level per digit.

These are logical dependencies. They do not imply four separate clock cycles.

### The program space in this HP-15C dump

```text
Word address    0000                    17FF 1800     1FFF 2000                    37FF
                ├──── 6,144 ROM words ────┤ ├── gap ────┤ ├──── 6,144 ROM words ────┤
                            ↑
                        0FCC   A=A−C W
```

The two populated ranges contain **12,288 ten-bit words**. The gap covers 2,048 word addresses absent from this image. Concatenating the ranges without preserving their base addresses would move every target in the second range. A ROM address selects a firmware word. Data-register addresses belong to a separate space. Neither value is a byte offset into a host C array.

## Reading the serial bus

![HP-41 reference word with fourteen data digits and the normal instruction qualification interval](word-time.svg)

The figure uses the **HP-41 reference convention** from section II, paragraphs 2-4, 2-7 and 2-8 and table 2-1. It is a logical timing illustration. No oscilloscope capture or electrical characterization of a physical HP-15C was performed.

| Signal | Producer and role | How to read it |
|---|---|---|
| φ1, φ2 | CPU timing generator drives two clock phases | Successive trailing edges of φ2 delimit one bit time in the reference manual. The phases coordinate transfers. |
| SYNC | CPU timing and instruction qualification | During a normal instruction fetch, the reference pulse spans bit times 44–53 inclusive. The first pulse after power-up also synchronizes system logic. Some transfers suppress it. |
| ISA | CPU sends a program address, selected ROM returns information | This label means **instruction/address line**. In software discussions ISA can also mean instruction set architecture. A bit stream needs timing and context to distinguish the two directions. |
| DATA | CPU register C exchanges data with selected storage or peripheral logic | A full word spans 56 bit times. Grouping by four yields fourteen digit positions. A transaction can carry arbitrary bits, including nonnumeric data. |

The shaded instruction interval and the DATA lane overlap because they use separate wires. One word time is 56 bit times. For a bit clock of frequency f, the interval lasts 56/f seconds. Instruction counts, word times and C function runtimes are different measurements.

## Registers and the arithmetic path

| CPU resource | Width | What it does |
|---|---:|---|
| A, B, C | 56 bits each | Arithmetic operands, partial results and transfers. C is the gateway to DATA. |
| M, N | 56 bits each | Save temporary values while the working registers change roles. |
| G | 8 bits | Holds a small portion of C. |
| P, Q | Two digit positions, each 0–13 | A selector makes one pointer active as PT. Pointer increments wrap from 13 to 0. |
| Program counter | 16 bits | Selects a firmware word. |
| Return stack | 4 × 16 bits | Holds firmware return addresses. |
| Status | 14 bits in HP's reference description | Supplies internal control conditions. |
| Carry / test | One logical condition | Connects a calculation or test to a conditional decision. |

### Why four bits per digit matter

A word can hold one normalized calculator number. The same cells can also store a trial term, a bit mask or an extended mantissa. Here is −0.0125 as a public real.

```text
Position   13  | 12 11 10  9  8  7  6  5  4  3 |  2  1  0
Contents    9  |  1  2  5  0  0  0  0  0  0  0 |  9  9  8
Role       sign|         1.250000000            |   −2
```

The sign is 9 for negative and 0 for positive. The exponent uses decimal ten's complement, so 998 represents −2. The ALU has no reason to interpret a field as a floating-point number. Firmware supplies that convention. In decimal mode a one-cell increment of 9 gives 0 with carry. In hexadecimal mode the same increment gives A with no carry. Changing the mode preserves existing bits.

The eight field codes choose **P** (active digit), **X** (0–2), **WP** (0 through PT), **W** (all), **PQ** (P through Q, or P through 13 when Q < P), **XS** (2), **M** (3–12) and **S** (13). Register M and field M have different meanings. With PT = 12, a right shift on WP leaves digit 13 untouched. A right shift on W includes digit 13.

## A real instruction under the microscope

At [ROM 0FCC](../../reference/hp15c_sqrt.asm), word `1CE` decodes as follows.

```text
bit index      9 ... 5      4 ... 2       1 ... 0
binary          01110         011           10
meaning       operation 14   field 3      class 2
                 A=A−C          W         arithmetic
```

The [native decoder](../../nut/alu.c) uses the same bit positions. In the [square-root implementation](../../math/sqrt.c), the operation is called directly as `nut_sub(s, &s->a, s->a, s->c, NUT_W, false)`. The final argument requests no extra decrement.

| Before instruction | A | C | Carry | Next action |
|---|---|---|---:|---|
| 0FCC | `01000000000000` | `00500000000000` | 0 | Subtract trial term |
| 0FCD | `00500000000000` | `00500000000000` | 0 | Branch to 0FCB, increment the selected trial digit |
| 0FCC | `00500000000000` | `01500000000000` | 0 | Try again |
| 0FCD | `99000000000000` | `01500000000000` | 1 | Borrow prevents the branch |
| 0FCE | `99000000000000` | `01500000000000` | 0 | Add C back to restore A |

Values are sampled **before** the indicated operations in the [native trace for √2](../algorithms/sqrt2.txt). The wrapped 99… word is a temporary remainder. Applying the public real-number decoder here would be misleading. The trial succeeded once, so the first digit is 1. [Continue through all thirteen digits](../algorithms/README.md#square-root).

## Where does the RPN stack live?

The CPU must remember **where to return** after a firmware subroutine. The calculator must remember **which numbers to use** for the next operation. These two stacks have different contents, lifetimes and owners.

| Firmware return stack | Calculator RPN stack |
|---|---|
| Four CPU address registers | Four logical calculator values X, Y, Z and T in firmware-managed data storage |
| A firmware call saves a return address | ENTER and stack lift move numerical values |
| A firmware return restores control flow | A successful binary operation normally drops the stack |
| Each entry is 16 bits | Each ordinary real value occupies a 56-bit word |

For example, before division let T = 9, Z = 5, Y = 22 and X = 7. The firmware can stage Y in A and X in C. The division loop reuses A as remainder and C as quotient. After normal real stack drop, T = 9, Z = 9, Y = 5 and X = 3.142857143. LAST X retains 7 separately. The C function `hp_calc_div` computes the quotient. A calculator application must implement the stack movement. No permanent one-to-one mapping between A/B/C and X/Y/Z is implied.

## What Voyager Core preserves

```mermaid
flowchart TD
    A[Caller supplies packed operands and mode] --> B[Native C numerical routine]
    B --> C[Select register field and radix]
    C --> D[Digit operations on packed words]
    D --> E{Carry or test}
    E -->|Continue| B
    E -->|Finish| F[Round and apply range policy]
    F --> G[Return word, status and persistent flag 9]
```

| Hardware concept | Native implementation |
|---|---|
| A, B, C, M, N, P, Q, pointer selection, decimal mode, carry | [nut_state](../../nut/nut.h) stores the numerical subset. Each working word uses the low 56 bits of a 64-bit container. |
| Field selection, arithmetic, shifts, comparisons | [nut.c](../../nut/nut.c) implements digit behavior. [alu.c](../../nut/alu.c) exposes the 32 class-2 operations and selected additional instructions. |
| PC, returns, status tests, G and temporary storage | Structured C, local variables and routine-specific state replace the portions needed by the algorithms. Observer PC values identify source locations. |
| Calculator overflow | [hp_calc_flags](../../math/range.h) keeps sticky flag 9 across calls. It is independent of CPU carry. |
| Serial timing, ROM fetch, keyboard, LCD and RPN stack | Outside the numerical library. The library cannot act as an electrical bus simulator. |

### Evidence and limits

- [HP-41C/CV/CX Service Manual, section II](https://literature.hpcalc.org/community/hp41c41cv41cx-sm-en.pdf#page=12) documents the family-level CPU blocks, timing, data storage and signal names. Paragraph 2-21 describes HP-41 stack storage. Its chip-specific addresses are not imported here.
- [Voyager Core's HP-15C disassembly excerpt](../../reference/hp15c_sqrt.asm) and [register observations](../algorithms/sqrt2.txt) support the instruction walkthrough. The memory ranges above were counted from the supplied dump dated 2004-01-25.
- [ALU tests](../../tests/test_alu.py) and [core tests](../../tests/test_core.py) exercise the arithmetic model. Run `make test` at the repository root. See [the numerical guide](../algorithms/README.md#validation) for the distinction between register traces and final-result comparisons.

Both drawings are original, editable SVGs. They explain functional relationships. For electrical work, identify the actual board revision and consult its schematic before assigning package pins or voltage levels.
