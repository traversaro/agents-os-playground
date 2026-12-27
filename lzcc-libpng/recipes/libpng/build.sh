#!/bin/bash
set -exo pipefail
cp $BUILD_PREFIX/share/libtool/build-aux/config.* .
GCC=$CC GCC_CFLAGS="$CFLAGS -I$PREFIX/include" GCC_LDFLAGS="$LDFLAGS -L$PREFIX/lib"
export LZCC_LINKER=$CC LZCC_RUNTIME_DIR=$PREFIX/lib RECIPE_DIR NM OBJCOPY
touch $PREFIX/lib/libftlc.so   # lzcc rebuilds a runtime that looks older than itself

./configure --prefix=$PREFIX --with-zlib-prefix=$PREFIX --disable-static CC=$RECIPE_DIR/lzcc-cc \
  CPPFLAGS="-I$PREFIX/include -include $RECIPE_DIR/lzcc-compat.h" LDFLAGS="$LDFLAGS -L$PREFIX/lib"
make -j$CPU_COUNT libpng16.la

# The upstream suite, with the test programs compiled by GCC: how conda-forge packages would use this library.
set +e
make -k -j$CPU_COUNT check CC="$GCC" CFLAGS="$GCC_CFLAGS" CPPFLAGS="-I$PREFIX/include" LDFLAGS="$GCC_LDFLAGS" > check.txt 2>&1
rc=$?
set -e
grep -E '^(PASS|FAIL|ERROR|# )' check.txt || tail -40 check.txt

{ set +x; } 2>/dev/null
echo "== which libpng did the tests load, and who compiled it"
LD_DEBUG=files LD_LIBRARY_PATH=$PWD/.libs .libs/pngtest 2>&1 | grep -E 'calling init:.*(libpng|libftlc|libz)' | tee loaded.txt || true   # pngtest may crash
grep -q "$PWD/.libs/libpng16.so.16" loaded.txt
readelf -d .libs/libpng16.so.16 | grep NEEDED
echo "foreign __ftlc_rt_ imports: $(nm -D .libs/libpng16.so.16 | grep -c __ftlc_rt_)"
[ $rc = 0 ] || { echo "libpng's test suite FAILED"; exit 1; }
set -x

make install CC=$RECIPE_DIR/lzcc-cc
find $PREFIX -name '*.la' -delete
