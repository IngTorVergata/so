#!/bin/sh
# On Windows (Git Bash or MSYS2, with gcc on the PATH): tests the models, then compiles and runs every lab.
set -eu
cd "$(dirname "$0")/.."
flags="-std=gnu11 -O2 -D__USE_MINGW_ANSI_STDIO=1 -Wall -Wextra -Werror"
mkdir -p build
gcc $flags tests/test_lib.c lib/*.c -o build/test_lib.exe -lm
build/test_lib.exe
gcc $flags tools/so-calc.c lib/*.c -o build/so-calc.exe -lm
sh tests/so-calc.sh build/so-calc.exe
for source in labs/*/windows/*.c; do
    name=${source#labs/}
    program=build/labs/${name%.c}.exe
    mkdir -p "$(dirname "$program")"
    gcc $flags "$source" -o "$program" -lws2_32 -luser32 -ladvapi32
    echo "== ${name%.c}"
    "$program"
done
