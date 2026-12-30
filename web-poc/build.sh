#!/usr/bin/env bash
# Compila a PoC. Uso: ./build.sh  (requer .toolchain/emsdk, ver README.md)
set -euo pipefail
cd "$(dirname "$0")"
PY=$(ls -d .toolchain/emsdk/python/*/python.exe | head -1)
export EMSDK_PYTHON="$(cygpath -w "$PWD/$PY")"
EMCC="$PY .toolchain/emsdk/upstream/emscripten/em++.py"
FLAGS="-std=c++20 -O3 -msimd128 -flto -Wall -Wextra"
mkdir -p dist
# Crypto++ do repositório: só as cifras usadas por src/decrypt.cpp, sem assembly.
CPP=../zSources/Library/Cryptopp
CDEF="-I$CPP -DCRYPTOPP_DISABLE_ASM -DCRYPTOPP_DISABLE_SSE2 -w"
OBJS=""
for f in tea 3way cast casts rc5 rc6 mars marss idea gost cryptlib misc cpu fips140; do
  o=dist/obj/$f.o; mkdir -p dist/obj; OBJS="$OBJS $o"
  [ -f $o ] || $EMCC -std=c++14 -O2 -flto $CDEF -c $CPP/$f.cpp -o $o
done
$EMCC -std=c++17 -O3 -msimd128 -flto $CDEF -c src/decrypt.cpp -o dist/obj/decrypt.o; OBJS="$OBJS dist/obj/decrypt.o"
$EMCC $FLAGS src/main.cpp src/world.cpp src/fx.cpp src/cloth.cpp src/magic.cpp src/terrain.cpp src/bmd.cpp $OBJS -o dist/cliente.js \
  -sMODULARIZE -sEXPORT_ES6 -sEXPORT_NAME=criarCliente -sENVIRONMENT=web -sALLOW_MEMORY_GROWTH \
  -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sFILESYSTEM=0 -lwebsocket.js \
  -sEXPORTED_FUNCTIONS=_malloc,_free -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,UTF8ToString,HEAPU8,HEAPF32,HEAPF64
$EMCC $FLAGS tests/core.cpp src/bmd.cpp $OBJS -o dist/core_test.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB -fexceptions
$EMCC $FLAGS tests/info.cpp src/bmd.cpp $OBJS -o dist/info.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
$EMCC $FLAGS tests/names.cpp src/bmd.cpp $OBJS -o dist/names.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
$EMCC $FLAGS tests/bones.cpp src/bmd.cpp $OBJS -o dist/bones.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
$EMCC $FLAGS tests/terrain.cpp src/terrain.cpp $OBJS -o dist/terrain_test.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
$EMCC $FLAGS tests/files.cpp $OBJS -o dist/files_test.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
$EMCC $FLAGS tests/dump.cpp $OBJS -o dist/dump.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
$EMCC $FLAGS tests/objects.cpp src/terrain.cpp $OBJS -o dist/objects.cjs -sENVIRONMENT=node -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB
ls -l dist
