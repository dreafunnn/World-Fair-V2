#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
d=assets/scratch/archive
mkdir -p "$d" assets/generated/archive out
# Rebuild the photographic edit on request. Normal assembly uses the
# high-quality cached picture and requires only Python and FFmpeg.
if [[ "${1:-}" = "--picture" || ! -e assets/generated/archive/picture.mp4 ]];then
  swift scripts/archive/plates.swift
  python3 -B scripts/archive/picture.py
fi
python3 scripts/archive/sound.py
ffmpeg -v error -nostdin -y -i assets/generated/archive/picture.mp4 \
 -i "$d/ambience.wav" -i "$d/edison.wav" -i src/archive/captions.srt -i src/archive/chapters.txt \
 -map 0:v:0 -map 1:a:0 -map 2:a:0 -map 3:s:0 -map_chapters 4 \
 -c:v copy -c:a aac -b:a:0 224k -b:a:1 128k -ar 48000 -c:s mov_text \
 -disposition:a:0 default -disposition:a:1 0 -disposition:s:0 0 \
 -metadata title="World Fair V2 — San Francisco, 1915" \
 -metadata comment="Panama-Pacific International Exposition. Archival film and photographs. Reconstructed ambience with an excerpt from an Edison cylinder. See the accompanying guide for credits." \
 -metadata:s:a:0 language=eng -metadata:s:a:0 handler_name="Ambience and Edison cylinder" -metadata:s:a:0 title="Ambience and Edison cylinder" \
 -metadata:s:a:1 language=eng -metadata:s:a:1 handler_name="Edison cylinder only" -metadata:s:a:1 title="Edison cylinder only" \
 -metadata:s:s:0 language=eng -metadata:s:s:0 handler_name="English" \
 -movflags +faststart "$d/movie.mp4"
python3 scripts/archive/optional_track.py "$d/movie.mp4"
mv "$d/movie.mp4" out/archive.mp4
