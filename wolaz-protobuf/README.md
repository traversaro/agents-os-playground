# CMake build for wolaz-protobuf

`wolaz-cmake-pixi.patch` adds a CMake build and a `pixi.toml` to
[wolaz-protobuf](https://github.com/woven-by-toyota/wolaz-protobuf) v1.0.3.
`.github/workflows/wolaz-cmake.yml` tests it, with `consumer/` as a downstream
project that uses the installed package.
