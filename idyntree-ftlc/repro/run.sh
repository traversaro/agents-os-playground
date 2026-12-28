#!/bin/bash
# usage: run.sh COMPILER AR EIGEN_INCLUDE_DIR   (each line: ok, or the first error)
c=$1; ar=$2; eigen=$3; here=$(cd "$(dirname "$0")" && pwd); w=$(mktemp -d); command -v cygpath >/dev/null && w=$(cygpath -m "$w") && here=$(cygpath -m "$here")
say() { if [ "$2" = 0 ]; then echo "$1: ok"; else echo "$1: FAILS: $(grep -m1 'error' "$w/log" | cut -c1-250)"; fi; }
for f in is_base_of ctor_specialization; do "$c" "$here/$f.cpp" -o "$w/$f.exe" > "$w/log" 2>&1 && "$w/$f.exe"; say $f $?; done
for d in archive-extern-template:w archive-eigen-sparse:f; do n=${d%:*} l=${d#*:}
  ( mkdir "$w/$n" && cd "$w/$n" && "$c" -I"$eigen" -c "$here/$n/$l.cpp" -o l.o && "$c" -I"$eigen" -c "$here/$n/main.cpp" -o main.o && "$ar" qcS libl.a l.o &&
    "$c" main.o libl.a -o x.exe && ./x.exe ) > "$w/log" 2>&1; say $n $?; done
exit 0
