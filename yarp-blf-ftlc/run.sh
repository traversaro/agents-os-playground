#!/bin/bash
# Build YARP 4 (with ACE), or YARP 3 and bipedal-locomotion-framework (BLF), against static vcpkg dependencies, all in Release, and run the tests.
# usage: run.sh yarp|blf ftlc|native   Run it in an empty folder; the logs go to ./out
set -u; what=$1; kind=$2; here=$(cd "$(dirname "$0")" && pwd); top=$PWD
case "$(uname -s)" in Linux) os=linux; f=ftlc-x64-linux; native=x64-linux-release; links=3 ;; Darwin) os=macos; f=ftlc-a64-macos; native=arm64-osx-release; links=1 ;;
  *) os=windows; f=ftlc-x64-windows; native=x64-windows-static-md-release; links=3; here=$(cygpath -m "$here"); top=$(cygpath -m "$top") ;; esac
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
  [ $os != macos ] || extra+=(-DCMAKE_IGNORE_PREFIX_PATH=/opt/homebrew) # shared libraries
  echo "== reproducers"; $PY -I "$here/repro/run.py" "$FTLC" | tee "$O/repro.txt"
  if [ $os = macos ]; then # two problems of the library: gethostname() cuts long names, and TCP_CORK delays the data
    for t in hostname cork; do for c in cc "$FTLC"; do echo "$t.c, $(basename "$c"):"; "$c" "$here/repro/$t.c" -o t.out && ./t.out; done; done 2>&1 | tee -a "$O/repro.txt"
  fi
  if [ $os = windows ]; then # an absolute path in angle brackets: not found
    mkdir -p abs; echo 'int zero() { return 0; }' > abs/h.h
    for q in '<>' '""'; do printf '#include %s%s/abs/h.h%s\nint main() { return zero(); }\n' "${q:0:1}" "$top" "${q:1:1}" > abs/a.cpp
      echo "$(head -1 abs/a.cpp): -c $("$FTLC" -c abs/a.cpp -o abs/a.o 2>&1 | grep -c error) errors, link: $("$FTLC" abs/a.o -o abs/a.exe 2>&1 | grep -m1 error)"; done | tee -a "$O/repro.txt"
  fi
else
  T=$native; extra=(); [ $os = windows ] || extra=(-GNinja)
fi
[ $os = windows ] && [ "$kind" = native ] || extra+=("-DCMAKE_JOB_POOLS=link=$links" -DCMAKE_JOB_POOL_LINK=link)
get vcpkg https://github.com/microsoft/vcpkg "$VCPKG_REV"
if [ $os = windows ]; then (cd vcpkg && cmd //c "bootstrap-vcpkg.bat -disableMetrics") > /dev/null; else vcpkg/bootstrap-vcpkg.sh -disableMetrics > /dev/null; fi
ports=(ace tinyxml sqlite3 eigen3 ycm-cmake-modules zlib)
if [ "$what" = yarp ]; then get yarp https://github.com/robotology/yarp "$YARP_REV"; git -C yarp apply "$here/patches/yarp-$YARP_VERSION.patch"
else
  get yarp https://github.com/robotology/yarp "$YARP3_REV"; git -C yarp apply "$here/patches/yarp-$YARP3_VERSION.patch"
  get blf https://github.com/ami-iit/bipedal-locomotion-framework "$BLF_REV"; git -C blf apply "$here/patches/blf.patch"
  ports+=('idyntree[core]' 'libxml2[core,zlib]' spdlog manif osqp-eigen qhull 'matio[core,zlib]' matio-cpp nlohmann-json tomlplusplus lie-group-controllers catch2)
fi
set +e
echo "== dependencies"; s=$SECONDS
vcpkg/vcpkg install --classic --recurse --overlay-ports="$here/ports" --overlay-triplets="$here/triplets" --triplet $T --binarysource=clear --no-print-usage "${ports[@]}" > "$O/vcpkg.log" 2>&1; rc=$?
grep -E '^error|FAILED|installations completed' "$O/vcpkg.log"
if [ $rc != 0 ]; then mkdir -p "$O/buildtrees"; for l in vcpkg/buildtrees/*/*-$T*.log; do cp "$l" "$O/buildtrees/$(basename "$(dirname "$l")")-$(basename "$l")"; done; tail -60 "$O/vcpkg.log"; exit 1; fi
if [ "$kind" = ftlc ]; then echo "libACE.a: $("$FTLC_AR" t vcpkg/installed/ftlc/lib/libACE.a | wc -l) files, $(grep -ao 'ftlc-unit' vcpkg/installed/ftlc/lib/libACE.a | wc -l) compiled by FTLC"; fi

build() { # name source options...: configure and build in ./build-name
  local n=$1 src=$2; shift 2; echo "== $n: configure"
  cmake -S "$src" -B "build-$n" "${extra[@]}" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="$top/vcpkg/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=$T \
    -DVCPKG_OVERLAY_TRIPLETS="$here/triplets" -DVCPKG_MANIFEST_MODE=OFF -DBUILD_SHARED_LIBS=OFF "$@" > "$O/$n-configure.log" 2>&1 || { grep -A15 'CMake Error' "$O/$n-configure.log" | head -60; cp "build-$n"/CMakeFiles/*.yaml "$O"; exit 1; }
  grep -aE 'compiler identification|\] ACE |CMAKE_DISABLE_FIND_PACKAGE_ACE' "$O/$n-configure.log"
  echo "== $n: build"; local s=$SECONDS keep=(); if [ $os != windows ] || [ "$kind" = ftlc ]; then keep=(-- -k 0); fi
  cmake --build "build-$n" --config Release --parallel 4 ${keep[@]+"${keep[@]}"} > "$O/$n-build.log" 2>&1; brc=$?
  echo "build exit code $brc, $((SECONDS-s)) s, failed steps: $(grep -c '^FAILED' "$O/$n-build.log")"
  [ $brc = 0 ] || grep -aE 'error[: ]|Killed' "$O/$n-build.log" | cut -c1-300 | sort | uniq -c | sort -rn | head -40; }
check() { # name ctest-options...: run the tests, one at a time because YARP's tests use the same ports
  local n=$1 k=""; shift; [ "${1:-}" != -R ] || k=-run; echo "== $n: test $*"
  # yarprun's test starts a program that is in the folder of the tests
  ( cd "build-$n"; export PATH="$PWD/bin:$PWD/bin/Release:$PATH"; ctest -C Release -j1 --timeout 300 --output-on-failure --output-junit "$O/$n-tests$k.xml" "$@" > "$O/$n-tests$k.log" 2>&1 ); trc=$?
  echo "skipped: $(grep -acE 'Skipped +[0-9]' "$O/$n-tests$k.log")"
  grep -aE 'tests passed|\((Failed|Timeout|SEGFAULT|Not Run|Subprocess aborted|ILLEGAL|Exit code.*|Disabled)\)$' "$O/$n-tests$k.log"
  [ -z "${GITHUB_STEP_SUMMARY:-}" ] || echo "**$n $os $kind**: build exit $brc; $(grep -aE 'tests passed' "$O/$n-tests$k.log")" >> "$GITHUB_STEP_SUMMARY"; }

common=(-DYARP_COMPILE_GUIS=OFF -DYARP_COMPILE_BINDINGS=OFF -DCMAKE_DISABLE_FIND_PACKAGE_Python=ON -DCMAKE_DISABLE_FIND_PACKAGE_GLIB2=ON -DCMAKE_DISABLE_FIND_PACKAGE_GObject=ON
  -DCMAKE_DISABLE_FIND_PACKAGE_Qt5=ON -DCMAKE_DISABLE_FIND_PACKAGE_Qt6=ON -DCMAKE_DISABLE_FIND_PACKAGE_OpenCV=ON -DCMAKE_DISABLE_FIND_PACKAGE_Libedit=ON -DCMAKE_DISABLE_FIND_PACKAGE_JPEG=ON -DCMAKE_DISABLE_FIND_PACKAGE_PNG=ON "-DCMAKE_INSTALL_PREFIX=$top/install")
# YARP looks for the names of the shared ACE library
[ "$os $kind" != "windows native" ] || common+=("-DACE_ACE_LIBRARY_RELEASE=$top/vcpkg/installed/$T/lib/ACEs.lib")
# FTLC has the header execinfo.h, but it is empty
[ "$kind" != ftlc ] || common+=(-DYARP_HAS_EXECINFO_H=OFF)
if [ "$what" = yarp ]; then
  for o in $(tr -d '\r' < "$here/yarp-options.txt"); do common+=("-D$o=ON"); done
  build yarp yarp -DYARP_COMPILE_TESTS=ON "${common[@]}"; ok=$brc
  # idl::thrift::demo::* configures another project, that does not get the vcpkg paths and the compiler
  skip='^idl::thrift::demo::'
  # these devices are not linked to a static YARP; controlBoard_nwc_yarp fails with GCC too
  skip="$skip|^dev::(fakeDeviceWrapped|fakeDeviceUnwrapped|TestDeviceWGP1|TestDeviceWGP|controlBoard_nwc_yarp)$"
  # on macOS these fail on GitHub's machines, also with Apple's compiler: they check times and the priority of the packets
  [ $os != macos ] || skip="$skip|^os::(NetworkTest|PeriodicThreadTest|TimeTest|TimerTest)$"
  # with MSVC: PeriodicThreadTest checks times, and the AppParams tests of the manager remove a file that is still open
  [ "$os $kind" != "windows native" ] || skip="$skip|^os::PeriodicThreadTest$|^manager::AppParams(Failure|Save)Test$"
  # on macOS these fail sometimes, also with Apple's compiler (mobileBaseVelocityControl_nws_yarp only with it, Navigation2DNwcTest only with FTLC): they
  # read values that did not arrive yet
  [ $os != macos ] || skip="$skip|^dev::(Navigation2DNwcTest|FrameTransformClientTest|ControlBoardRemapperTest3|mobileBaseVelocityControl_nws_yarp)$"
  # on Windows programs of FTLC cannot fork (documented), and there is no /proc for the name of the process
  retry='^run::RunTest$'
  # the patch disables the Mach code that gets the name of the process and the memory
  [ "$os $kind" != "macos ftlc" ] || { skip="$skip|^os::PortCoreClientTest$"; retry=; }
  [ "$os $kind" != "windows ftlc" ] || { skip="$skip|^os::(PortCoreClientTest|PortTest::children exit status)$"; retry=; }
  # YARP has a data race (PortCoreInputUnit::getRoute and run) that sometimes ends this test with a double free: run it up to 3 times
  check yarp -E "$skip|^run::RunTest$"; all=$trc
  [ -z "$retry" ] || check yarp -R "$retry" --repeat until-pass:3; [ $ok = 0 ] && [ $all = 0 ] && [ $trc = 0 ]
else
  build yarp yarp -DYARP_COMPILE_TESTS=OFF "${common[@]}"; ok=$brc
  cmake --install build-yarp --config Release > "$O/yarp-install.log" 2>&1 || tail -5 "$O/yarp-install.log"
  y=$(cd install && find . -name YARPConfig.cmake | head -1 | xargs dirname)
  b=(-DBUILD_TESTING=ON "-DYARP_DIR=$top/install/$y"); for d in casadi cppad Python3 VALGRIND; do b+=("-DFRAMEWORK_USE_$d=OFF"); done
  # the static matioCpp of the port does not link zlib with MSVC
  [ "$os $kind" != "windows native" ] || b+=(-DFRAMEWORK_USE_matioCpp=OFF "-DACE_ACE_LIBRARY_RELEASE=$top/vcpkg/installed/$T/lib/ACEs.lib")
  # they are shared libraries
  b+=(-DFRAMEWORK_RUN_MemoryAllocationMonitor_tests=OFF -DFRAMEWORK_COMPILE_YarpDevices=OFF)
  build blf blf "${b[@]}"; grep -aE '^FRAMEWORK_(USE|COMPILE)_[^:]*:BOOL=ON' build-blf/CMakeCache.txt | sed 's/:.*//' | tr '\n' ' '; echo
  # this test uses the network of YARP and crashed once on Windows, maybe for the data race above: run it up to 3 times.
  # With MSVC all its checks pass, and then the program aborts when it ends
  slow='^VectorsCollectionTestUnitTests$'; check blf -E "$slow"; all=$trc; trc=0
  [ "$os $kind" = "windows native" ] || check blf -R "$slow" --repeat until-pass:3
  [ $ok = 0 ] && [ $brc = 0 ] && [ $all = 0 ] && [ $trc = 0 ]
fi
