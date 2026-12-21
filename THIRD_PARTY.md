# Third-party materials and provenance

This is an initial inventory, not a legal clearance opinion or a blanket
license. Check the original source, its applicable terms, and the exact
revision before redistributing third-party material or a combined work.

## HP Voyager firmware and historical documentation

The project studies the HP-15C numerical routines using a supplied ROM dump
identified by its header as extracted on 2004-01-25. The repository does not
include the complete standalone ROM image. However, the existing history
contains excerpts in assembly, opcode comments, ROM-derived C implementations,
generated lifts, execution traces and historical documentation.

No verified authorization to redistribute the supplied ROM, its protected
expression, or derivative works is recorded here. No such permission is
granted by Voyager Core. The files and code regions identified as pending
review in [NOTICE.md](NOTICE.md) are excluded from the project's MIT grant.
The historic snapshots are retained; this notice does not itself resolve
any rights that may be needed for their public distribution.

Primary historical references include:

- David S. Cochran, "Algorithms and Accuracy in the HP-35",
  Hewlett-Packard Journal, June 1972.
- William E. Egbert, "Personal Calculator Algorithms II: Trigonometric
  Functions", Hewlett-Packard Journal, June 1977, pp. 17–20.
- William E. Egbert, "Personal Calculator Algorithms III: Inverse Trigonometric
  Functions", Hewlett-Packard Journal, November 1977, p. 22 onward.
- William E. Egbert, "Personal Calculator Algorithms IV: Logarithmic
  Functions", Hewlett-Packard Journal, April 1978, p. 29 onward.

See the individual reference directories for detailed technical citations.

## Nonpareil

- Author: Eric L. Smith and contributors.
- Upstream: https://github.com/brouhaha/nonpareil
- Upstream licensing: https://github.com/brouhaha/nonpareil/blob/main/COPYING

Upstream identifies the simulator source as GPL version 2 (not a general
grant under later GPL versions), and identifies other components under
CC BY-SA 2.5. Its COPYING file also describes additional non-free
Voyager-related materials under CC BY-NC-SA 2.5. Exact file notices and
the revision used are authoritative for each component.

Voyager Core uses Nonpareil as an external reference implementation.
The optional integration in tests/nonpareil/run.sh requires a separate
Nonpareil checkout and compiles with upstream simulator sources. The
ordinary native library build does not compile Nonpareil. An executable
built from the optional integration must be assessed under the applicable
licenses before distribution. The MIT grant does not cover upstream
Nonpareil code, ROMs, data or captured execution traces.

## Provenance review priorities

1. Confirm the ROM dump's exact origin and applicable redistribution terms.
2. Review firmware-derived kernels, historical listings and archived lifts
   separately from newly authored native code.
3. Review the Nonpareil-derived/reference assets and any copied expression,
   including the historical revisions and per-file licenses.
4. Record clearance file by file and update the scope in NOTICE.md
   before extending the MIT grant.
