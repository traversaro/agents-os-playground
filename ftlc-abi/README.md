# FTLC ABI probe
Compares [FTLC](https://github.com/rysana-os/ftlc) with GCC, Clang, Apple Clang and real MSVC (`cl.exe`):
class layout, standard library sizes, object linking, and calls into shared libraries built by the native compiler.
FTLC is bootstrapped from source with GCC 14. Results are pushed to the branch `ftlc-abi-ci-results`.
