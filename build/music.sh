#!/bin/bash
# Optional local input. The clips themselves stay outside the source tree.
set -e
mkdir -p local
for i in 1 2 3 4; do
 case $i in
 1) samples=375600; fade=7.75; gain=0.36;;
 2) samples=698400; fade=14.48; gain=0.75;;
 3) samples=600000; fade=12.43; gain=0.62;;
 4) samples=562560; fade=11.65; gain=0.63;;
 esac
 if [ -n "${!i:-}" ]; then
 ffmpeg -loglevel error -y -i "${!i}" -vn -af "aresample=48000,asetpts=N/SR/TB,apad,atrim=end_sample=$samples,asetpts=N/SR/TB,volume=$gain,afade=t=in:d=0.018,afade=t=out:st=$fade:d=0.07" -ac 2 -ar 48000 -map_metadata -1 -c:a pcm_s16le local/music$i.wav
 fi
done
