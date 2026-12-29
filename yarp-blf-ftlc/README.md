# YARP and bipedal-locomotion-framework with FTLC

Builds [YARP](https://github.com/robotology/yarp) 4.1.0 with ACE and
[bipedal-locomotion-framework](https://github.com/ami-iit/bipedal-locomotion-framework) (BLF) 0.31.0 with
[FTLC](https://github.com/rysana-os/ftlc) 0.5.4 on Linux, macOS and Windows, and runs their tests. All the dependencies are static
libraries that vcpkg builds with the same compiler. Everything is compiled in Release. The `native` jobs do the same with GCC, Apple Clang
and MSVC, with the same patches.

`run.sh yarp|blf ftlc|native`, in an empty folder, does everything.

- BLF 0.31.0 does not support YARP 4, so it is built with YARP 3.12.3, that is built with FTLC too.
- Without casadi and CppAD (vcpkg's needs Boost, that does not build), and without the parts of BLF that need them: the planners.
- Not built with FTLC: plugins as shared libraries (FTLC links only static programs), Python, the GUIs.
- `idl::thrift::demo::*` of YARP is not run: it configures a second project without the paths of vcpkg.
- The test `QPFixedBaseTSID` of BLF uses random robots. With GCC it fails for 11 of 60 sequences of `rand()`; with FTLC it has a fixed seed.

## Problems of FTLC

Every folder of `repro` is a program that GCC and Clang compile with `-std=c++23 -pedantic-errors`, and that must exit with 0. `repro/run.py`
compiles them all.

| Example | Problem | Found in | Issue |
| --- | --- | --- | --- |
| 01 | Wrong code: a call takes a function of a header that only another file includes | YARP | related to #90 |
| 02 | The same for function templates and operators | YARP | related to #90 |
| 03 | A namespace of another file hides a class | YARP | #706 |
| 04 | The explicit instantiations of a class template in a static library are not found | YARP, spdlog | #248 |
| 06 | A C file in the link gives multiple definitions of the functions in an unnamed namespace of a header | YARP 3 | #923 |
| 07 | Redefinition of `using Y = struct {...};` if the macros before the header are different | ACE | |
| 11 | The enumerators of `using T = enum {...};` in a class are not found | ACE | |
| 12 | `#include /**/ <termios.h>` loses the macros of the header | ACE | |
| 13 | Constructors inherited from two bases: the one with `std::initializer_list` is not found | YARP | related to #366 |
| 14 | In a parameter list, the name of the class is taken from its base class | qhull | |
| 15 | `void n::T::T::run()` is rejected | YARP | #291 |
| 16 | A nested class defined after a using directive does not see the namespaces around it | YARP, BLF | |
| 17 | `(std::is_constructible_v<int, A&&...> \|\| (... && ...))` does not parse | toml++ | |
| 18 | `std::vector::insert` of a class template named `unique_ptr` | Catch2 | |
| 19 | `f({"a", "b"})` is ambiguous between vectors of `std::string` and of a class made from it | BLF | related to #316 |
| 20 | `std::get` ignores the overloads that a program adds to `std` (the standard does not allow them) | BLF | |
| 21 | `'m' is a protected member` if a default argument is the first use of a class whose base is a typedef | BLF (Eigen) | |
| 22 | `#undef` of a constant of the library is ignored: `#ifdef EINTR` is true after `#undef EINTR` | YARP | |

On macOS, `gethostname()` cuts the name after 64 characters (`repro/hostname.c`), and data that was written with `TCP_CORK` arrives 5 seconds
after the option is removed, because FTLC maps it to `TCP_NOPUSH` (`repro/cork.c`). YARP does this for every message.

On Windows, `#include <D:/absolute/path.h>` does not work (`#include "D:/absolute/path.h"` does).

Missing in the library: `backtrace`, `pselect`, `clock_settime`, `swab`, `telldir`, `seekdir`, `gethostbyaddr`, `getprotobynumber`,
`if_nameindex`, `struct ifreq`, `NFDBITS`, `LOG_MASK`, `__sched_priority`. `-fchar8_t` and `-fstdarg-opt` are rejected.

## Problems of the projects

These are wrong with every compiler, but only FTLC, that compiles all the files together, reports them:

- YARP: `RandScalar.cpp` and `RandnScalar.cpp` define two different global inline functions `implementation(void*)`; two port monitors
  define a class `DepthImageConverter`; the shmem carrier has a namespace and an `extern "C"` function named `shmem`;
  `yarp::os::getenv` and `yarp::os::fork` are declared and never defined.
- YARP: `PortCoreInputUnit::getRoute()` copies strings while `run()` assigns them in another thread (Valgrind's drd shows it with GCC). `run::RunTest`
  ends with a double free in about 1 of 80 runs with FTLC; 160 runs with GCC pass. The CI repeats that test,
  and `VectorsCollectionTestUnitTests` of BLF, that crashed in 1 of 4 runs on Windows when a connection was closed (not investigated).
- YARP: with static libraries, about 100 of the 220 tests are skipped with every compiler, because the tests look for the `.ini` files of the plugins,
  and a static YARP has none. The patch changes `tests/harness.h` to run them.
- YARP: `IAmplifierControl.h` does not include `ReturnValue.h` (an error also with GCC, if it is included first).
- manif: `impl/eigen.h` uses `assert` without `<cassert>`.
- Eigen: on systems that it does not know, `EIGEN_ALLOCA` depends on the headers included before.
