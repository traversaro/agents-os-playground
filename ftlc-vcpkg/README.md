# FTLC against the vcpkg ports

Builds every vcpkg port with [FTLC](https://github.com/rysana-os/ftlc) as the C and C++ compiler (static, release only, x64 Linux).
Host tools are built with GCC. Results are reported in an issue of this repository.

- `ports.txt`: all ports, in order. vcpkg publishes no download counts, so the order is the "popular" list of
  [vcpkg.link](https://vcpkg.link/browse/popular) (200 ports), then the number of ports that depend on each.
- `triplets/`: the FTLC triplet, and the same triplet with GCC as a control.
- `sweep.py`: builds the ports of one shard and checks that each static library also links.
- `versions.env`: the FTLC and vcpkg commits. `config.json`: which ports to run.
