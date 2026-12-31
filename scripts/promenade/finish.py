"""Finish locally generated 24 fps takes for the 60 fps fairground sequence."""
from argparse import ArgumentParser
from pathlib import Path
import json, os, sys, subprocess
import cv2 as cv
import numpy as np
ROOT=Path(__file__).resolve().parents[2]
os.chdir(ROOT)
sys.path.insert(0,str(ROOT/'scripts/glide'))
from itertools import chain
from court import dress
from motion import read_clip, stabilise, xy
cv.setNumThreads(3)
cfg=json.loads(Path('src/promenade/takes.json').read_text())
timeline={k:int(n) for k,n,_ in [x.split() for x in Path('src/glide/sequence.txt').read_text().splitlines()]}
work=Path('assets/scratch/promenade')

def warp(a,m,method=cv.INTER_LINEAR):
    return cv.remap(a,m,None,method,borderMode=cv.BORDER_REFLECT_101)

def interpolate(frames,n):
    """Track independent motion in each direction. Refine the inverse
    mapping at moving edges and down-weight occluded samples.
    """
    flow=cv.DISOpticalFlow_create(cv.DISOPTICAL_FLOW_PRESET_MEDIUM)
    flow.setFinestScale(0)
    flow.setVariationalRefinementIterations(3)
    h,w=frames[0].shape[:2]
    coords=xy(w,h)
    gray=[cv.GaussianBlur(cv.cvtColor(f,cv.COLOR_BGR2GRAY),(3,3),.64) for f in frames]
    def confidence(f,b):
        # A point that maps back to the same place is easier to interpolate.
        err=(f+warp(b,coords+f))
        error2=cv.magnitude(err[:,:,0],err[:,:,1])**2
        return 1/(1+.18*error2)
    previous=-1
    for s in np.linspace(0,len(frames)-1,n,dtype='f'):
        j=int(s);t=s-j
        if t<.012:
            yield frames[j];continue
        if t>.988:
            yield frames[j+1];continue
        if j!=previous:
            prev,nxt=gray[j:j+2]
            f=flow.calc(prev,nxt,None)
            b=flow.calc(nxt,prev,None)
            cf,cb=confidence(f,b),confidence(b,f)
            previous=j
        def backtrack(vec,k):
            start=coords-vec*k
            r=warp(vec,start)
            return coords-(vec*.35+r*.65)*k
        m0=backtrack(f,t);m1=backtrack(b,1-t)
        a=warp(frames[j],m0,cv.INTER_CUBIC);z=warp(frames[j+1],m1,cv.INTER_CUBIC)
        v0=warp(cf,m0);v1=warp(cb,m1)
        # If neither correspondence is certain, keep the temporally
        # closer sample. This limits double edges on passing hats.
        c=(1-v0)*(1-v1)
        wa=(1-t)*(v0+c*(1-t))
        wb=t*(v1+c*t)
        yield cv.blendLinear(a,z,wa.astype('f'),wb.astype('f'))

def grade(frames,amount):
    for im in frames:
        # Limit frequency boost around highlights and high contrast edges.
        lum=cv.cvtColor(im,cv.COLOR_BGR2GRAY)
        blur=cv.GaussianBlur(lum,(7,7),1.23)
        detail=np.clip((lum.astype('f')-blur)*amount,-6.0,6.0)
        yield np.clip(im.astype('f')+detail[:,:,None]+.5,0,255).astype('uint8')

def finish(name,src=None,preview=False):
    info=cfg[name]
    count=timeline[name]
    source=src or work/f'take-{name}.mp4'
    dest=(work if preview else Path('assets/generated/promenade'))/f'{name}.mp4'
    dest.parent.mkdir(exist_ok=True,parents=True)
    clip=read_clip(source)
    if not preview and len(clip)!=info['frames']:raise ValueError('Truncated source')
    head,tail=info.get('trim',[1,0])
    clip=clip[head:len(clip)-tail]
    h,w=clip[0].shape[:2]
    print(name,len(clip),w,h,'=>',count,flush=True)
    if name=='09':
        # Cut between two distinct angles. Never interpolate across the edit.
        setup=cfg['09wide']
        wide=read_clip(work/'take-09wide.mp4')
        wh,wt=setup['trim']
        first=setup['duration_frames']
        wide=stabilise(wide[wh:len(wide)-wt])
        ready=stabilise([dress(f,i+head) for i,f in enumerate(clip)])
        frames=chain(interpolate(wide,first),interpolate(ready,count-first))
    else:
        frames=interpolate(stabilise(clip),count)
    # A constant framing across the entire take. No keyframed zoom.
    filters='crop=min(iw\\,ih*16/9):min(ih\\,iw*9/16),scale=1920:1080:flags=lanczos:out_color_matrix=bt709:out_range=tv,format=yuv420p'
    temp=dest.with_suffix('.work.mp4')
    proc=subprocess.Popen(['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','bgr24','-framerate','60','-s',f'{w}x{h}',
        '-i','-','-vf',filters,'-an','-c:v','libx264','-crf','14','-threads','6','-preset','fast',
        '-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',str(temp)],stdin=subprocess.PIPE)
    try:
        for f in grade(frames,info.get('detail',.31)):proc.stdin.write(f.tobytes())
    finally:
        proc.stdin.close()
    if proc.wait():raise RuntimeError('Encoder failed')
    temp.replace(dest)
    print(dest,flush=True)

if __name__=='__main__':
    ap=ArgumentParser()
    ap.add_argument('takes',nargs='+')
    ap.add_argument('--test',type=Path)
    opts=ap.parse_args()
    for name in opts.takes:finish(name,opts.test,bool(opts.test))
