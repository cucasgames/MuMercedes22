#!/usr/bin/env bash
# Compila a PoC. Uso: ./build.sh  (requer .toolchain/emsdk, ver README.md)
set -euo pipefail
cd "$(dirname "$0")"
PY=$(ls -d .toolchain/emsdk/python/*/python.exe | head -1)
export EMSDK_PYTHON="$(cygpath -w "$PWD/$PY")"
EMCC="$PY .toolchain/emsdk/upstream/emscripten/em++.py"
FLAGS="-std=c++20 -O3 -msimd128 -flto -Wall -Wextra"
mkdir -p dist
$EMCC $FLAGS src/main.cpp src/bmd.cpp -o dist/cliente.js \
  -sMODULARIZE -sEXPORT_ES6 -sEXPORT_NAME=criarCliente -sENVIRONMENT=web -sALLOW_MEMORY_GROWTH \
  -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sFILESYSTEM=0 -lwebsocket.js \
  -sEXPORTED_FUNCTIONS=_malloc,_free -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,UTF8ToString,HEAPU8,HEAPF32
$EMCC $FLAGS tests/core.cpp src/bmd.cpp -o dist/core_test.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
ls -l dist
