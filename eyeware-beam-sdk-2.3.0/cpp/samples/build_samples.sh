#!/usr/bin/env bash
set -euo pipefail

# Create build directory if it doesn't exist
mkdir -p build bin

cd build

# CMAKE_OSX_ARCHITECTURES only affects Apple toolchains; Linux configure ignores it.
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$(cd .. && pwd)/bin" -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" ..

# Build and install the project
cmake --build . --target install --config Release --parallel

cd ..

echo "Build completed."
