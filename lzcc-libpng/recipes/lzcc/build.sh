#!/bin/bash
# GCC builds stage 0, which builds stage 1, which builds the compiler that is packaged.
set -exo pipefail
F="-std=c++23 -O3 -w"; I="-Isrc -Ibuild/gen"; mkdir -p build/gen $PREFIX/bin $PREFIX/share/lzcc
G="$CXX -std=c++23 -w -pthread"
$G -O2 src/tools/mkembed.cpp -o build/mkembed && build/mkembed src build/gen
$G -O1 $I src/tools/mkimage.cpp -o build/mkimage && build/mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp
$G -O0 -DSYS_pidfd_open=434 $I src/unity.cpp -o build/stage0   # the number is missing from old kernel headers
build/stage0 $F $I src/unity.cpp -static -o build/stage1
build/stage1 $F $I src/unity.cpp -static -o build/stage2
install -m755 build/stage2 $PREFIX/bin/lzcc
