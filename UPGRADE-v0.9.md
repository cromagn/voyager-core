# HP core v0.9 — incremental update

1. Keep a backup of your v0.8 directory.
2. Extract this archive directly into that directory, preserving relative paths and replacing the matching source files.
3. Run `make clean && make test` from the directory.

The patch contains the complete replacement sources for the modified
modules, not a binary or a textual diff. No changes to application
calls or the public header are needed. Keep the existing v0.8 test
fixtures and all other source files.

The previous generated `math/trans_lift.inc` may remain for reference,
but it is never included by the v0.9 build.

For embedded targets, continue compiling the same C translation units
as in v0.8. No additional compiler libraries are required.

The test logs document the executed Linux/C99 regressions, replay of
captured Nonpareil traces, independent decimal checks and optional
v0.8/v0.9 differential comparison.
