#!/bin/bash
# usage: run.sh COMPILER AR EIGEN_INCLUDE_DIR   (each line: ok, or the first error)
c=$1; ar=$2; eigen=$3; here=$(cd "$(dirname "$0")" && pwd); w=$(mktemp -d); command -v cygpath >/dev/null && w=$(cygpath -m "$w") && here=$(cygpath -m "$here")
fmt=; [ "$(uname -s)" = Darwin ] && fmt=--format=gnu  # see archive-long-name
say() { if [ "$2" = 0 ]; then echo "$1: ok"; else echo "$1: FAILS: $(grep -m1 'error' "$w/log" | cut -c1-250)"; fi; }
for f in is_base_of ctor_specialization; do "$c" "$here/$f.cpp" -o "$w/$f.exe" > "$w/log" 2>&1 && "$w/$f.exe"; say $f $?; done
for d in archive-extern-template:w archive-eigen-sparse:f; do n=${d%:*} l=${d#*:}
  ( mkdir "$w/$n" && cd "$w/$n" && "$c" -I"$eigen" -c "$here/$n/$l.cpp" -o l.o && "$c" -I"$eigen" -c "$here/$n/main.cpp" -o main.o && "$ar" $fmt qcS libl.a l.o &&
    "$c" main.o libl.a -o x.exe && ./x.exe ) > "$w/log" 2>&1; say $n $?; done
# An archive made by the system's own ar, with a member name longer than 16 characters
n=archive-long-name; ( mkdir "$w/$n" && cd "$w/$n" && echo 'int f(void) { return 0; }' > f.c && echo 'int f(void); int main(void) { return f(); }' > m.c &&
  "$c" -c f.c -o a_rather_long_member_name.o && "$c" -c m.c -o m.o && ar qcS libf.a a_rather_long_member_name.o && "$c" m.o libf.a -o x.exe && ./x.exe ) > "$w/log" 2>&1; say $n $?
exit 0
