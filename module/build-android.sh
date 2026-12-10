#!/bin/sh
# Builds native/sz/out/010035F022078000.so for the AYN Thor (Android arm64) with the NDK in $NDK.
# Needs: Eden Duo source checkout in $EDEN_SRC (headers only). No pak key: the module finds it in the running game (FindPakKey).
set -e
cd "$(dirname "$0")"
T="$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin"
B=$(mktemp -d)
cp -r . "$B/src"
cd "$B/src"
"$T/aarch64-linux-android24-clang" -O2 -fPIC -fvisibility=hidden -c third_party/aes/aes.c -o aes.o
"$T/aarch64-linux-android24-clang++" -O2 -std=c++20 -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -w \
  -ffile-prefix-map="$B/src"=. -I. -I"$EDEN_SRC/src" -shared -static-libstdc++ -Wl,--no-undefined -Wl,--exclude-libs,ALL \
  -o 010035F022078000.so sz_module.cpp third_party/bc_decoder/bc_decoder.cpp third_party/ooz/kraken.cpp \
  third_party/ooz/lzna.cpp third_party/ooz/bitknit.cpp third_party/ooz/oozlib.cpp aes.o
"$T/llvm-strip" --strip-all 010035F022078000.so
cd - >/dev/null
mkdir -p out
cp "$B/src/010035F022078000.so" out/
