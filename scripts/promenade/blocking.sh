#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
dir=assets/scratch/promenade
mkdir -p "$dir"
bash scripts/flight/unpack.sh
clang++ -O3 -std=c++17 -Isrc/glide src/promenade/blocking.cpp -o "$dir/blocking"
"$dir/blocking" "${1:-427}" "${2:-416}" "${3:-4.65}" | ffmpeg -loglevel error -y -f rawvideo -s 1672x940 -pix_fmt rgb24 -i - -frames:v 1 -update 1 "$dir/cast.png"
