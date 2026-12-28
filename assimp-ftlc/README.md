# assimp built with FTLC

Builds [assimp](https://github.com/assimp/assimp) v6.0.6 and its unit tests with [FTLC](https://github.com/rysana-os/ftlc) 0.5.2, using static vcpkg dependencies, then runs the tests on Linux, macOS and Windows. The `native` jobs do the same with GCC, Apple Clang and MSVC, from the same patched sources. Everything is built in Release.

`run.sh ftlc|native`, started in an empty folder, does the whole thing.

FTLC 0.5.2 does not build the original sources. These changes work around it:

| Problem in FTLC | Workaround | Reproducer |
|---|---|---|
| Overload deduced as `T&` (non-const) is chosen for a temporary | `assimp.patch`, FBXConverter.cpp | `repro/deduced_nonconst_ref.cpp` |
| Second operand of `\|\|` is not converted with `operator bool` | BlenderLoader.cpp | `repro/or_second_operand_conversion.cpp` |
| `using Base::operator=` is ignored | COBLoader.cpp | `repro/using_base_assignment.cpp` |
| A user class named `format` is treated as `std::format` | COBLoader.cpp | `repro/class_named_format.cpp` |
| `T t(S() << 0);` is parsed as a function declaration | COBLoader.cpp | `repro/paren_init_operator.cpp` |
| A nested template does not hide a forward-declared class of the enclosing namespace | IRRShared.h | `repro/nested_template_hides_forward_class.cpp` |
| A struct with the same name as an enumerator is reported as a redefinition | glTFAsset.h | `repro/struct_named_like_enumerator.cpp` |
| At link, headers with both `#pragma once` and an include guard get lost | `drop_pragma_once.py` | none yet |
| At link, functions in an unnamed namespace of a header are "multiple definition" | glTFAsset.inl, glTF2Asset.inl | none yet |
| At link, `using namespace` of a source file gets lost | 3DSExporter.cpp | none yet |
| At link, static functions of miniz clash with the zlib ones | `ports/kubazip` | none yet |
| On macOS, `mach/clock.h` does not exist | `contrib/Open3DGC/o3dgcTimer.h` | none yet |

On Windows, FTLC programs see a POSIX system, so one test needs `/var/tmp`: `run.sh` creates it.

The change to `test/CMakeLists.txt` is only about using vcpkg's RapidJSON, not about FTLC.
