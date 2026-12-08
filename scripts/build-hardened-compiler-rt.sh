#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
build_dir=${BUILD_DIR:-"$repo_root/build"}
rt_dir=${RT_DIR:-"$repo_root/build-hardened-compiler-rt"}
triple=thumbv8.1m.main-none-eabi
cpu="-mcpu=cortex-m85+nomve -mfloat-abi=hard"
# install compiler runtime headers to clang
include_dir="$("$build_dir/bin/clang" -print-resource-dir)/include"

# compile C files
compile="<DEFINES> <INCLUDES> <FLAGS> -O2 -fno-pie -o <OBJECT> -c <SOURCE>"

rm -rf "$rt_dir"

cmake -S "$repo_root/runtimes" -B "$rt_dir/cmake" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_SYSTEM_NAME=Generic \
  -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
  -DCMAKE_C_COMPILER="$build_dir/bin/clang" \
  -DCMAKE_CXX_COMPILER="$build_dir/bin/clang++" \
  -DCMAKE_ASM_COMPILER="$build_dir/bin/clang" \
  -DCMAKE_C_COMPILER_TARGET=$triple \
  -DCMAKE_CXX_COMPILER_TARGET=$triple \
  -DCMAKE_ASM_COMPILER_TARGET=$triple \
  -DCMAKE_AR="$build_dir/bin/llvm-ar" \
  -DCMAKE_RANLIB="$build_dir/bin/llvm-ranlib" \
  -DCMAKE_C_FLAGS="$cpu -fpalisade" \
  -DCMAKE_CXX_FLAGS="$cpu" \
  -DCMAKE_ASM_FLAGS="$cpu" \
  -DCMAKE_C_COMPILE_OBJECT="<CMAKE_C_COMPILER> $compile" \
  -DCMAKE_INSTALL_PREFIX="$rt_dir" \
  -DCOMPILER_RT_INSTALL_INCLUDE_DIR="$include_dir" \
  -DLLVM_ENABLE_RUNTIMES=compiler-rt \
  -DLLVM_INCLUDE_TESTS=OFF \
  -DCOMPILER_RT_BAREMETAL_BUILD=ON \
  -DCOMPILER_RT_DEFAULT_TARGET_ONLY=ON \
  -DCOMPILER_RT_INCLUDE_TESTS=OFF \
  -DCOMPILER_RT_BUILD_BUILTINS=ON \
  -DCOMPILER_RT_BUILTINS_ENABLE_PIC=OFF \
  -DCOMPILER_RT_BUILD_PALISADE=ON \
  -DCOMPILER_RT_BUILD_SANITIZERS=OFF \
  -DCOMPILER_RT_BUILD_XRAY=OFF \
  -DCOMPILER_RT_BUILD_LIBFUZZER=OFF \
  -DCOMPILER_RT_BUILD_PROFILE=OFF \
  -DCOMPILER_RT_BUILD_CTX_PROFILE=OFF \
  -DCOMPILER_RT_BUILD_MEMPROF=OFF \
  -DCOMPILER_RT_BUILD_ORC=OFF \
  -DCOMPILER_RT_BUILD_GWP_ASAN=OFF \
  "$@"

cmake --build "$rt_dir/cmake" --target install-builtins install-compiler-rt-headers

printf '\nHardened compiler-rt is in %s\n' "$rt_dir"
