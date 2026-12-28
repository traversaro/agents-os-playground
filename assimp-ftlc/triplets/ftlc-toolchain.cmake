# FTLC as the C and C++ compiler, on Linux, macOS and Windows.
# On Windows FTLC gives programs a POSIX system (no _WIN32, no <windows.h>), so CMake is told it is Linux too.
if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
  set(CMAKE_SYSTEM_NAME Darwin)
  set(CMAKE_SYSTEM_PROCESSOR arm64)
  set(CMAKE_OSX_SYSROOT "" CACHE STRING "")
  set(CMAKE_OSX_ARCHITECTURES "" CACHE STRING "")
  set(CMAKE_OSX_DEPLOYMENT_TARGET "" CACHE STRING "")
else()
  set(CMAKE_SYSTEM_NAME Linux)
  set(CMAKE_SYSTEM_PROCESSOR x86_64)
endif()
set(CMAKE_CROSSCOMPILING OFF)
set(FTLC "$ENV{FTLC}")
set(CMAKE_C_COMPILER "${FTLC}")
set(CMAKE_CXX_COMPILER "${FTLC}")
set(CMAKE_AR "$ENV{FTLC_AR}" CACHE FILEPATH "")
# FTLC links everything statically
set(CMAKE_SKIP_RPATH ON CACHE BOOL "")
if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
  set(CMAKE_EXECUTABLE_SUFFIX_C .exe)
  set(CMAKE_EXECUTABLE_SUFFIX_CXX .exe)
endif()
# FTLC objects are not ELF, Mach-O or COFF: archive them without a symbol table
set(FTLC_AR_FORMAT "")
if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
  set(FTLC_AR_FORMAT "--format=gnu ")  # llvm-ar; FTLC cannot read the long member names of the BSD format
  set(CMAKE_RANLIB /usr/bin/true CACHE FILEPATH "")  # ranlib runs at install and would rewrite them in that format
endif()
foreach(lang C CXX)
  set(CMAKE_${lang}_ARCHIVE_CREATE "<CMAKE_AR> ${FTLC_AR_FORMAT}qcS <TARGET> <OBJECTS>")
  set(CMAKE_${lang}_ARCHIVE_APPEND "<CMAKE_AR> ${FTLC_AR_FORMAT}qS <TARGET> <OBJECTS>")
  set(CMAKE_${lang}_ARCHIVE_FINISH "")
endforeach()
