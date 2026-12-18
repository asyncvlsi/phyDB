#!/usr/bin/env bash
set -euo pipefail

cmake -S . -B build "$@"
cmake --build build --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-2}"
cmake --install build
