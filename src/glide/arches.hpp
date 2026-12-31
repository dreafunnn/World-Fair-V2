#pragma once
#include "production.hpp"
namespace archway {
// Camera reference inside the Tower of Jewels. The arch is six metres in
// radius. Stone springing, soffit, flanking murals and paving are separate
// surfaces, seen from an oblique angle as the eye glides under the vault.
inline void through(Set &s){
    auto& f=s.f;
    float t=s.path;
    float z=4.6f+14.43f*t;
    V eye{-2.28f+3.79f*t,1.75f+.55f*t,z};
    f.camera(eye,{.55f+2.64f*t,3.75f+1.46f*sinf(PI*t)+.46f*t,z+15},72);
    const float radius=6,sp=4.94f,L=22.45f;
    // Intrados of the rear arch. The center is at spring line, soffit
    // runs away from the viewer. Flanking walls terminate at floor level.
    auto uv=[](V p,float shade=1.f){
        float x=.5f+.8f*p.x/p.z,y=.677f-1.42222f*(p.y-1.67f)/p.z;
        return P(p,x,y,V(shade,shade,shade));
    };
    auto vaulted=[&](float a,float z){
        auto p=uv({radius*cosf(a),sp+radius*sinf(a),z});
        if(p.v<.044f)p.v=.044f+.047f*(1.f-cosf(15*(p.v-.044f)));
        return p;
    };
    for(int i=0;i<136;i++){
        float a=i*PI/136,b=(i+1)*PI/136;
        for(int j=0;j<20;j++){
            float u=10.f+(L-10.f)*j/20,v=u+(L-10.f)/20;
            f.quad(3,vaulted(a,u),vaulted(b,u),vaulted(b,v),vaulted(a,v));
        }
    }
    for(int side:{-1,1}){
        float wall=radius*side;
        f.rect(3,{wall,13,-2},{wall,13,9.86},{wall,0,9.86},{wall,0,-2},.038,.051,.151,.678);
        f.rect(3,{-6,8,0},{6,8,0},{6,8,10.2},{-6,8,10.2},.297,.009,.696,.036);
        for(int j=0;j<31;j++){
            float z1=9.75f+(L-9.75f)*j/31,z2=z1+(L-9.75f)/31;
            float x=side*radius;
            auto stone=[&](float z,float y){
                auto a=uv({x,y,z});
                // Keep the masonry plinth under the murals.
                if(a.v>.63f)a.v=.630f+.010f*sinf((a.v-.63f)*12);
                if(a.v>.58f && (a.u<.194f || a.u>.805f))a.u=.239f+.016f*sin(a.u*2);
                a.u=std::clamp(a.u,.027f,.972f);
                return a;
            };
            for(int k=0;k<12;k++){
                float a=sp*k/12,b=sp*(k+1)/12;
                f.quad(3,stone(z1,a),stone(z2,a),stone(z2,b),stone(z1,b));
            }
        }
        // Recessed panels, base and projecting stone cornices.
        for(float z:{10.2f,14.1f,18.65f,22.21f}){
            float x=side*radius;
            auto pilaster=[&](float bottom,float height,float depth,float wide,float u,float v,float du,float dv,float shine){
                float a=x-side*depth;
                f.rect(3,{x,bottom+height,z-wide},{a,bottom+height,z-wide},{a,bottom,z-wide},{x,bottom,z-wide},
                  u,v,u+du,v+dv,{shine,shine,shine});
                f.rect(3,{a,bottom+height,z-wide},{a,bottom+height,z+wide},{a,bottom,z+wide},{a,bottom,z-wide},u,v,u+du,v+dv);
                f.rect(3,{x,bottom+height,z+wide},{a,bottom+height,z+wide},{a,bottom,z+wide},{x,bottom,z+wide},u,v,u+du,v+dv);
            };
            pilaster(0,sp,.30f,.26f,.176f,.21f,.035f,.465f,.8f);
            pilaster(0,.58f,.43f,.39f,.166f,.61f,.043f,.07f,.73f);
            pilaster(.57f,.13f,.5f,.46f,.157f,.125f,.05f,.046f,.88f);
            pilaster(sp-.35f,.41f,.52f,.56f,.148f,.072f,.069f,.128f,.79f);
        }
    }
    for(int j=0;j<48;j++){
        auto tile=[&](float x,float z){
            float light=.84f+.18f*sinf(z*.87f+.17f*x)+.27f*smooth(13,21,z);
            auto p=uv({x,0,z},light);
            p.u=.43f+.225f*x/6;
            p.v=.796f+.20f*(L-z)/21;
            return p;
        };
        for(int k=0;k<6;k++){
            float a=k*2.f-6,b=a+2;
            float z=1.5f+(L-1.5f)*j/48,next=z+(L-1.5f)/48;
            f.quad(3,tile(a,z),tile(b,z),tile(b,next),tile(a,next));
        }
    }
    // Sunlit plaza beyond the portal, framed by the column shafts.
    const float back=63.f;
    // A broad paved walk flanked by potted bay trees and stone plinths.
    s.backdrop(4,96,35.77f,back,0,.663f);
    f.rect(1,{-54,0,back},{54,0,back},{54,0,L-.01f},{-54,0,L-.01f},.458,.912,.77,.986,{1.1,1.05,.98});
    for(int side:{-1,1})for(int k=0;k<5;k++){
        float pos=L+4+6*k;
        float x=7*side;
        V base{x,0,pos};
        V sandstone{.883,.74,.586};
        s.solidBox(base-V(.62,0,.62),base+V(.62,.19,.62),sandstone);
        s.lathe(base,{{.18,.51},{.32,.54},{.36,.46},{.49,.43},{1.24,.39},{1.31,.54},{1.44,.52},{1.45,.32},{1.55,.31},{1.67,.62},{1.92,.72},{2.03,.754},{2.07,.8},{2.14,.83},{2.17,.79},{2.17,0}},sandstone,.04);
        s.reeds(base+V(0,2.1,0),.84f,side*6+k,75);
        for(int n=0;n<125;n++){
            float r=.768f*sqrtf(hash1(n)),a=n*2.399f;
            V flower=base+V(cosf(a)*r,2.36f+.19f*sinf(n)+.27f*(1-r),sinf(a)*r);
            V col=mix(V(.88,.143,.056),V(1,.72,.345),hash1(426+n));
            s.lathe(flower,{{0,.018},{.04,.071},{.092,.055},{.108,0}},col,.05,5);
        }
    }
    // Cast projected shadows over the paving.
    for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
        float inv=f.depth[j*f.w+i];
        if(inv<.001f)continue;
        V ray=f.front+f.up*((f.h*.5f-j-.5f)/f.focal)+f.right*((i+.5f-f.w*.5f)/f.focal);
        V p=f.origin+ray/inv;
        if(fabsf(p.y)>.002f||p.z<L)continue;
        float local=fabsf(remainderf(p.z-(L+4.0f),6.0f));
        float dist=std::min(fabsf(7-p.x),fabsf(7+p.x));
        float ao=1.f-.41f*(1-smooth(.16f,1.25f,dist*dist+local*local));
        float fraction=.02f+.019f*dist, left=p.x+7.f;
        float sd=left>=0 ? left:p.x-7;
        if(sd<0&&left>0)sd=left;
        float dz=remainderf(p.z-(L+4)-.43f*sd,6.f);
        if(sd>0&&sd<3.46f&&p.z>L+2&&p.z<L+34){
           float r=.52f+.21f*smooth(1.4f,2.2f,sd);
           ao*=.65f+.35f*smooth(r-fraction,r+fraction,fabsf(dz)+max(0.f,sd-2.6f));
        }
        auto *c=&f.rgb[3*(j*f.w+i)];
        for(int k=0;k<3;k++)c[k]=byte3(c[k]*ao);
    }
    // Break up the sunbeam with dust of different flight times.
    for(int j=0;j<680;j++){
        float x=hash1(5*j)*13-6.5f+s.seconds*.112f;
        float y=hash1(5*j+1)*9.f-.077f*s.seconds;
        float z=hash1(5*j+2)*19+7.1;
        float a=1-smooth(0,2.2f,fabsf(4+y*.77f-x-3.98f));
        s.point({x,y,z},.008f,s.ivory,.51f*a*sat(sinf(j+s.seconds*1.3f)));
    }
    float power=.16f*smooth(.34f,.994f,t);
    f.glow(f.w*.33,f.h*.25,f.w*.63f,f.h*.79f,{1,.82,.53},power);
}
}

