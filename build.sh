#!/bin/bash

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${PROJECT_ROOT}/build"

echo "doodles..."

if [ -d "$BUILD_DIR" ]; then
    echo "clean..."
    rm -rf "$BUILD_DIR"
fi
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "[Phase 1/2] dawn..."
cmake .. -DCMAKE_BUILD_TYPE=Release -DBUILD_EXTERNALS=ON

echo "dawn_native & dawn_proc..."
cmake --build . --target dawn_native dawn_proc -j$(sysctl -n hw.ncpu || nproc)

echo "[Phase 2/2] main..."
cmake .. -DBUILD_EXTERNALS=OFF

echo "doodles..."
cmake --build . --target doodles -j$(sysctl -n hw.ncpu || nproc)

MTL_HUD_ENABLED=1 ./src/doodles

# native 优先，核心跨平台。ui 使用原生方案 swiftui 和 win3. web wasm 作为 mvp
# emcmake cmake -DPLATFORM_WEB=ON ..
# cmake --build .
# cmake -DPLATFORM_WEB=OFF ..
