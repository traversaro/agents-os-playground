#!/bin/bash
# Builds ./lzcc from source with GCC. FIXES="1 2 3" applies patches/bug<n>.patch first.
set -e
[ -d src ] || git clone -q https://github.com/KaruroChori/lzcc src
cd src && git checkout -q -f cda3f9beff026ca68cee6f84e5557f0b4186b4de
for n in $FIXES; do git apply ../patches/bug$n.patch; done
G="g++ -std=c++23 -w -pthread"; F="-std=c++23 -O3 -w"; I="-Isrc -Ibuild/gen"; mkdir -p build/gen
$G -O2 src/tools/mkembed.cpp -o build/mkembed && build/mkembed src build/gen
$G -O1 $I src/tools/mkimage.cpp -o build/mkimage && build/mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp
$G -O0 -DSYS_pidfd_open=434 $I src/unity.cpp -o build/stage0
build/stage0 $F $I src/unity.cpp -static -o build/stage1
build/stage1 $F $I src/unity.cpp -static -o ../lzcc
