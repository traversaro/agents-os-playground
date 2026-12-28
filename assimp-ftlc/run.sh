#!/bin/bash
# Build assimp and its unit tests against static vcpkg dependencies, all in Release, and run the tests. Run it in an empty folder.
# usage: run.sh ftlc|native   (writes logs to ./out)
set -u; kind=$1; here=$(cd "$(dirname "$0")" && pwd); top=$PWD
case "$(uname -s)" in Linux) os=linux; f=ftlc-x64-linux; native=x64-linux-release ;; Darwin) os=macos; f=ftlc-a64-macos; native=arm64-osx-release ;;
  *) os=windows; f=ftlc-x64-windows; native=x64-windows-static-md-release; here=$(cygpath -m "$here"); top=$(cygpath -m "$top") ;; esac
. "$here/versions.env"; O=$top/out; mkdir -p "$O"; export VCPKG_DISABLE_METRICS=1
PY=python3; [ $os != windows ] || PY=python
get() { git init -q "$1" && git -C "$1" config core.autocrlf false && git -C "$1" config core.eol lf && git -C "$1" fetch -q --depth 1 "$2" "$3" && git -C "$1" checkout -q FETCH_HEAD; }
set -e
if [ "$kind" = ftlc ]; then
  mkdir -p ftlc; FTLC=$top/ftlc/ftlc; [ $os = windows ] && FTLC=$FTLC.exe; export FTLC
  curl -fsSL --retry 3 -o "$f" "https://github.com/rysana-os/ftlc/releases/download/$FTLC_VERSION/$f"
  want=$(tr -d '\r' < "$here/ftlc-checksums.txt" | awk -v f="$f" '$2==f{print $1}'); got=$( (sha256sum "$f" 2>/dev/null || shasum -a 256 "$f") | awk '{print $1}' | tr -d '\\')
  [ -n "$want" ] && [ "$want" = "$got" ] || { echo "checksum of $f does not match"; exit 1; }
  mv "$f" "$FTLC"; chmod +x "$FTLC"; "$FTLC" --version
  FTLC_AR=$(command -v ar); [ $os != macos ] || FTLC_AR=$(ls -d /opt/homebrew/opt/llvm*/bin/llvm-ar | head -1)
  [ $os != windows ] || { FTLC_AR=$(cygpath -m "$FTLC_AR"); FTLC_AR=${FTLC_AR%.exe}.exe; }; export FTLC_AR
  T=ftlc; extra=(-GNinja "-DVCPKG_CHAINLOAD_TOOLCHAIN_FILE=$here/triplets/ftlc-toolchain.cmake")
  echo "== reproducers"; bash "$here/repro/run.sh" "$FTLC" | tee "$O/repro.txt"
else
  T=$native; extra=(-DASSIMP_NATIVE=1); [ $os = windows ] || extra=(-GNinja)
fi
get vcpkg https://github.com/microsoft/vcpkg "$VCPKG_REV"
get assimp https://github.com/assimp/assimp "$ASSIMP_REV"
# The sources as the vcpkg port builds them: its patch, and without the bundled libraries
git -C assimp apply "$top/vcpkg/ports/assimp/build_fixes.patch"
for d in clipper draco gtest poly2tri pugixml rapidjson stb unzip utf8cpp zip zlib; do git -C assimp rm -rqf --ignore-unmatch contrib/$d; done
git -C assimp rm -qf --ignore-unmatch cmake-modules/FindZLIB.cmake
$PY -I "$here/drop_pragma_once.py" assimp
git -C assimp apply "$here/assimp.patch"
if [ $os = windows ]; then (cd vcpkg && cmd //c "bootstrap-vcpkg.bat -disableMetrics") > /dev/null; else vcpkg/bootstrap-vcpkg.sh -disableMetrics > /dev/null; fi
set +e
vcpkg/vcpkg install --classic --recurse --overlay-ports="$here/ports" --overlay-triplets="$here/triplets" --triplet $T --binarysource=clear --no-print-usage \
  jhasse-poly2tri kubazip minizip polyclipping pugixml rapidjson stb utfcpp zlib > "$O/vcpkg.log" 2>&1; rc=$?
grep -E '^error|FAILED|installations completed' "$O/vcpkg.log"
if [ $rc != 0 ]; then tail -40 "$O/vcpkg.log"; mkdir -p "$O/buildtrees"; for l in vcpkg/buildtrees/*/*-$T*.log; do cp "$l" "$O/buildtrees/$(basename "$(dirname "$l")")-$(basename "$l")"; done; tail -n 40 "$O"/buildtrees/*-out.log; exit 1; fi
echo "== configure"
cmake -S assimp -B build "${extra[@]}" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="$top/vcpkg/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=$T \
  -DVCPKG_OVERLAY_TRIPLETS="$here/triplets" -DVCPKG_MANIFEST_MODE=OFF -DBUILD_SHARED_LIBS=OFF -DASSIMP_BUILD_TESTS=ON -DASSIMP_BUILD_ASSIMP_TOOLS=OFF -DASSIMP_BUILD_ZLIB=OFF \
  -DASSIMP_WARNINGS_AS_ERRORS=OFF -DASSIMP_IGNORE_GIT_HASH=ON -DASSIMP_BUILD_USE_CCACHE=OFF > "$O/configure.log" 2>&1 || { tail -60 "$O/configure.log"; cp build/CMakeFiles/*.yaml "$O"; exit 1; }
grep -E 'compiler identification|Enabled (im|ex)porter' "$O/configure.log"
echo "== build"; s=$SECONDS
keep=(); if [ $os != windows ] || [ "$kind" = ftlc ]; then keep=(-- -k 0); fi
cmake --build build --config Release --parallel 4 ${keep[@]+"${keep[@]}"} > "$O/build.log" 2>&1; brc=$?
echo "build exit code $brc, $((SECONDS-s)) s, failed steps: $(grep -c '^FAILED' "$O/build.log")"
[ $brc = 0 ] || { grep -E 'error' "$O/build.log" | cut -c1-300 | sort | uniq -c | sort -rn | head -40; }
echo "== test"
U=$(find "$top/build" -type f \( -name unit -o -name unit.exe \) | head -1); [ -n "$U" ] || { echo "no test program"; exit 1; }
# One test writes to /var/tmp. FTLC programs on Windows take the POSIX branch, so make that folder on the current drive.
[ $os != windows ] || mkdir -p "${top%%:*}:/var/tmp"
( cd assimp/test && "$U" --gtest_output="xml:$O/tests.xml" > "$O/tests.log" 2>&1 ); trc=$?
echo "test program exit code $trc"; grep -aE '^\[ *(PASSED|FAILED|SKIPPED) +\]|tests ran' "$O/tests.log" | sort -u
[ $trc = 0 ] || { grep -aE -A8 'Failure$' "$O/tests.log" | head -80; tail -5 "$O/tests.log"; }
[ -z "${GITHUB_STEP_SUMMARY:-}" ] || echo "**$os $kind**: build exit $brc; tests exit $trc; $(grep -aE 'PASSED' "$O/tests.log")" >> "$GITHUB_STEP_SUMMARY"
[ $brc = 0 ] && [ $trc = 0 ]
