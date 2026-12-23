set -eu
gcc -fshort-wchar -O2 -no-pie -fsanitize=address,undefined -fno-strict-aliasing build/testWin.c build/elf.o -o build/testWin
gcc -O2 -no-pie -fsanitize=address,undefined build/check.c -o build/check -lm
ASAN_OPTIONS=detect_leaks=0 ./build/testWin
ASAN_OPTIONS=detect_leaks=0 ./build/testWin fast
ASAN_OPTIONS=detect_leaks=0 ./build/testWin fast 144
ASAN_OPTIONS=detect_leaks=0 ./build/testWin fast 240
ASAN_OPTIONS=detect_leaks=0 ./build/check
node build/testJS.cjs
