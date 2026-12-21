# HP-15C real ADD/SUB
ROM image reconstructed without changes from prior linear disassembly of
the supplied ROM. SHA256 dea4e861ad2aaa2bba49b5ea4e313a04f4fac9a4abf2516284ecc0f6f394568a
matches the earlier 15C ROM byte for byte. Original ROM is not redistributed.
Reference execution: retained headless binary built in the earlier campaign
from Nonpareil commit c347bc1ab20170c253512042f7aac0d952f304ea.
Binary SHA256 recorded in this README below. No fresh upstream compilation
was performed; the binary executed the original ROM anew. An empty LCD
mapping was used because numeric register traces do not depend on rendering
the display. The source harness is tests/nonpareil/muldiv/muldiv_trace.c.

The raw subtraction entry is 10BE (C=-C-1 S changes the sign nibble
0 to 9 or 9 to 0). ADD begins at 10BF. Both reach the same numeric core.
Input A=Y, C=X. Caller/dispatcher and user-facing exception handling are
outside the port. The exponent is biased by 500 using five increments of
digit 2 in A and C; exponent comparison then becomes unsigned. The sign
and mantissa are separated. Operands are ordered by exponent and absolute
mantissa. For different signs the smaller mantissa is complemented in
base ten, with an extra decade of precision made available when exponents
differ. The smaller operand is aligned by decimal right shifts with sign
extension. 10FE performs one whole-word addition; the exponent bias is
removed, and the same normalization/finalization as MUL is reused.
The public API returns packed canonical output or explicit status on
overflow/underflow; it does not claim to emulate calculator display policy.

Live key traces: 203 operand pairs, both operations, 406 operations in
total; 34,738 ADD and 35,447 SUB instruction states, plus 406 return
states. All fields PC/A/B/C/M/N/P/Q/decimal/carry agree. The traces were
captured during the v0.6 work. The observer assumes the P selector.
The trace archive retains all captured rows. Reproduce the replay with
make test (no Nonpareil binary or ROM required). Re-capture with a
locally compiled headless executable and a lawful ROM copy:

    cc -O2 -I /path/nonpareil/src tests/nonpareil/muldiv/muldiv_trace.c \
        /path/nonpareil/src/proc_nut.c /path/nonpareil/src/digit_ops.c \
        /path/nonpareil/src/voyager_lcd.c /path/nonpareil/src/dis_nut.c -o trace_nut
    python3 tests/test_addsub.py ./trace_nut /path/15c.rom /path/15c.ncd.tmpl

Use the pinned upstream commit, and run make first to build libhpcore.so.
No external source or compiled executable is included in this package.
2c4aba69f917627cee8433043f3960845c1c7198b9df5383e51faa51b6205d2d  ../hp15c-muldiv/trace_nut

Coverage of the sampled program counter: every word address 10BE–1106
(including the second word of the long jump) was visited at least once.
The mantissa-rounding overflow path 0F0A was exercised five times.
This is address coverage, not exhaustive branch/state coverage.
