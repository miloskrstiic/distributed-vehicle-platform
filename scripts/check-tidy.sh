#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."
build_dir="${1:-build}"

if [[ ! -f "$build_dir/compile_commands.json" ]]; then
    echo "Configure CMake with -DCMAKE_EXPORT_COMPILE_COMMANDS=ON first." >&2
    exit 1
fi

git ls-files -z -- '*.cpp' | xargs -0 -r clang-tidy-21 -p "$build_dir"
