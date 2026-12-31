"""Render the conformed photographic material to a 4:3 monochrome master.
No image synthesis. No colorization, motion interpolation or digital zoom.
"""
from negative import *
import math
register=json.loads(Path('src/archive/registration.json').read_text())
labels={a:(float(b),float(c)) for a,b,c,*_ in (l.split('\t') for l in Path('src/archive/labels.tsv').read_text().splitlines())}
# In/out density levels selected per print. Preserve detail in pale skies.
levels=[(3,242),(6,228),(-6,261),(7,247),(3,225),(11,242),(-2,221),(10,234),(6,222),(33,268),(8,258),(9,260),(63,239),(6,223),(13,243),(2,216),(33,240),(0,232),(17,232),(7,217),(31,229),(2,239),(0,248),(0,253),(2,238),(0,254),(10,234)]
# Retain the good frames at hard splices. These are 0-based source frames.
bounds={8:(2,137),12:(0,145),20:(0,156),24:(4,204)}
damaged={17:{101,102},22:{51,52},24:{40,41}}
W,H=1440,1080
rate=30
def ease(f):
    f=np.clip(f,0,1)
    return f*f*(3-2*f)

def develop(gray,id,exposure=1.,bias=0.):
    lo,hi=levels[id-1]
    v=(np.arange(256,dtype='f')+bias-lo)/(hi-lo)
    lut=(5+244*np.power(np.clip(v,0,1),1/exposure)).round().astype('uint8')
    return cv.LUT(gray,lut)
def prepare_print(row):
    id=int(row[0][:2])
    path=next(source.glob('fair-'+row[2]+'.*'))
    x,y,w,h=map(int,row[3].split(','))
    frame=cv.imread(str(path),cv.IMREAD_GRAYSCALE)[y:y+h,x:x+w]
    frame=develop(frame,id)
    if id==6:
        # Show both basins, including the edges of the print.
        inset=cv.resize(frame,(W,round(h*W/w)),interpolation=cv.INTER_AREA)
        b=(H-len(inset))//2
        base=np.zeros((H,W),np.uint8)
        base[b:b+len(inset)]=inset
    elif id==18:
        base=cv.resize(frame,(W,round(h*W/w)),interpolation=cv.INTER_AREA)
    else:
        unit=min(w//4,h//3)
        x=(w-4*unit)//2
        y=(h-3*unit)//2
        clip=frame[y:y+unit*3,x:x+unit*4]
        base=cv.resize(clip,(W,H),interpolation=cv.INTER_AREA if w>W else cv.INTER_CUBIC)
    return base

def take(row,frames):
    index=int(row[0][:2])
    key=row[0]
    num=key[:2]
    if len(row)>4:
        full=scan(row)
        h,w=full[0].shape
        a,b=bounds.get(index,(0,len(full)))
        numbers=[j for j in range(a,b) if j not in damaged.get(index,set())]
        mapping=np.array(numbers)[np.linspace(0,len(numbers)-1,frames).round().astype(int)]
        scale=W/(w*float(row[5]))
        last=None
    else: base=prepare_print(row)
    if num in labels:
        t0,t1=labels[num]
        title=cv.imread(str(tmp/f'{num}.png'),cv.IMREAD_UNCHANGED)
        alpha=title[:,:,3].astype('f')/255.
        ink=cv.cvtColor(title,cv.COLOR_BGRA2GRAY).astype('f')*alpha
    for k in range(frames):
        tm=k/rate
        if len(row)>4:
            j=mapping[k]
            if last!=j:
                dx,dy,light=register[key][j]
                film=develop(full[j],index,float(row[6]),light)
                low=cv.GaussianBlur(film,(0,0),.93)
                film=cv.addWeighted(film,1.26,low,-.26,0)
                matrix=np.array([[scale,0,W/2+scale*(dx-w/2)],[0,scale,H/2+scale*(dy-h/2)]],np.float32)
                base=cv.warpAffine(film,matrix,(W,H),flags=cv.INTER_CUBIC)
                last=j
        if index==18:
            p=k/(frames-1)
            # A measured tilt up the full height of the printed photograph.
            y=(base.shape[0]-H)*(1-.63*p-.37*ease(p))
            frame=cv.getRectSubPix(base,(W,H),((W-1)/2,y+(H-1)/2))
        else:frame=base.copy()
        if num in labels and t0<=tm<t1:
            strength=ease(min((tm-t0)/.38,(t1-tm)/.42))
            mark=frame[-len(alpha):]
            mark[:]=mark*(1-alpha*strength)+ink*strength
        fade=1
        if index==1:fade=ease((tm+.12)/.53)
        if index==26:fade=ease(((frames-1-k)/rate-.09)/1.28)
        if fade<1:frame=cv.convertScaleAbs(frame,alpha=fade)
        yield frame

def render(sel):
    # Encode the picture once, then stream copy it for the alternate audio
    # tracks, chapter markers and English timed text in the offline assembly.
    previews=[]
    if not sel:
        p=sp.Popen(['ffmpeg','-nostdin','-v','error','-y','-f','rawvideo','-pix_fmt','gray','-s',f'{W}x{H}','-r','30','-i','-','-vf','scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p,setsar=1','-c:v','libx264','-preset','fast','-crf','16','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-threads','9','-g','60','-force_key_frames',','.join(['0']+[row[1] for row in shots[:-1]]),'-movflags','+faststart',str(tmp/'picture.mp4')],stdin=sp.PIPE)
    start=0
    for row in shots:
        ix=int(row[0][:2])
        end=round(float(row[1])*rate)
        n=end-start
        start=end
        if sel and ix not in sel:continue
        print('Printing',row[0],n,'frames',flush=True)
        stamps=[0,n//3,2*n//3,n-1]
        if sel:shotsheet=[]
        for k,image in enumerate(take(row,n)):
            if sel and k in stamps:
                shotsheet.append(cv.resize(image,(304,228),interpolation=cv.INTER_AREA))
            if k==n//3 or (ix==24 and k==150):
                cv.imwrite(str(tmp/f'{row[0]}.jpg'),cv.resize(image,(768,576),interpolation=cv.INTER_AREA))
            if not sel:p.stdin.write(image.tobytes())
        if sel:previews.append(np.hstack(shotsheet))
    if not sel:
        p.stdin.close()
        if p.wait():raise SystemExit(1)
        (tmp/'picture.mp4').replace('assets/generated/archive/picture.mp4')
    else:cv.imwrite(str(tmp/'review.jpg'),np.vstack(previews))
if __name__=='__main__':render(list(map(int,sys.argv[1:])))
