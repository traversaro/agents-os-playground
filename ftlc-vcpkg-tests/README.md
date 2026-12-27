# Tests of the vcpkg ports with FTLC

Checks whether the ports that install with FTLC (see `../ftlc-vcpkg`) also work. GCC runs every test first, and only
tests that pass with GCC count.

- `run_tests.py`: turns on a port's own test options, builds, and runs `ctest` or `make check`; or runs a smoke test.
- `smoke/`: small test programs. `// flags:`, `// include:` and `// without:` at the top give extra compiler flags,
  extra include folders, and libraries of the port not to link.
- `upstream.txt`: the CMake and Autotools ports that install. `smoke.txt`: the ports with a smoke test.
  `all.txt`: both; `s:` asks for the smoke test.
- `config.json`: what the workflow runs. `test-results.csv`: the results of 27 December 2026.

A push that touches this folder runs everything unless the commit message has `[skip ci]`.
