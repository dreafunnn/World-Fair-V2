#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
dir=assets/scratch/build
mkdir -p "$dir" out
bash scripts/flight/unpack.sh
clang++ -std=c++17 -ffast-math -O3 -Wall -Wextra -o "$dir/fly" src/flight/flight.cpp
"$dir/fly" master | ffmpeg -y -loglevel error -f rawvideo -pixel_format rgb24 -video_size 1920x1080 -framerate 24 -i - \
    -i assets/generated/audio/extended.wav -i src/flight/landmarks.srt -map 0:v:0 -map 1:a:0 -map 2:s:0 \
    -vf 'scale=out_color_matrix=bt709:out_range=tv,format=yuv420p' \
    -c:v libx264 -crf 16 -preset fast -colorspace bt709 -color_primaries bt709 -color_trc bt709 \
    -c:a aac -b:a 256k -ar 48000 -movflags +faststart -c:s mov_text -disposition:s:0 0 -metadata:s:s:0 language=eng -metadata:s:s:0 handler_name="Landmarks" \
    -metadata title="San Francisco 1915 — A Flight Through the Fair • Extended ride" \
    -metadata comment="An imagined ride through the Panama-Pacific International Exposition. Digital reconstruction." \
    "$dir/flight.mp4"
python3 scripts/flight/optional_track.py "$dir/flight.mp4"
mv "$dir/flight.mp4" out/extended.mp4
