#!/usr/bin/env bash

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$PROJECT_ROOT/build"

echo "Configuring project..."
cmake -S "$PROJECT_ROOT" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=Debug

echo "Building project..."
cmake --build "$BUILD_DIR" --parallel

echo "Running host demo..."
"$BUILD_DIR/apps/host_demo/dvp_host_demo"