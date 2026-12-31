#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
dir=assets/scratch/build
bash scripts/flight/unpack.sh
clang++ -std=c++17 -ffast-math -O3 -Wall -Wextra -o "$dir/fly" src/flight/flight.cpp
"$dir/fly" sheet | ffmpeg -y -v error -f rawvideo -s 512x288 -pix_fmt rgb24 -i - -vf 'tile=3x18:margin=2:padding=2' -frames:v 1 -q:v 2 -update 1 "$dir/board.jpg"
