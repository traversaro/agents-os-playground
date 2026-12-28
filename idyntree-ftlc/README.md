# iDynTree with FTLC

Builds [iDynTree](https://github.com/gbionics/idyntree) 15.2.1 and its tests with [FTLC](https://github.com/rysana-os/ftlc)
0.5.1 on Linux (x64), macOS (arm64) and Windows (x64), against static dependencies built with FTLC by vcpkg: eigen3,
libxml2 (without iconv), zlib, nlohmann-json, osqp, qdldl, osqp-eigen. iDynTree itself is static too.
The `native` jobs do the same with GCC, Apple Clang and MSVC, as a control.

- `run.sh ftlc|native`: the whole build, to run in an empty folder. `versions.env`: the versions.
- `triplets/`: the vcpkg triplet and CMake toolchain for FTLC.
- `idyntree.patch`, `ports/eigen3`: the workarounds below. `repro/`: small reproducers, also run in CI.

## Workarounds

| Where | Why | Whose problem |
|---|---|---|
| Eigen `is_matrix_base_xpr`, `is_permutation_base_xpr` | `std::is_base_of<Base<X>, X>` instantiates `Base<X>` (`repro/is_base_of.cpp`) | FTLC |
| `SparseMatrix.cpp` | explicit specialization of a constructor template is rejected (`repro/ctor_specialization.cpp`) | FTLC |
| `TimeVaryingObject.h` | explicit instantiations inside a static library are not found (`repro/archive-extern-template`) | FTLC |
| `RK4.h` includes `Eigen/SparseCore`, not `Eigen/Sparse` | `Eigen/Sparse` in both the program and a library: "redefinition of 'Ok'" (`repro/archive-eigen-sparse`) | FTLC |
| `llvm-ar --format=gnu`, no `ranlib` on macOS | long member names of macOS's `ar` are not read (`archive-long-name` in `repro/run.sh`) | FTLC |
| `Sensors.cpp` | calls `.operator->()` on a `std::vector` iterator, which may be a plain pointer | iDynTree |
| `optimalcontrol/CMakeLists.txt` | links `osqp::osqp`, but a static OSQP only has `osqp::osqpstatic` | iDynTree |

On Windows FTLC gives programs a POSIX system without `_WIN32`, so CMake is told that the target is Linux.

Not covered: assimp (does not build with FTLC), IPOPT (so no inverse kinematics tests), Irrlicht, YARP, iCub, bindings.
