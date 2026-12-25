# Testing wolaz-protobuf's own CMake build

`.github/workflows/wolaz-upstream-cmake.yml` tests the CMake build that
[wolaz-protobuf](https://github.com/woven-by-toyota/wolaz-protobuf) added in
v1.0.4, at v1.0.5:

- against the conda-forge protobuf 36.2 (`pixi.toml`), on Linux x86-64 and
  ARM64, macOS and Windows: upstream's `cmake/test/run_cmake_tests.sh`, then
  the whole test suite;
- with the system compiler, the default generator and the protobuf the build
  downloads, on Linux, macOS and Windows.

`wolaz-ctest.patch` holds four commits, for `git am`:

1. ctest runs the tests that Bazel runs, conformance included;
2. `allocation_test` passes with optimization;
3. `wolaz_generate()` works with the Make and Visual Studio generators, and
   the install test on Windows;
4. the plugin links with MSVC when the build downloads protobuf.

`ci.sh` drives the pixi jobs.
