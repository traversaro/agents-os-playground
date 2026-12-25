#!/usr/bin/env bash
# Runs in the pixi environment, from the wolaz-protobuf checkout:
#
#   ci.sh upstream BUILD_DIR   upstream's cmake/test/run_cmake_tests.sh
#   ci.sh suite BUILD_DIR      every test, with wolaz-ctest.patch applied
set -euo pipefail

stage=$1
build=$2
mkdir -p "$build"

windows=0
prefix=$CONDA_PREFIX
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*)
    windows=1
    prefix="$(cygpath -m "$CONDA_PREFIX")/Library";;
esac

case "$stage" in
  upstream)
    PROTOBUF_PREFIX="$prefix" bash cmake/test/run_cmake_tests.sh "$build/upstream"
    ;;
  suite)
    src="$build/protobuf-src"
    [[ -d "$src" ]] || git clone -q --depth 1 --branch v36.2 \
      https://github.com/protocolbuffers/protobuf.git "$src"
    runner_args=()
    # The runner needs fork(), so it does not build on Windows.
    if [[ $windows == 0 ]]; then
      cmake -S "$src" -B "$build/protobuf" -G Ninja -DCMAKE_BUILD_TYPE=Release \
        -DBUILD_SHARED_LIBS=ON -Dprotobuf_BUILD_CONFORMANCE=ON \
        -Dprotobuf_BUILD_TESTS=OFF -Dprotobuf_INSTALL=OFF \
        -Dprotobuf_LOCAL_DEPENDENCIES_ONLY=ON > "$build/protobuf-configure.log"
      cmake --build "$build/protobuf" --target conformance_test_runner > "$build/protobuf-build.log"
      runner_args=(-DWOLAZ_CONFORMANCE_TEST_RUNNER="$build/protobuf/conformance_test_runner")
    fi
    cmake -S . -B "$build/suite" -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DWOLAZ_WARNINGS_AS_ERRORS=ON -DWOLAZ_BUILD_PLUGIN=ON -DWOLAZ_BUILD_TESTS=ON \
      -DWOLAZ_LOCAL_DEPENDENCIES_ONLY=ON -DCMAKE_PREFIX_PATH="$prefix" \
      -DWOLAZ_PROTOBUF_SOURCE_DIR="$src" "${runner_args[@]}"
    cmake --build "$build/suite"
    ctest --test-dir "$build/suite" --output-on-failure
    ;;
esac
