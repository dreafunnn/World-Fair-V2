#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
dir=assets/scratch/glide
mkdir -p "$dir" out
if [[ "${1:-}" != "--assemble" ]]; then
    bash scripts/glide/geometry.sh
fi
manifest="$dir/cuts.ffconcat"
printf 'ffconcat version 1.0\n' > "$manifest"
while read -r id frames kind; do
    rel="$id.mp4"
    if [[ "$kind" == "motion" ]]; then rel="../../generated/motion/$id.mp4"; fi
    readback=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames,width,height,r_frame_rate -of csv=p=0 "$dir/$rel")
    if [[ "$readback" != "1920,1080,60/1,$frames" ]]; then
        echo "Unexpected clip for $id, found $readback" >&2
        exit 1
    fi
    printf "file '%s'\n" "$rel" >> "$manifest"
done < src/glide/sequence.txt
ffmpeg -nostdin -v error -y -f concat -safe 0 -i "$manifest" \
   -i assets/generated/audio/extended.wav -i src/glide/landmarks.srt \
   -map 0:v:0 -map 1:a:0 -map 2:s:0 -c:v copy -c:a aac -b:a 256k -ar 48000 \
   -c:s mov_text -disposition:s:0 0 -metadata:s:s:0 language=eng -metadata:s:s:0 handler_name="Landmarks" \
   -metadata title="San Francisco 1915 — A Magic Carpet Ride" \
   -metadata comment="A moving digital reconstruction of the Panama-Pacific International Exposition." \
   -movflags +faststart "$dir/master.mp4"
python3 scripts/flight/optional_track.py "$dir/master.mp4"
mv "$dir/master.mp4" out/ride.mp4
