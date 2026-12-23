#!/bin/bash
set -eo pipefail
mkdir -p output
gcc -c build/elf.S -o build/elf.o
gcc -fno-strict-aliasing -O3 build/frames.c build/elf.o -o build/frames
node build/title.cjs
cp build/title0.raw build/wall.raw
file=output/四小只-2.2三舞演示.mp4
sound=(-an)
if grep -q 'HAVE_TRACKS 1' build/music.h;then
 ffmpeg -loglevel error -y -i build/music1.wav -i build/music2.wav -i build/music3.wav -filter_complex '[0:a][1:a][2:a]concat=n=3:v=0:a=1[a]' -map '[a]' build/medley.wav
 sound=(-i build/medley.wav -c:a aac -b:a 192k)
fi
./build/frames trailer | ffmpeg -y -loglevel error -f rawvideo -pixel_format bgra -video_size 1280x720 -framerate 120 -i - "${sound[@]}" -c:v libx264 -pix_fmt yuv420p -crf 16 -preset fast -threads 5 -metadata title='四小只 2.2 · 三舞连播' -movflags +faststart "$file"
ffprobe -v error -show_entries stream=avg_frame_rate,codec_name,width,height,duration,nb_frames -of json "$file"
