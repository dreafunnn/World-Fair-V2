#!/bin/bash
# Offline conform. The first five scenes are finished video takes. Rebuild
# just the later 3D shots unless --assemble selects cached geometry.
set -euo pipefail
cd "$(dirname "$0")/../.."
d=assets/scratch/promenade
mkdir -p "$d" out
if [[ "${1:-}" != "--assemble" ]]; then
    bash scripts/glide/geometry.sh 12 19 15 16 20 05 06 07 18 08
fi
python3 scripts/promenade/ambience.py
printf 'ffconcat version 1.0\n' > "$d/film.ffconcat"
while read -r id frames kind; do
    case "$id" in
        01|02|03|04|09) src="../../generated/promenade/$id.mp4" ;;
        *) if [[ "$kind" == motion ]]; then src="../../generated/motion/$id.mp4"
           else src="../glide/$id.mp4"; fi ;;
    esac
    actual=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames,width,height,r_frame_rate,time_base -of csv=p=0 "$d/$src")
    if [[ "$actual" != "1920,1080,60/1,1/15360,$frames" ]]; then
        echo "Timing or dimensions wrong for $id, found $actual" >&2
        exit 1
    fi
    printf "file '%s'\n" "$src" >> "$d/film.ffconcat"
done < src/glide/sequence.txt
ffmpeg -nostdin -loglevel error -y -f concat -safe 0 -i "$d/film.ffconcat" \
    -i "$d/arrival.wav" -i src/glide/landmarks.srt \
    -map 0:v:0 -map 1:a -map 2:s -c:v copy -c:a aac -ar 48000 -b:a 256k \
    -c:s mov_text -disposition:s:0 0 -metadata:s:s:0 language=eng -metadata:s:s:0 handler_name="Landmarks" \
    -metadata title="San Francisco 1915 — A Magic Carpet Ride" \
    -metadata comment="A digital reconstruction of the Panama-Pacific International Exposition. Fourth edition." \
    -movflags +faststart "$d/movie.mp4"
python3 scripts/flight/optional_track.py "$d/movie.mp4"
mv "$d/movie.mp4" out/promenade.mp4
python3 scripts/promenade/guide.py
# A lighter file for watching just the opening.
ffmpeg -nostdin -loglevel error -y -i out/promenade.mp4 -t 25 -map 0:v -map 0:a \
    -vf scale=1280:720:flags=lanczos -c:v libx264 -pix_fmt yuv420p -crf 17 -preset veryfast -threads 6 \
    -c:a aac -b:a 224k -af 'afade=t=out:st=24.7:d=0.3' -movflags +faststart assets/generated/promenade/opening.mp4
