#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p assets/scratch/build
for f in assets/generated/views/*.png; do
    id=$(basename "$f" .png)
    cache=assets/scratch/build/$id
    if [[ ! -e "$cache.rgb" || "$f" -nt "$cache.rgb" ]]; then
        ffmpeg -loglevel error -y -i "$f" -vf scale=1672:940:flags=lanczos -pix_fmt rgb24 -f rawvideo "$cache.rgb"
    fi
    d="assets/generated/depth/$id.png"
    if [[ ! -e "$cache.d16" || "$d" -nt "$cache.d16" ]]; then
        ffmpeg -loglevel error -y -i "$d" -vf scale=1672:940:flags=bicubic -pix_fmt gray16le -f rawvideo "$cache.d16"
    fi
done
