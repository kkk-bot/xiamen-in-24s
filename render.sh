#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
cd build
export PYTHONDONTWRITEBYTECODE=1
python3 ../src/sound.py
python3 ../src/titles.py
clang++ -I. -std=c++17 -O3 -ffast-math -fblocks ../src/new.cpp -o film
python3 ../src/source.py 0 35 | ./film 0 35 | ffmpeg -nostats -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 2160x2880 -framerate 24 -i pipe:0 -i island.wav -map 0:v:0 -map 1:a:0 -c:a aac -b:a 256k -vf "scale=out_color_matrix=bt709:flags=lanczos+accurate_rnd,format=yuv420p" -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -threads 7 -preset fast -crf 15 -movflags +faststart rebuilt.mp4
ffprobe -v error -show_entries stream=duration,width,height,nb_frames rebuilt.mp4
