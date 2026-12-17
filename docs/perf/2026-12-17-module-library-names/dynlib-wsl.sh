set -e
SDK=/mnt/f/Crackdown/scratch/functions-handler/sdk-ss
CATCH=/home/gaetan/lx/rexglue-sdk-src/thirdparty/catch2/extras
OUT=$HOME/fh-dynlib; rm -rf $OUT; mkdir -p $OUT/bin $OUT/obj
CXX="clang++-20 -std=c++2b -include $OUT/byteswap.h -O1 -fPIC -Wall -Wextra -I$SDK/include -I$SDK/src -I$CATCH -I$OUT/inc"
cat > $OUT/byteswap.h <<'B'
#pragma once
#include <bit>
#include <concepts>
#if !defined(__cpp_lib_byteswap)
namespace std {
template <integral T> constexpr T byteswap(T v) noexcept {
  if constexpr (sizeof(T) == 1) return v;
  else if constexpr (sizeof(T) == 2) return static_cast<T>(__builtin_bswap16(static_cast<unsigned short>(v)));
  else if constexpr (sizeof(T) == 4) return static_cast<T>(__builtin_bswap32(static_cast<unsigned int>(v)));
  else return static_cast<T>(__builtin_bswap64(static_cast<unsigned long long>(v)));
}
}
#endif
B
mkdir -p $OUT/inc/catch2 && echo '#include <catch_amalgamated.hpp>' > $OUT/inc/catch2/catch_test_macros.hpp
cat > $OUT/shim.cpp <<'S'
#include <filesystem>
#include <unistd.h>
namespace rex::filesystem {
std::filesystem::path GetExecutablePath() { char b[4096] = ""; ssize_t n = readlink("/proc/self/exe", b, sizeof b - 1); return n > 0 ? std::filesystem::path(std::string(b, n)) : std::filesystem::path(); }
std::filesystem::path GetExecutableFolder() { return GetExecutablePath().parent_path(); }
}
S
# the two modules, named as CMake names a SHARED target
$CXX -shared -DREX_TEST_MODULE_ID=1 $SDK/tests/unit/core/dynlib_modules/module.cpp -o $OUT/bin/librex_test_module_a.so
$CXX -shared -DREX_TEST_MODULE_ID=2 $SDK/tests/unit/core/dynlib_modules/module.cpp -o $OUT/bin/librex_test_module_b.so
[ -f $HOME/fh-catch.o ] || $CXX -c $CATCH/catch_amalgamated.cpp -o $HOME/fh-catch.o
$CXX -c $SDK/src/core/dynlib_posix.cpp -o $OUT/obj/dynlib.o
$CXX -c $SDK/tests/unit/core/dynlib_module_test.cpp -o $OUT/obj/test.o
$CXX -c $OUT/shim.cpp -o $OUT/obj/shim.o
$CXX $OUT/obj/*.o $HOME/fh-catch.o -ldl -o $OUT/bin/dynlib_module_tests
uname -sr; clang++-20 --version | head -1; ldd --version | head -1
cd / && $OUT/bin/dynlib_module_tests --reporter compact --success 2>&1 | tail -20
