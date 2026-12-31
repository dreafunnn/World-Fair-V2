"""Extract only selected silent intervals from local copies of the three archive reels.
During normal renders the imported excerpts are used directly. No network required.
"""
import sys,subprocess as sp,shutil
from pathlib import Path
bancroft,gould,long,output=map(Path,sys.argv[1:])
output.mkdir(exist_ok=True,parents=True)
reels=dict(bancroft=bancroft,gould=gould,long=long)
for row in Path('src/archive/shots.tsv').read_text().splitlines():
    if row.startswith('#') or not row:continue
    name,end,source,offset,*settings=row.split()
    if source not in reels:continue
    # Extra frames before/after are for deinterlacing. Keep the original compressed picture.
    lead=max(0,float(offset)-.55)
    clip=output/f'fair-{name}.mp4'
    sp.run(['ffmpeg','-nostdin','-loglevel','error','-y','-ss',str(lead),'-i',str(reels[source]),'-t',str(float(settings[0])+1.1),'-map','0:v:0','-c:v','copy','-map_metadata','-1',str(clip)],check=True)
