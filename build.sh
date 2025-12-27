#!/bin/bash
set -e

cmake -S . -B build-cmake -DMLD_CONFIG_PARAMETER_SET=87 -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake -j$(nproc)
ctest --test-dir build-cmake --output-on-failure
