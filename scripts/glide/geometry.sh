#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
dir=assets/scratch/glide
mkdir -p "$dir"
bash scripts/flight/unpack.sh
clang++ -std=c++17 -O3 -ffast-math -Isrc/glide src/glide/ride.cpp -o "$dir/ride"
while read -r id frames kind; do
    if [[ "$kind" != geometry ]]; then continue; fi
    if [[ "$#" -gt 0 && " $* " != *" $id "* ]]; then continue; fi
    "$dir/ride" "$id" "$frames" | ffmpeg -v error -y -f rawvideo -framerate 60 -s 1920x1080 -pix_fmt rgb24 -i - -vf 'scale=out_color_matrix=bt709:out_range=tv,format=yuv420p' -an -c:v libx264 -threads 5 -crf 14 -preset veryfast -movflags +faststart -colorspace bt709 -color_trc bt709 -color_primaries bt709 "$dir/$id.render.mp4"
    mv "$dir/$id.render.mp4" "$dir/$id.mp4"
done < src/glide/sequence.txt
