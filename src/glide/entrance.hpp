#pragma once
#include "palms.hpp"
namespace entrance {
inline void lamp(Set& s,V p,bool lit){
    V brass=lit?V(.215,.18,.12):V(.225,.281,.215);
    s.lathe(p,{{0,.147},{.067,.178},{.16,.13},{.223,.124},{.38,.095},{.417,.131},{.493,.103},{.66,.085},{2.66,.046},{2.78,.079},{2.9,.066},{2.93,.102},{3.03,.106},{3.09,.073},{3.56,.054},{3.63,.122},{3.694,.145}},brass,.7,28,.056);
    for(int n=-1;n<=1;n++){
        V base=p+V(n*.415,n==0?3.68:3.2,0);
        V bulb=base+V(0,.199,0);
        if(n!=0){
            V prev=p+V(0,2.956,0);
            for(int j=1;j<=20;j++){
                float q=j*PI/40;
                V x=p+V(n*.415*sinf(q),3.22-.27*cosf(q),0);
                s.line(prev,x,.033,brass);
                prev=x;
            }
        }
        s.lathe(base,{{-.057,.113},{.019,.155},{.051,.136}},brass,.413,24);
        std::vector<std::pair<float,float>> rings;
        for(int j=0;j<=18;j++){
            float q=j*PI/18;
            rings.emplace_back(-.22*cosf(q),.206*sinf(q));
        }
        s.lathe(bulb,rings,lit?V(1.96,1.68,.98):V(.988,.984,.944),.25f,26);
        if(lit)s.point(bulb,.94f,{1,.62,.14},.39f);
    }
}
inline void arrival(Set& s){
    Film& f=s.f;
    float q=s.path;
    V eye{-1.84f+3.6f*q,1.51f+2.32f*q*q,-1+11.55f*q};
    f.camera(eye,{.38f,12.39f+3.79f*q,46},63.8);
    s.backdrop(1,75.6f,32.876f,47,0,.775f);
    for(int i=0;i<3;i++){
        float z=47-20*i;
        f.rect(1,{-56,0,z},{56,0,z},{56,0,z-20},{-56,0,z-20},.447,.822,.693,.999);
    }
    for(int side:{-1,1}){
        for(int j=0;j<4;j++){
            float z=5.65+10.45*j;
            V pos{side*6.93f,0,z};
            palm(f,pos,10.51f+1.7f*hash1(j),111+j+9*side,s.seconds,false);
            lamp(s,pos+V(-1.76f*side,.044f,1.1f),false);
        }
        for(int j=0;j<23;j++){
            float z=j*1.91f-1;
            float x=side*4.53f;
            float a=side>0?.187f:.022f;
            f.rect(1,{x,.19,z},{x+4*side,.19,z},{x+4*side,.19,z+2},{x,.19,z+2},a,.917f,a+.102f,.993f,{.76,.88,.56});
            s.reeds({x,.1f,z},.639f,j*side+84,45);
            for(int i=0;i<49;i++){
                V center=V(side*(4.37f+1.73f*hash1(i+22*j)),.33f+.21f*hash1(i+108*j),z+2.18f*hash1(i+34*j));
                s.lathe(center,{{0,.021},{.071,.063},{.117,.047},{.124,.002}},mix(V(.782,.076,.008),V(1.07,.79,.203),hash1(i+j*3)),.036f,5);
            }
        }
    }
    s.birds(3,-.03,.25,.021);
}
inline void finale(Set& s){
    auto &f=s.f;
    lights::tower(s);
    for(int j=0;j<4;j++){
        float z=6.77f*j+6;
        for(int a:{-1,1}){
            palm(f,{-6+10.26*a,0,z},10.13f+j*.413f,j*47+a,s.seconds,true);
            lamp(s,{-7+5.9f*a,0,z+1.2f},true);
        }
    }
}
}
