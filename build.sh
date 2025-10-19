#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$ROOT_DIR/build"

LUA_INCLUDE_DIR=""
LUA_LIB=""
if [ -d "/opt/homebrew/Cellar/lua" ]; then
  LUA_PREFIX=$(ls -1 /opt/homebrew/Cellar/lua | sort -V | tail -n1)
  if [ -n "$LUA_PREFIX" ]; then
    LUA_INCLUDE_DIR="/opt/homebrew/Cellar/lua/$LUA_PREFIX/include/lua"
    LUA_LIB="/opt/homebrew/Cellar/lua/$LUA_PREFIX/lib/liblua.dylib"
  fi
fi

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

CMAKE_ARGS=("..")
if [ -n "$LUA_INCLUDE_DIR" ]; then
  CMAKE_ARGS+=("-DLUA_INCLUDE_DIR=$LUA_INCLUDE_DIR")
fi
if [ -n "$LUA_LIB" ]; then
  CMAKE_ARGS+=("-DLUA_LIB=$LUA_LIB")
fi

echo "Configuring with: cmake ${CMAKE_ARGS[*]}"
cmake "${CMAKE_ARGS[@]}"
cmake --build .

echo "Build complete. Binary at $BUILD_DIR/webserver"
