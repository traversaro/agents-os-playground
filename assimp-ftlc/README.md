# assimp built with FTLC

Builds [assimp](https://github.com/assimp/assimp) v6.0.6 and its unit tests with [FTLC](https://github.com/rysana-os/ftlc) 0.5.3, using static vcpkg dependencies, then runs the tests on Linux, macOS and Windows. The `native` jobs do the same with GCC, Apple Clang and MSVC, from the same patched sources. Everything is built in Release.

`run.sh ftlc|native`, started in an empty folder, does the whole thing.

FTLC 0.5.3 does not build the original sources. These changes work around it. Every reproducer is accepted by GCC and Clang (`-pedantic-errors`).

| Problem in FTLC | Workaround | Reproducer | Upstream issue |
|---|---|---|---|
| Overload taking `bool&` is chosen for a temporary | FBXConverter.cpp | `deduced_nonconst_ref.cpp` | similar: #270 |
| `&&` and `\|\|` ignore the `operator bool` of a class derived from `std::vector` | BlenderLoader.cpp | `logical_operator_conversion.cpp` | none found |
| `using Base::operator=` is ignored | COBLoader.cpp | `using_base_assignment.cpp` | #480 |
| A user class named `format` is treated as `std::format` | COBLoader.cpp | `class_named_format.cpp` | cause: #91 |
| `T t(S() << 0);` is parsed as a function declaration | COBLoader.cpp | `paren_init_operator.cpp` | similar: #688 |
| A nested template does not hide a class of the enclosing namespace | IRRShared.h | `nested_template_hides_forward_class.cpp` | similar: #447 (case 4) |
| A struct with the same name as an enumerator is a redefinition | glTFAsset.h | `struct_named_like_enumerator.cpp` | similar: #917 |
| At link, a `#pragma once` header gets lost if two others include each other | `drop_pragma_once.py` | `pragma_once_include_cycle/` | #390 (closed) |
| At link, a header with a block comment, `#pragma once` and a guard gets lost | `drop_pragma_once.py` | `pragma_once_after_comment/` | similar: #386 |
| At link, a function in an unnamed namespace of a header is defined twice, if there is also a C file | glTFAsset.inl, glTF2Asset.inl | `unnamed_namespace_with_c_file/` | #923 |
| At link, a `using namespace` that two headers contain gets lost | 3DSExporter.cpp | `using_directive_two_headers/` | #37 (closed) |
| At link, a static C function clashes with another file's, if there is also a C++ file | `ports/kubazip` | `static_c_function/` | none found |
| On macOS, `mach/clock.h` does not exist | `contrib/Open3DGC/o3dgcTimer.h` | | not searched |

On Windows, FTLC programs see a POSIX system, so one test needs `/var/tmp`: `run.sh` creates it.

The change to `test/CMakeLists.txt` is only about using vcpkg's RapidJSON, not about FTLC.
