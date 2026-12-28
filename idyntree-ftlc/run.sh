#!/bin/bash
# Build iDynTree and its tests against static vcpkg dependencies, and run the tests. Run it in an empty folder.
# usage: run.sh ftlc|native   (writes logs to ./out)
set -u; kind=$1; here=$(cd "$(dirname "$0")" && pwd); top=$PWD
case "$(uname -s)" in Linux) os=linux; f=ftlc-x64-linux; native=x64-linux-release ;; Darwin) os=macos; f=ftlc-a64-macos; native=arm64-osx-release ;;
  *) os=windows; f=ftlc-x64-windows; native=x64-windows-static-md-release; here=$(cygpath -m "$here"); top=$(cygpath -m "$top") ;; esac
. "$here/versions.env"; O=$top/out; mkdir -p "$O"; export VCPKG_DISABLE_METRICS=1
get() { git init -q "$1" && git -C "$1" fetch -q --depth 1 "$2" "$3" && git -C "$1" checkout -q FETCH_HEAD; }
set -e
if [ "$kind" = ftlc ]; then
  mkdir -p ftlc; FTLC=$top/ftlc/ftlc; [ $os = windows ] && FTLC=$FTLC.exe; export FTLC
  curl -fsSL --retry 3 -o "$f" "https://github.com/rysana-os/ftlc/releases/download/$FTLC_VERSION/$f"
  want=$(tr -d '\r' < "$here/ftlc-checksums.txt" | awk -v f="$f" '$2==f{print $1}'); got=$( (sha256sum "$f" 2>/dev/null || shasum -a 256 "$f") | awk '{print $1}' | tr -d '\\')
  [ -n "$want" ] && [ "$want" = "$got" ] || { echo "checksum of $f does not match"; exit 1; }
  mv "$f" "$FTLC"; chmod +x "$FTLC"; "$FTLC" --version
  # FTLC cannot read the long member names of macOS's own ar, so use llvm-ar there
  FTLC_AR=$(command -v ar); [ $os != macos ] || FTLC_AR=$(ls -d /opt/homebrew/opt/llvm*/bin/llvm-ar | head -1)
  [ $os != windows ] || { FTLC_AR=$(cygpath -m "$FTLC_AR"); FTLC_AR=${FTLC_AR%.exe}.exe; }; export FTLC_AR; echo "ar: $FTLC_AR"
  T=ftlc; extra=(-GNinja "-DVCPKG_CHAINLOAD_TOOLCHAIN_FILE=$here/triplets/ftlc-toolchain.cmake")
else
  T=$native; extra=(-DIDYNTREE_NATIVE=1); [ $os = windows ] || extra=(-GNinja)
fi
get vcpkg https://github.com/microsoft/vcpkg "$VCPKG_REV"
get idyntree "$IDYNTREE_REPO" "$IDYNTREE_REV"; git -C idyntree apply --ignore-whitespace "$here/idyntree.patch"
if [ $os = windows ]; then (cd vcpkg && cmd //c "bootstrap-vcpkg.bat -disableMetrics") > /dev/null; else vcpkg/bootstrap-vcpkg.sh -disableMetrics > /dev/null; fi
set +e
vcpkg/vcpkg install --classic --recurse --overlay-ports="$here/ports" --overlay-triplets="$here/triplets" --triplet $T --binarysource=clear --no-print-usage \
  eigen3 nlohmann-json osqp-eigen 'libxml2[core,zlib]' > "$O/vcpkg.log" 2>&1; rc=$?
grep -E '^error|FAILED|installations completed' "$O/vcpkg.log"
if [ $rc != 0 ]; then tail -40 "$O/vcpkg.log"; mkdir -p "$O/buildtrees"; for l in vcpkg/buildtrees/*/*-$T*.log vcpkg/buildtrees/detect_compiler/*.log; do cp "$l" "$O/buildtrees/$(basename "$(dirname "$l")")-$(basename "$l")"; done; tail -n 60 "$O"/buildtrees/*-out.log; exit 1; fi
I=$top/vcpkg/installed/$T
if [ "$kind" = ftlc ]; then echo "== reproducers"; bash "$here/repro/run.sh" "$FTLC" "$FTLC_AR" "$I/include/eigen3" | tee "$O/repro.txt"; fi
echo "== configure"
cmake -S idyntree -B build "${extra[@]}" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="$top/vcpkg/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=$T \
  -DVCPKG_OVERLAY_TRIPLETS="$here/triplets" -DVCPKG_MANIFEST_MODE=OFF -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=ON > "$O/configure.log" 2>&1 || { tail -60 "$O/configure.log"; cp build/CMakeFiles/*.yaml "$O"; exit 1; }
grep -E 'compiler identification|found version' "$O/configure.log"; grep -E '^IDYNTREE_(USES|COMPILES)' build/CMakeCache.txt | grep -E '=(ON|TRUE|1)$'
echo "== build"; s=$SECONDS
keep=(); if [ $os != windows ] || [ "$kind" = ftlc ]; then keep=(-- -k 0); fi
cmake --build build --config Release --parallel 4 ${keep[@]+"${keep[@]}"} > "$O/build.log" 2>&1; brc=$?
echo "build exit code $brc, $((SECONDS-s)) s, failed steps: $(grep -c '^FAILED' "$O/build.log")"
[ $brc = 0 ] || { grep -E 'error' "$O/build.log" | cut -c1-300 | sort | uniq -c | sort -rn | head -40; }
echo "== test"
ctest --test-dir build -C Release -j2 --timeout 300 --output-on-failure --output-junit "$O/junit.xml" > "$O/ctest.log" 2>&1; trc=$?
grep -E 'tests passed|\(Failed\)|\(Not Run\)|Timeout|SEGFAULT|Exception' "$O/ctest.log"
[ -z "${GITHUB_STEP_SUMMARY:-}" ] || echo "**$os $kind**: build exit $brc; $(grep 'tests passed' "$O/ctest.log")" >> "$GITHUB_STEP_SUMMARY"
[ $brc = 0 ] && [ $trc = 0 ]
