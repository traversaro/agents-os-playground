# vcpkg's own Linux toolchain, with FTLC as the C and C++ compiler
set(CMAKE_C_COMPILER /opt/sweep/ftlc/bin/ftlc)
set(CMAKE_CXX_COMPILER /opt/sweep/ftlc/bin/ftlc)
include(/opt/sweep/vcpkg/scripts/toolchains/linux.cmake)
