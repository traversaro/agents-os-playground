#!/bin/bash
# usage: run.sh COMPILER...   (each line: ok, or the first error)
here=$(cd "$(dirname "$0")" && pwd); w=$(mktemp -d); if command -v cygpath > /dev/null; then w=$(cygpath -m "$w"); here=$(cygpath -m "$here"); fi
for f in "$here"/*.cpp; do n=$(basename "$f" .cpp); if "$@" "$f" -o "$w/$n.exe" > "$w/log" 2>&1 && "$w/$n.exe"; then echo "$n: ok"; else echo "$n: FAILS: $(grep -m1 -oE 'error:.*' "$w/log" | cut -c1-200)"; fi; done
exit 0
