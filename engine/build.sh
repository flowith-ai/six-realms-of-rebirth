#!/bin/bash
# Compile the native host only. No asset downloads or rendering.
set -eu
cd "$(dirname "$0")"
mkdir -p .build/cache
export TMPDIR="$PWD/.build/" CLANG_MODULE_CACHE_PATH="$PWD/.build/cache"
clang++ -std=c++17 -O3 -ffp-contract=fast -fobjc-arc flight.mm \
  -framework Metal -framework MetalKit -framework Foundation \
  -framework CoreText -framework CoreGraphics -o .build/flight
