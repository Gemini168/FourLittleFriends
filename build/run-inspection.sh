#!/bin/bash
set -euo pipefail
out="${1:-output/QA}"
mkdir -p "$out"
gcc -c build/elf.S -o build/elf.o
for source in proof sample motiontest; do
 gcc -O3 -fno-strict-aliasing "build/$source.c" build/elf.o -o "build/$source"
done
node build/boards.cjs "$out"
./build/sample | ffmpeg -loglevel error -y -pix_fmt bgra -f rawvideo -s 800x784 -framerate 120 -i - -c:v libx264 -crf 14 -preset fast -threads 3 -pix_fmt yuv420p -movflags +faststart "$out/大肥鱼与白龙-抬脚侧踢落地.mp4"
./build/motiontest
