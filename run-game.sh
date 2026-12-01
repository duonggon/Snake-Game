#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")"
sfml_dir="${SFML_DIR:-$PWD/../.deps/sfml-3.0.2}"
cmake -S . -B build-integrated -DCMAKE_PREFIX_PATH="$sfml_dir" -DBUILD_SHARED_LIBS=ON
cmake --build build-integrated --target SnakeBreaker --parallel 4
export LD_LIBRARY_PATH="$sfml_dir/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec ./build-integrated/SnakeBreaker
