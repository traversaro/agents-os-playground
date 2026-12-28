# Testing wolaz-protobuf's own CMake build

`.github/workflows/wolaz-upstream-cmake.yml` tests the CMake build that
[wolaz-protobuf](https://github.com/woven-by-toyota/wolaz-protobuf) added in
v1.0.4, at v1.0.6:

- against the conda-forge protobuf 36.2 (`pixi.toml`), on Linux x86-64 and
  ARM64, macOS and Windows: upstream's `cmake/test/run_cmake_tests.sh`, then
  the whole test suite;
- with the system compiler, the default generator and the protobuf the build
  downloads, on Linux, macOS and Windows.

`wolaz-ctest.patch` holds three commits, for `git am`:

1. ctest runs the tests that Bazel runs, conformance included;
2. `wolaz_install_test` passes on Windows;
3. the plugin uses the MSVC runtime of the protobuf it links, so it links when
   the build downloads protobuf, whatever `protobuf_MSVC_STATIC_RUNTIME` is.

A last job builds v1.0.6 unpatched on Windows.

`ci.sh` drives the pixi jobs.
