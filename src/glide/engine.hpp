#pragma once
#include "api.hpp"
#include <cstdlib>
#include <cstring>
// Perspective-correct, two-sided scan conversion. All dimensions in metres.
// Filter oblique surfaces with a mip pyramid to prevent frame-to-frame shimmer.
struct Surface {
    struct RGB {unsigned char r,g,b; V val()const{return V(r,g,b);}};
    std::vector<RGB> data;
    int w,h;
    V read(float u,float v)const {
        float x=std::clamp(u*w-.5f,0.f,w-1.0002f);
        float y=std::clamp(v*h-.5f,0.f,h-1.0002f);
        int i=x,j=y;
        auto p=&data[j*w+i];
        return mix(mix(p[0].val(),p[1].val(),x-i),mix(p[w].val(),p[w+1].val(),x-i),y-j);
    }
};
struct Atlas{
    Surface m[8];
    void load(const char* file,int w=1672,int h=940){
        auto f=std::fopen(file,"rb");
        if(!f){perror(file);std::exit(1);}
        m[0].w=w;m[0].h=h;m[0].data.resize(w*h);
        if(fread(m[0].data.data(),3,w*h,f)!=size_t(w*h))std::exit(4);
        fclose(f);
        for(int i=1;i<8;i++){
            auto &s=m[i];const auto &p=m[i-1];
            s.w=max(2,p.w/2);s.h=max(2,p.h/2);s.data.resize(s.w*s.h);
            for(int j=0;j<s.h;j++)for(int k=0;k<s.w;k++){
                V c=p.read((k+.5f)/s.w,(j+.5f)/s.h);
                s.data[j*s.w+k]={(unsigned char)(c.x+.5f),(unsigned char)(c.y+.5f),(unsigned char)(c.z+.5f)};
            }
        }
    }
};
static Atlas maps[64];
inline void loadTextures(){
    for(int i=1;i<=18;i++){
        char s[150];snprintf(s,sizeof(s),"assets/scratch/build/%02d.rgb",i);maps[i].load(s);
    }
}
inline Film::Film(int W,int H):w(W),h(H),rgb(w*h*3),depth(w*h,0.f){}
inline void Film::camera(V eye,V aim,float hfov){
    focal=.5f*w/tanf(hfov*PI/360);
    origin=eye;front=unit(aim-eye);right=unit(cross(V(0,1,0),front));up=cross(front,right);
}
inline V Film::project(V world)const{
    V r=world-origin;float z=dot(r,front);
    return {w*.5f+focal*dot(r,right)/z,h*.5f-focal*dot(r,up)/z,z};
}
inline unsigned char byte3(float x){return (unsigned char)std::clamp(x+.5f,0.f,255.f);}
inline void putRGB(unsigned char* p,V c){p[0]=byte3(c.x);p[1]=byte3(c.y);p[2]=byte3(c.z);}
inline void Film::glow(float x,float y,float rx,float ry,V c,float a){
    c=c*255;
    for(int j=max(0,(int)(y-ry));j<=min(h-1,(int)(y+ry));j++)
    for(int i=max(0,(int)(x-rx));i<=min(w-1,(int)(x+rx));i++){
        float dx=(i-x)/rx,dy=(j-y)/ry,k=1-dx*dx-dy*dy;
        if(k<=0)continue;
        auto* p=&rgb[3*(j*w+i)];V old(p[0],p[1],p[2]);
        putRGB(p,old+(V(255,255,255)-old)*c*(a*k*k/255.f));
    }
}
inline void drawFacet(Film& f,int tex,P a,P b,P c){
    V r=b.p-a.p, s=c.p-a.p;
    float area=r.x*s.y-s.x*r.y;
    if(fabsf(area)<1e-6f)return;
    int lo=max(0,(int)ceilf(min({a.p.x,b.p.x,c.p.x})-.5f));
    int hi=min(f.w-1,(int)floorf(max({a.p.x,b.p.x,c.p.x})-.5f));
    int top=max(0,(int)ceilf(min({a.p.y,b.p.y,c.p.y})-.5f));
    int bot=min(f.h-1,(int)floorf(max({a.p.y,b.p.y,c.p.y})-.5f));
    if(lo>hi||top>bot)return;
    const float bx=s.y/area,by=-s.x/area,cx=-r.y/area,cy=r.x/area;
    const float za=1/a.p.z,zb=1/b.p.z,zc=1/c.p.z;
    V base(a.u*za,a.v*za,za),db=V(b.u*zb,b.v*zb,zb)-base,dc=V(c.u*zc,c.v*zc,zc)-base;
    V dx=db*bx+dc*cx,dy=db*by+dc*cy;
    V ta=a.tint*za,tb=b.tint*zb-ta,tc=c.tint*zc-ta;
    // Level from the area Jacobian at each fragment, smooth between levels.
    float factor=0;
    if(tex) factor=fabsf(((b.u-a.u)*(c.v-a.v)-(c.u-a.u)*(b.v-a.v))*
             maps[tex].m[0].w*maps[tex].m[0].h/area*za*zb*zc)*.57f;
    const float margin=-.0000018f;
    for(int y=top;y<=bot;y++){
        float py=y+.5f-a.p.y;
        int left=lo,right=hi;
        // Clip the span against the three half-spaces of the triangle.
        auto edge=[&](float k,float b0){
            if(fabsf(k)<1e-12f){if(b0<margin)right=-1;return;}
            float p=(margin-b0)/k+a.p.x-.5f;
            if(k>0)left=max(left,(int)ceilf(min(p,1e6f)));
            else right=min(right,(int)floorf(max(p,-1e6f)));
        };
        edge(bx,py*by);edge(cx,py*cy);edge(-bx-cx,1-py*(by+cy));
        if(left>right)continue;
        V baseY=base+dy*py;
        for(int x=left;x<=right;x++){
            float px=x+.5f-a.p.x;
            V z=baseY+dx*px;
            int i=y*f.w+x;
            if(z.z<f.depth[i]||z.z<=.000001f)continue;
            float d=1/z.z;
            V tint=(ta+tb*(px*bx+py*by)+tc*(px*cx+py*cy))*d;
            V color;
            if(tex==0)color=tint*255;
            else {
                float u=z.x*d,v=z.y*d;
                auto m=maps[tex].m;
                float lodVal=factor*d*d*d;
                if(lodVal<=1)color=m[0].read(u,v);
                else{
                    float lod=min(6.999f,.5f*log2f(lodVal));
                    int layer=int(lod);
                    color=mix(m[layer].read(u,v),m[layer+1].read(u,v),lod-layer);
                }
                color=color*tint;
            }
            putRGB(&f.rgb[3*i],color);f.depth[i]=z.z;
        }
    }
}
inline void Film::tri(int tex,P a,P b,P c){
    auto convert=[&](P &d){V p=d.p-origin;d.p={dot(p,right),dot(p,up),dot(p,front)};};
    convert(a);convert(b);convert(c);
    constexpr float near=.045f;
    if(max({a.p.z,b.p.z,c.p.z})<near)return;
    auto project2=[&](P& p){
        float s=focal/p.p.z;p.p.x=.5f*w+p.p.x*s;p.p.y=.5f*h-p.p.y*s;
    };
    if(min({a.p.z,b.p.z,c.p.z})>=near){
        project2(a);project2(b);project2(c);
        drawFacet(*this,tex,a,b,c);return;
    }
    P input[4]={a,b,c,a},out[6];int n=0;
    for(int i=0;i<3;i++){
        P &p=input[i],&q=input[i+1];
        bool one=p.p.z>=near,two=q.p.z>=near;
        if(one)out[n++]=p;
        if(one!=two){
            float t=(near-p.p.z)/(q.p.z-p.p.z);
            out[n++]={mix(p.p,q.p,t),mix(p.u,q.u,t),mix(p.v,q.v,t),mix(p.tint,q.tint,t)};
        }
    }
    for(int i=0;i<n;i++)project2(out[i]);
    for(int i=2;i<n;i++)drawFacet(*this,tex,out[0],out[i-1],out[i]);
}
inline void Film::quad(int tex,P a,P b,P c,P d){tri(tex,a,b,c);tri(tex,a,c,d);}
inline void Film::rect(int tex,V a,V b,V c,V d,float u0,float v0,float u1,float v1,V tint){
    quad(tex,{a,u0,v0,tint},{b,u1,v0,tint},{c,u1,v1,tint},{d,u0,v1,tint});
}
