# Voyager Core — copyright and scope

Copyright (c) 2026 Carlo Romagnoli, for project material in which he holds
the relevant rights.

Voyager Core is an independent historical and technical research project
developing a portable C implementation of decimal arithmetic. It is not
an HP product and is not affiliated with, sponsored by or endorsed by HP.
Product names are used to identify the historical systems studied.

## License scope

The [MIT License](LICENSE) is granted for the project's original expression
in the following native components, subject to the exceptions below:

| Paths | Scope |
| --- | --- |
| `nut/nut.c`, `nut/alu.c`, `nut/nut.h` | Native register and ALU implementations and interfaces, excluding historical ROM excerpts and any third-party expression |
| `math/real.c`, `math/real.h` | Native packed decimal conversion and API helpers |
| `hp_core.h`, `examples/alu_demo.c`, `examples/math_demo.c` | Original public API aggregation and examples |
| `Makefile`, `.gitignore` | Original build and repository configuration |

This list does not grant rights to any underlying third-party material.
Where a file mixes original code with historical excerpts, the MIT grant
covers only the original material, not the excerpts. The list is an initial
scope, not a completed provenance or copyright-clearance audit.

## Material not covered by the MIT grant

- Original HP firmware, hexadecimal opcode words, assembly listings,
  and any protected expression derived from firmware, wherever located.
- ROM-derived numerical kernels and generated/static lifts in `math/`
  other than the native conversion helpers listed above, pending review.
- Historical reference material, emulator execution traces, validation
  data and archived lifts under `reference/`.
- Disassembly, trace-generation and lift tooling under `tools/`,
  and test code and Nonpareil integration under `tests/`, pending
  provenance and license review.
- Third-party materials anywhere in the repository; their respective
  rights and terms remain applicable.
- All other unlisted content, unless a specific license notice states
  otherwise.

This policy describes the scope of the project's own grant and does not
restrict rights already independently available from a third-party license
or under applicable law. It does not declare any HP firmware public domain
or grant a right to redistribute it. Public availability alone does not
establish such a right. See [THIRD_PARTY.md](THIRD_PARTY.md).

## Historical acknowledgments

We acknowledge the engineers and researchers whose work made the study
of historical HP calculators possible, in particular David S. Cochran
and William E. Egbert for their published calculator algorithms, and
Eric L. Smith for Nonpareil and his contributions to calculator preservation.
Acknowledgment does not imply endorsement or assignment of copyright.
