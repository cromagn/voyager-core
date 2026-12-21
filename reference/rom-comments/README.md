# ROM commentary — v0.13

This is a documentation-only release. The source of all hexadecimal
words is the HP-15C ROM dump supplied in the conversation (header:
Extracted on 2004-01-25). Mnemonics use the project's tools/nut_disasm.py.
The ROM is not required to compile or run the C library.

The excerpts are disassembly, not recovered HP source comments. Explanations
are our interpretations of the numeric flow. Addresses are ROM word
addresses; discontiguous excerpts are separated. A two-word instruction
contains the opcode and its following word on one line. C control flow
may combine the effects of several instructions, and error/UI/stack
handling is intentionally replaced by native adapters.

| Source | Coverage | ROM examples/ranges |
|---|---|---|
| math/addsub.c | ADD and SUB including alignment, sign, bias | 10BE–1106 |
| math/muldiv.c | MUL, DIV, shared rounding and normalization | 0EE1–0F15, 0F1B–0F1F, 0F5F–0F84 |
| math/sqrt.c | SQRT, exponent handling, digit loop, rounding | 0FA3–0FD4, 0F04–0F15 |
| math/range.c | saturation, underflow, flag bridge | 1159–116F |
| math/trans.c | LN, EXP, constants, LOG10, EXP10, POW | 1170–1367 (selected stages), shared entries |
| math/trig.c | SIN, COS, TAN | existing v0.12 annotated stages retained |
| math/real.c | packed real encoding/decoding | native adapter, no invented entry |
| nut/nut.c, nut/alu.c | digit fields, registers, primitive operations | ISA examples, not individual routines |

Historical references, captured Nonpareil traces and documentation
from earlier releases remain in their original reference directories.
No standalone ROM was added.

Audit: 124 added comment blocks in eight C files, 807 assembly listing
rows (including repeated excerpts for shared code), each verified against
the supplied ROM via decode(). All non-comment source text tokens in
.c, .h and .inc files are identical to v0.12. Full make test passed.
Byte comparison of GCC release shared libraries with -DNDEBUG:
identical SHA-256
5fc4674cec246b99177f3647e960ac2d465fe66486f19832b8ee436040f9c6f7.
Normal builds can differ in assertion diagnostic line numbers; no
mathematical or API changes. Regression uses the retained emulator
references, not a fresh capture on physical hardware.
