"""Measure translation of the film gate, leaving photographed motion in place.
Offsets and exposure are measured in the source, never by inventing extra frames.
"""
from pathlib import Path
import cv2 as cv, numpy as np
import sys, subprocess as sp, json
cv.setNumThreads(2)
source=Path('assets/imported')
tmp=Path('assets/scratch/archive')
shots = [row.split() for row in Path('src/archive/shots.tsv').read_text().splitlines() if row and not row.startswith('#')]
def scan(row):
    name,_,reel,offset,dur,*_=row
    width,height=(720,540) if reel=='bancroft' else (640,480)
    n=round(float(dur)*29.97)
    vf='format=gray'
    if reel in ('gould','long'):
        vf='fieldmatch=order=tff:combmatch=full,bwdif=mode=send_frame:parity=tff:deint=interlaced,'+vf
    start=min(.55,float(offset))
    data=sp.check_output(['ffmpeg','-nostdin','-v','error','-filter_threads','2','-i',str(source/f'fair-{name}.mp4'),'-vf',vf,'-ss',str(start),'-frames:v',str(n),'-f','rawvideo','-pix_fmt','gray','-'])
    arr=np.frombuffer(data,np.uint8).reshape(-1,height,width)
    assert n==len(arr), (name,len(arr),n)
    return arr

def smooth(a,sigma):
    # Extend the camera movement beyond both ends of the selected passage.
    r=int(sigma*3)
    k=np.exp(-.5*(np.arange(-r,r+1)/sigma)**2)
    samples=np.pad(a,r,mode='reflect',reflect_type='odd')
    return np.convolve(samples,k/k.sum(),'valid')
def follow(frames,id):
    h,w=frames[0].shape
    mask=np.zeros_like(frames[0])
    mask[14:int(h*{1:.30,2:.37,3:.38,8:.77,11:.38,17:.67,19:.59}.get(id,.96)),16:-16]=255
    cum=[np.zeros(2)]
    for f,g in zip(frames,frames[1:]):
        pts=cv.goodFeaturesToTrack(f,150,.017,12,mask=mask,blockSize=7)
        d=np.zeros(2)
        if pts is not None and len(pts)>6:
            q,ok,err=cv.calcOpticalFlowPyrLK(f,g,pts,None,winSize=(23,23),maxLevel=2)
            tr=(q-pts).reshape(-1,2)[(ok.ravel()>0)&(err.ravel()<30)]
            if len(tr)>5:
                med=np.median(tr,axis=0)
                stable=tr[np.linalg.norm(tr-med,axis=1)<1.35]
                if len(stable)>=5:
                    d=np.mean(stable,axis=0)
        if np.max(abs(d))>36:d*=0
        cum.append(cum[-1]+d)
    cur=np.array(cum)
    # For static positions soak up more of the frame weave.
    sig=8 if id in [2,4,10,11,12,13,20,21,22] else 15
    target=np.column_stack([smooth(axis,sig) for axis in cur.T])
    fix=target-cur
    if id in (8,17,23,24,26,27):
        # Heavy vertical slippage in the print. Match to fixed masonry
        # in one frame to keep the performers and water free to move.
        imgs=frames[:,:360,164:440]
        win=cv.createHanningWindow(imgs.shape[1:][::-1],cv.CV_32F)
        shifts=np.array([cv.phaseCorrelate(imgs[35].astype(np.float32),g.astype(np.float32),win)[0] for g in imgs])
        center=np.array({8:(0,-12),17:(0,3),23:(0,-2),24:(0,-1),26:(0,0),27:(0,0)}[id])
        if id==27:center=np.median(shifts,axis=0)
        fix=center-shifts
    return fix,cur

def measure(row):
    name=row[0]
    id=int(name[:2])
    frames=scan(row)
    h,w=frames[0].shape
    mask=frames[:,20:-20:4,20:-20:4]
    means=mask.mean((1,2))
    p1,p99=np.percentile(mask,[.18,99.82])
    # Correct only modest, fast changes in density, leaving the movement
    # of the searchlights and the original lighting intact.
    correction=np.clip((smooth(means,3.7)-means)*.96,-18,18)
    if id in (23,24):correction=np.clip((smooth(means,2.7)-means)*.72,-10,10)
    if id==22:correction=np.clip((smooth(means,4)-means),-32,32)
    fix,cur=follow(frames,id)
    limits=np.maximum(0,np.array([w,h])*(1-float(row[5]))/2-([7,6] if row[2]=='bancroft' else [5,6]))
    print(name,'range',round(p1),round(p99),'high',round(means.max()),'light',round(means.std(),1),'travel',np.round(cur[-1],1),'correction',np.round(np.max(abs(fix),axis=0),1),'max',np.round(limits,1),'speed',np.max(abs(np.diff(cur,axis=0)),axis=0).round(1),flush=True)
    fix=np.clip(fix,-limits,limits)
    return np.column_stack([fix,correction]).round(3).tolist()
if __name__=='__main__':
    data={}
    if len(sys.argv)>1:data=json.loads(Path('src/archive/registration.json').read_text())
    data={row[0]:(data[row[0]] if row[0] in data and row[0] not in sys.argv else measure(row)) for row in shots if len(row)>4}
    Path('src/archive/registration.json').write_text(json.dumps(data,separators=(',',':'))+'\n')
