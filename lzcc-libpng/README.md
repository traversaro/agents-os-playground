# conda-forge's libpng, built by lzcc with rattler-build

[lzcc](https://github.com/KaruroChori/lzcc) (`cda3f9b`) is a fork of [FTLC](https://github.com/rysana-os/ftlc) that
can emit native objects and shared libraries. Here it builds libpng 1.6.59, unpatched, against conda-forge's prebuilt zlib.
x86-64 Linux only. This is an experiment: do not use the packages.

    pixi run build yes   # lzcc with recipes/lzcc/fix-callbacks-and-pic-switch.patch
    pixi run build no    # lzcc as published: it builds libpng, but the library does not work

- `recipes/lzcc`: the compiler, bootstrapped with GCC, and its runtime `libftlc`
- `recipes/libpng`: the library is compiled by lzcc; its 36 upstream tests are compiled by GCC and must load it.
  A second test runs conda-forge's prebuilt cairo on the package.

## Compiler bugs fixed by the patch

1. A pointer to a struct that holds function pointers was passed to other object files and libraries as a pointer to a
   temporary copy. zlib rejects such a stream, and libpng ended up calling `free()` on a stack address.
2. In C, the address of a function was an id private to its object file. Stored in memory, it reached other code as is.
3. With `-fPIC`, a `switch` jump table overwrote `r10` without telling the register allocator.

The patch was written by an AI agent (Claude) and has had no expert review. Known gap: static initializers still hold ids.

## Worked around in `recipes/libpng`

- `-pipe` and `-fno-merge-constants` are rejected
- every object defines a global `__ftl_tls.N`, so objects can collide when linked
- the address of `longjmp` cannot be taken
- stdio and malloc are forwarded to glibc, as callers pass their own `FILE*`
