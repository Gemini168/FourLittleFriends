#!/bin/bash
# Recreate the README animation after running npm run assets.
set -euo pipefail
mkdir -p preview
gcc -c build/elf.S -o build/elf.o
gcc -O3 -fno-strict-aliasing build/feature.c build/elf.o -o build/feature
ffmpeg -v error -y -i project/assets/winter.png -vf "scale=1000:562,crop=1000:412:0:96,format=bgra" -frames:v 1 -f rawvideo build/snow.raw
build/feature | ffmpeg -v error -y -f rawvideo -s 1000x412 -pix_fmt bgra -framerate 25 -i - -vf 'scale=800:-2:flags=lanczos' -an -c:v libwebp_anim -quality 76 -compression_level 3 -loop 0 preview/friends.webp
