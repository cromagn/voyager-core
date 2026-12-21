#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
NP=${1:?Supply checkout of Nonpareil}
NP=$(cd "$NP" && pwd)
BIN=$(mktemp)
trap 'rm -f "$BIN"' EXIT
echo "Nonpareil revision: $(git -C "$NP" rev-parse HEAD)"
EXTRA=
if [ "${2:-}" = quirks ]; then EXTRA=-DNUT_BUGS; fi
echo "Nonpareil build: ${EXTRA:-default}"
"${CC:-cc}" $EXTRA -O2 -I nut -I "$NP/src" tests/nonpareil/differential.c nut/nut.c nut/alu.c "$NP/src/proc_nut.c" "$NP/src/digit_ops.c" "$NP/src/voyager_lcd.c" "$NP/src/dis_nut.c" -o "$BIN"
"$BIN"
