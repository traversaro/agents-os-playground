# vcpkg's own Linux toolchain, with FTLC as the C and C++ compiler
set(CMAKE_C_COMPILER /opt/sweep/ftlc/bin/ftlc)
set(CMAKE_CXX_COMPILER /opt/sweep/ftlc/bin/ftlc)
include(/opt/sweep/vcpkg/scripts/toolchains/linux.cmake)
# FTLC ignores -fPIC with a warning, which would confuse the compiler checks of the ports
string(REPLACE "-fPIC" "" CMAKE_C_FLAGS_INIT "${CMAKE_C_FLAGS_INIT}")
string(REPLACE "-fPIC" "" CMAKE_CXX_FLAGS_INIT "${CMAKE_CXX_FLAGS_INIT}")
