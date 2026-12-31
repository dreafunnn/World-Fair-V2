"""Montage of existing ambience plus the separate Edison guide cylinder.
All times are editorial. The fair reels themselves contribute no audio.
"""
import subprocess as sp
from pathlib import Path
work=Path('assets/scratch/archive')
# source in, out, timeline in, gain, fade in/out
bed=[
 (0,3.1,0,-4,.30,.78),(20.38,25.76,2.11,-5,.95,1.3),(35.78,39.92,6.09,-5,1.23,1.2),
 (53.0,57.8,9,-4,1.24,.9),(63.36,69.83,12.73,-7,1.17,1.75),
 (74.5,78.9,17.32,-2,1.43,1.09),(10.45,13.06,20.27,-9,.98,.89),
 (0,3.03,21.78,-6,1.13,1.12),(23.2,25.87,23.63,-4,.91,1.02),
 (76.14,78.56,25.14,-3,.85,.87),(57.3,61.15,26.52,-2,1.02,1.16),
 (65.26,70.9,28.94,-8,1.3,1.31),(16.3,19.52,33.11,-5,1.21,1.15),
 (53.06,57.21,35.15,-3,1.1,.94),(0,3.05,38.07,-4,1.04,.72),
 (20.94,25.91,40.24,-4,.78,1.04),(37.8,40.56,44.17,-6,.9,1.13),
 (24.37,25.94,45.86,-7,.85,.79),(75.03,78.33,55.05,-5,1.38,.99),
 (67,71.58,57.10,-9,1.17,1.27),(35.8,39.9,60.4,-6,1.19,1.15),
 (43.07,51.29,63.52,-6,1.3,1.34),(48.1,51.87,70.63,-7,.8,1.01),
 (20.49,23.69,73.2,-7,1,1.08),(63.49,69.44,75.51,-9,1.01,1.51),
 (52,57.36,80.22,-4,1.22,1.13),(57,61.21,84.53,-4,1.22,1.31),
 (67.06,71.8,87.13,-6,1.22,1.23),(15.76,19.3,90.65,-4,1.22,1.32),
 (53.18,57.3,92.93,-3,1.14,1.1),(63.62,71.55,96.02,-8,1.07,1.54),
 (75.12,78.69,102.44,-3,1.44,1.3),(69.12,74,104.46,-11,1.12,1.04),
 (57.51,61.14,108.17,-6,1.1,1.13),(22.39,25.97,110.55,-6,1.19,1.05),
 (0,2.99,113.19,-7,.89,1.2),(20.36,25.88,115.25,-5,.93,1.34),
 (74.77,78.15,119.25,-4,1.3,1.17),(67.18,71.89,121.3,-10,1.2,1.4),
 (75.02,78.62,124.49,-4,1.3,1.56),(79.75,83,126.48,-6,1.31,1.35)]
base=['ffmpeg','-nostdin','-v','error','-y']
sp.run(base+['-i','assets/imported/fair-miraflores.wav','-af','afade=t=in:d=0.27,afade=t=out:st=8.43:d=0.23,volume=0.8dB,adelay=47400,apad=whole_dur=130','-c:a','pcm_s24le',str(work/'edison.wav')],check=True)
graph=[]
tracks=''
for i,(a,b,t,gain,fi,fo) in enumerate(bed):
    graph.append(f'[0:a]atrim=start={a}:end={b},asetpts=PTS-STARTPTS,volume={gain}dB,afade=t=in:d={fi}:curve=qsin,afade=t=out:st={b-a-fo}:d={fo}:curve=qsin,adelay={round(t*1000)}:all=1[b{i}]')
    tracks+=f'[b{i}]'
graph.append(f'{tracks}amix=inputs={len(bed)}:normalize=0,highpass=f=60,lowpass=f=6800[bed]')
graph.append('[1:a]pan=stereo|c0=c0|c1=c0[voice]')
graph.append('[bed][voice]amix=inputs=2:normalize=0,alimiter=limit=0.87:level=0:latency=1[out]')
sp.run(base+['-i','assets/generated/audio/extended.wav','-i',str(work/'edison.wav'),'-filter_complex',';'.join(graph),'-map','[out]','-c:a','pcm_s24le',str(work/'ambience.wav')],check=True)
