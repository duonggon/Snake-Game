#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")/.."
sfml_dir="${SFML_DIR:-$PWD/../.deps/sfml-3.0.2}"
if [[ ! -f "$sfml_dir/include/SFML/Graphics.hpp" ]]; then
    echo "Cần SFML 3.0.2. Đặt SFML_DIR trỏ đến thư mục chứa include/ và lib/." >&2
    exit 1
fi
binary=$(mktemp)
trap 'rm -f "$binary"' EXIT
g++ -std=c++17 -O2 -I"$sfml_dir/include" demo/BossDemo.cpp Enemy/Boss.cpp Enemy/RollingBoss.cpp Enemy/RollingBossRender.cpp -L"$sfml_dir/lib" -Wl,-rpath-link,"$sfml_dir/lib" -lsfml-graphics -lsfml-window -lsfml-system -o "$binary"
LD_LIBRARY_PATH="$sfml_dir/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$binary"
