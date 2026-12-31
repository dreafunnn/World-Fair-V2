#pragma once
#include "lock.hpp"
namespace exhibit {
using byte=unsigned char;using Frame=std::vector<unsigned char>;
inline float sq(float a){return a*a;}
inline float clamp(float a){return sat(a);}
inline float lerp(float a,float b,float t){return mix(a,b,t);}
static thread_local int W,H;
#include "../flight/markers.hpp"
// Projection calibration from the convergence of the two lock walls.
// Reconstruct the lock floor, the rear hills and the seating gallery on
// connected surfaces. Each passenger moves along the same length of rail.
inline void wide(Set& s){
    auto &f=s.f;
    float t=s.path;
    V eye{-1.82f+4.10f*t,5.03f+.095f*t-.217f*smooth(.29f,1,t),-1.48f+3.66f*t};
    f.camera(eye,V(.21f+.83f*t,3.66f-1.89f*t,19.77f),57);
    auto world=[](float u,float v){
        float z=std::min(37.4f,7.1111f/max(.04f,v-.345f));
        float side=max(0.f,fabsf(u-.485f)-.188f);
        float g=smooth(.327f,.805f,v);
        if(v<.90f)z-=min(12.f,side*33.f)*(1-smooth(.26f,.832f,v));
        float y=5+( .345f-v)*z/1.42222f;
        return V((u-.5f)*z/.80f,y,z);
    };
    int nx=188,ny=136;
    std::vector<P> a(nx+1),b(nx+1);
    for(int j=0;j<=ny;j++){
        float v=1.56f*j/ny-.26f;
        for(int i=0;i<=nx;i++){
            float u=1.32f*i/nx-.16f;
            float ua=(u<0?-u:u>1?2-u:u),va=v<0?-v:v>1?2-v:v;
            auto p=world(u,v);
            if(fabsf(u-.585f)<.032f&&v>.6f)va+=.00064f*sinf(11*u+139*v+s.seconds*3);
            a[i]=P(p,ua,va);
            if(i&&j)f.quad(12,b[i-1],b[i],a[i],a[i-1]);
        }
        a.swap(b);
    }
    auto screen=[&](float u,float v){return f.project(world(u,v));};
    W=f.w;H=f.h;
    fieldMarker(f.rgb,4,.714f,.555f,.043f,.12f,screen);
    fieldMarker(f.rgb,5,.633f,.484f,.037f,.17f,screen);
    // The distant view and the tracking shot use the same moving ship.
    V r=world(.589f-.024f*t,.827f-.126f*t);
    float scale=.01126f;
    for(int i=0;i<140;i++){
        float a=(hash1(i+128)-.5f)*.515f;
        float d=hash1(i+26)+.78f*s.seconds;d-=floorf(d);
        s.point(r+V(a*(1+d*.39f),.035,-1.22-d*1.73),.053,{.795,.814,.733},.19f*(1-d),.55f);
    }
    f.origin=f.origin/scale;
    for(float& d:f.depth)d*=scale;
    miraflores::Vessel ship{f,r/scale,t*.32f};ship.build();
    for(float& d:f.depth)d/=scale;
    f.origin=eye;
    s.rail({-14.f+4.99f*t,3.41f,.31f},{1,0,0},28,1.014f,true);
}
}

