import re,sys,subprocess as sp
from pathlib import Path
ids=list(map(int,Path('data.h').read_text().split('seq[]={')[1].split('}')[0].split(',')))
start,end=map(int,sys.argv[1:3])
for i in ids[start:end+1]:
 if i>=40 or i in [5,8]:continue
 src=Path(f'../assets/{i}.png')
 assert src.is_file(),src
 sp.run(['ffmpeg','-v','error','-threads','2','-filter_threads','3','-i',str(src),'-vf','scale=2160:2880:flags=lanczos+accurate_rnd,format=yuv444p,unsharp=5:5:0.35:3:3:0,format=rgb24','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sys.stdout.buffer,check=True)
