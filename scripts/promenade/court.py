"""Animate a long skirt on a distant walker in the poolside take."""
import numpy as np
import cv2 as cv
from math import sin

# Frame number, belt center and ground contact tracked on the moving plate.
motion=np.array([[20,188,89,153],[26,192,89,152],[32,193,93,151],[38,196,98,153],
 [44,201,100,157],[50,207,103,161],[56,210,110,169],[62,211,119,176],
 [68,212,132,187],[74,214,141,195],[80,221,151,206],[86,223,162,216],
 [92,225,170,221],[98,229,177,229],[104,231,185,236]])

def dress(plate,frame):
    x,y,foot=[np.interp(frame,motion[:,0],col) for col in motion.T[1:]]
    j,i=np.mgrid[40:251,144:272].astype('f')
    region=plate[40:251,144:272]
    k=(j-y)/(foot-y)
    t=frame*.254
    # A flared cloth profile with a half-step of lag near the hem.
    z=np.clip(k,0,1)
    u=(i-x-3.0*z-2.25*z*sin(t-1.6))/(9.1+10.2*z+.63*z*sin(t*2))
    a=np.arcsin(np.clip(u,-1,1))
    folds=np.cos(16*a+.56*np.sin(1.8*z+t))
    shade=(.79+.28*np.sin(a+.28)+.145*folds+.047*np.cos(9*a)-.17*(z<.054))
    hem=.921-.024*u*u-.018*folds+.033*np.sin(a+t)
    cloth=np.clip(shade[...,None]*np.array([83,77,84],dtype='f'),0,255)
    alpha=((abs(u)<=1)&(k>=0)&(k<=hem)).astype('f')
    # Ankle boots follow the recorded footfalls. Foreground sleeves
    # occlude the garment as the nearer pair draws level.
    color=region.astype('f')
    boots=(k>.81)&(k<1.022)&(abs(u)<.52)&(color[...,0]>184)
    color*=1-.7*cv.GaussianBlur(boots.astype('f'),(5,5),.77)[...,None]
    a=cv.GaussianBlur(alpha,(9,9),1.6)
    c=cv.GaussianBlur(cloth,(7,7),1.12)
    if frame>53:
        front=cv.cvtColor(region,cv.COLOR_BGR2GRAY)
        components,labels,stats,_=cv.connectedComponentsWithStats((front<76).astype('uint8'))
        bound=np.zeros(front.shape,bool)
        for k in range(1,components):
            if stats[k,cv.CC_STAT_HEIGHT]>56 and stats[k,cv.CC_STAT_AREA]>650:
                bound|=(labels==k)
        edge=np.where(bound&(i>210),i,400).min(axis=1)
        a*=np.clip((cv.GaussianBlur(np.minimum(edge,280).astype('f')[:,None],(1,7),1.4)-i)/3,0,1)
    region[:]=np.clip(color+(c-color)*a[...,None]+.5,0,255).astype('uint8')
    return plate
