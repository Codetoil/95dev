#!/usr/bin/env bash
# Write the export list of each given DLL to <outdir>/<dll>.txt (lower-case name, one exported
# name per line), for check-p5.cmake's WIN95_EXPORTS check.
#
# Run it on the DLLs of a real Windows 95 install (e.g. copied out of the 86Box disk image's
# C:\WINDOWS\SYSTEM with mtools), not on Wine's or a later Windows's: the point is to catch
# functions that the Win95 versions do not export.
#
# usage: dump-exports.sh <outdir> <dll>...
#   e.g. dump-exports.sh toolchain/win95-exports /mnt/win95/WINDOWS/SYSTEM/{KERNEL32,USER32,GDI32,ADVAPI32,WINMM,CRTDLL}.DLL
set -euo pipefail

[ $# -ge 2 ] || { echo "usage: $(basename "$0") <outdir> <dll>..." >&2; exit 2; }
OBJDUMP=${OBJDUMP:-i686-w64-mingw32-objdump}
out=$1; shift
mkdir -p "$out"

for dll in "$@"; do
    name=$(basename "$dll" | tr '[:upper:]' '[:lower:]')
    # Export name table lines look like "\t[  12] AddAtomA" (older binutils may prefix
    # "+base[ n] hint"); the name is always the last field. Ordinal-only exports have no entry.
    "$OBJDUMP" -p "$dll" \
        | sed -n '/^\[Ordinal\/Name Pointer\] Table/,/^$/p' \
        | sed -n 's/^\t\[ *[0-9]*\].* \([^ ]*\)$/\1/p' \
        | sort -u > "$out/$name.txt"
    n=$(wc -l < "$out/$name.txt")
    [ "$n" -gt 0 ] || { echo "dump-exports: no named exports found in $dll" >&2; exit 1; }
    printf '%-14s %5d exports -> %s\n' "$name" "$n" "$out/$name.txt"
done
