"""Stabilize 24 fps footage and interpolate to the 60 fps camera timeline.
Run on a generated video in a Python environment with OpenCV and NumPy.
Rendered clips are saved for CPU-only, offline assembly.
"""
from pathlib import Path
from argparse import ArgumentParser
import subprocess
import cv2
import numpy as np

def read_clip(src):
    cap = cv2.VideoCapture(str(src))
    frames = []
    while True:
        ok, f = cap.read()
        if not ok:
            break
        frames.append(f)
    cap.release()
    if len(frames)<3:
        raise ValueError(f"No video in {src}")
    return frames

def xy(w,h):
    return np.stack(np.meshgrid(np.arange(w,dtype=np.float32),np.arange(h,dtype=np.float32)),axis=-1)

def camera_deltas(frames):
    h,w=frames[0].shape[:2]
    center=np.array([w/2,h/2],np.float32)
    moves=[[0.,0.,0.]]
    last=cv2.cvtColor(frames[0],cv2.COLOR_BGR2GRAY)
    for cur in frames[1:]:
        gray=cv2.cvtColor(cur,cv2.COLOR_BGR2GRAY)
        pts=cv2.goodFeaturesToTrack(last,450,.009,10,blockSize=5)
        delta=[0.,0.,0.]
        if pts is not None and len(pts)>5:
            q,st,err=cv2.calcOpticalFlowPyrLK(last,gray,pts,None,winSize=(25,25),maxLevel=3)
            use=(st.ravel()!=0)&(err.ravel()<30.)
            p=pts[use].reshape(-1,2)-center
            q=q[use].reshape(-1,2)-center
            if len(p)>10:
                A,ok=cv2.estimateAffinePartial2D(p,q,method=cv2.RANSAC,ransacReprojThreshold=2.25)
                if A is not None and ok.sum()>20:
                    delta=[A[0,2],A[1,2],np.arctan2(A[1,0],A[0,0])]
        last=gray
        moves.append(delta)
    return np.array(moves)

def stabilise(frames):
    h,w=frames[0].shape[:2]
    moves=camera_deltas(frames)
    # Smooth around the intended camera trajectory without pulling the first
    # frames into a stationary hold. A linear trend continues at the endpoints.
    path=moves.cumsum(0)
    r=9
    edge=np.arange(1,r+1)[:,None]
    base=np.concatenate([path[:1]-moves[1:7].mean(0)*edge[::-1],path,path[-1:]+moves[-7:].mean(0)*edge])
    weights=np.exp(-.5*(np.arange(-r,r+1)/3.8)**2)
    weights/=weights.sum()
    smoothed=sum(w*base[i:i+len(path)] for i,w in enumerate(weights))
    drift=(smoothed-path)*[.96,.96,.89]
    drift=np.clip(drift,[-11,-9,-.009],[11,9,.009])
    radius=abs(drift[:,0]).max()+h/2*abs(drift[:,2]).max()+1.5
    # A single small crop for the entire clip. No animated lens scaling.
    coverage=max(1.011,w/(w-2*radius))
    for k,(x,y,rot) in enumerate(drift):
        A=cv2.getRotationMatrix2D((w/2,h/2),-rot*180/np.pi,coverage)
        A[:,2]+=np.array([x,y])
        frames[k]=cv2.warpAffine(frames[k],A,(w,h),flags=cv2.INTER_CUBIC,borderMode=cv2.BORDER_REFLECT_101)
    print('Path correction, peak XY pixels / degrees', np.round(abs(drift).max(0)*[1,1,180/np.pi],2))
    return frames

def between(frames,nframes):
    h,w=frames[0].shape[:2]
    grid=xy(w,h)
    flow=cv2.DISOpticalFlow_create(cv2.DISOPTICAL_FLOW_PRESET_MEDIUM)
    flow.setFinestScale(1)
    flow.setVariationalRefinementIterations(2)
    last=-1
    for u in np.linspace(0,len(frames)-1,nframes):
        i=int(u)
        t=u-i
        if t<.018:
            yield frames[i];continue
        if t>.982:
            yield frames[i+1];continue
        if last!=i:
            last=i
            g0=cv2.cvtColor(frames[i],cv2.COLOR_BGR2GRAY)
            g1=cv2.cvtColor(frames[i+1],cv2.COLOR_BGR2GRAY)
            f=flow.calc(g0,g1,None);b=flow.calc(g1,g0,None)
            # Preserve objects visible on only one side of an occlusion.
            def confidence(a,other):
                rev=cv2.remap(other,grid+a,None,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
                return 1/(1+.11*np.square(a+rev).sum(axis=2))
            cf=confidence(f,b);cb=confidence(b,f)
        m0=grid-f*np.float32(t)
        m1=grid-b*np.float32(1-t)
        a=cv2.remap(frames[i],m0,None,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
        z=cv2.remap(frames[i+1],m1,None,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
        wa=(1-t)*cv2.remap(cf,m0,None,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
        wz=t*cv2.remap(cb,m1,None,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
        yield cv2.blendLinear(a,z,wa.astype('f'),wz.astype('f'))

def process(source,number,cut_tail=0,cut_head=0):
    output=Path('assets/generated/motion')/f'{number}.mp4'
    cuts=Path('src/glide/sequence.txt').read_text().splitlines()
    count={k:int(n) for k,n,_ in (x.split() for x in cuts)}[number]
    frames=read_clip(source)
    if number=="13" and not cut_tail:cut_tail=12
    if number=="11":
        cut_head,cut_tail=3,18
        # Suppress the grain in the miniature's foliage before computing flow.
        frames=[cv2.bilateralFilter(f,5,26,2.2) for f in frames]
    frames=frames[cut_head:len(frames)-cut_tail]
    h,w=frames[0].shape[:2]
    print('Input size',w,h,len(frames),'output',count)
    use_set=number in ('10','13','17')
    prefix=[] if not use_set else ['assets/scratch/glide/street',str(w),str(h),str(count),number]
    pixfmt='rgb24' if use_set else 'bgr24'
    dims='1280x720' if use_set else f'{w}x{h}'
    cmd=['ffmpeg','-v','error','-y','-f','rawvideo','-framerate','60','-s',dims,'-pix_fmt',pixfmt,'-i','-',
         '-vf','crop=min(iw\\,ih*16/9):min(ih\\,iw*9/16),scale=1920:1080:flags=lanczos:out_color_matrix=bt709:out_range=tv,unsharp=5:5:0.32:5:5:0,format=yuv420p',
         '-an','-c:v','libx264','-threads','5','-crf','14','-preset','veryfast','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-movflags','+faststart',str(output)]
    if number=="11":
        k=cmd.index('-vf')+1
        cmd[k]='hqdn3d=4:3:3:2,'+cmd[k].replace('5:5:0.32','5:5:0.11')
    p=subprocess.Popen(cmd,stdin=subprocess.PIPE)
    writer=subprocess.Popen(prefix,stdin=subprocess.PIPE,stdout=p.stdin) if use_set else p
    try:
        for frame in between(stabilise(frames),count):
            writer.stdin.write((cv2.cvtColor(frame,cv2.COLOR_BGR2RGB) if use_set else frame).tobytes())
    finally:
        writer.stdin.close()
        if writer is not p:
            if writer.wait(): raise ValueError('Street projection failed')
            p.stdin.close()
    if p.wait():
        raise ValueError('FFmpeg could not encode '+str(output))
    print(output)

if __name__=='__main__':
    ap=ArgumentParser()
    ap.add_argument("source", type=Path)
    ap.add_argument("number")
    ap.add_argument("--cut-tail",type=int,default=0)
    ap.add_argument("--cut-head",type=int,default=0)
    args=ap.parse_args()
    cv2.setNumThreads(2)
    process(**vars(args))
