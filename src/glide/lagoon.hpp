#pragma once
#include "production.hpp"
#include "reflection.hpp"
namespace gardens {
inline void terrace(Set& s,V a,V b,bool dark=false){
    V d=unit(b-a),v=V(-d.z,0,d.x),y(0,1,0);
    V stone=dark?V(.374,.304,.211):V(.889,.782,.65);
    auto slab=[&](float h,float top,float w,V c){
        auto A=a+v*w+y*h,B=b+v*w+y*h,C=b-v*w+y*h,D=a-v*w+y*h;
        auto up=y*(top-h);
        auto face=[&](V x,V y,float k){
            s.f.rect(3,x+up,y+up,y,x,.166f,.2f,.216f,.319f,c*k);
        };
        face(A,B,1.51f);face(C,D,1.04f);face(B,C,1.33f);face(D,A,1.18f);
        s.f.rect(0,A+up,B+up,C+up,D+up,0,0,1,1,c*1.098f);
    };
    slab(-.32,.17,.24,stone*.81f);slab(.17,.235,.27,stone*.92f);
    slab(1,1.078,.195,stone*.88f);slab(1.078,1.177,.245,stone);
    int steps=std::max(2,int(len(b-a)/.294f));
    for(int j=0;j<=steps;j++){
        auto p=mix(a,b,float(j)/steps);
        if(j%14==0||steps==j){
            s.solidBox(p-V(.246,0,.246),p+V(.246,1.21,.246),stone);
            s.solidBox(p+V(-.301,1.18,-.301),p+V(.301,1.28,.301),stone*1.07f);
        }else s.lathe(p,{{.21,.12},{.294,.118},{.316,.085},{.346,.104},{.392,.07},{.463,.058},{.529,.071},{.649,.105},{.72,.092},{.796,.058},{.852,.087},{.882,.064},{.932,.111},{1.02,.109}},stone,.066f,14);
    }
}
inline void fountain(Set& s,V origin,float radius,float high,int count,float width=1){
    // Fine, windblown ballistic trajectories through focus.
    for(int i=0;i<count;i++){
        float a=hash1(i*15)*2*PI,phase=hash1(i*15+1),speed=.77f+.34f*hash1(i*15+2);
        float b=phase+s.seconds*speed*sqrtf(1.227f/high);
        float u=b-floorf(b),r=radius*(1+width*u*(.246f+.229f*hash1(i*15+3)));
        V p=origin+V(cosf(a)*r,(1-u*u)*high,sinf(a)*r);
        float c=.29f+.56f*hash1(i+5);
        float rad=(.009f+.016f*hash1(716*i))*width;
        s.point(p,rad*(1+2.6f*u),{.94,.98,1},c*smooth(1,.85f,u),.61f);
    }
}
inline void fan(Set &s,V a,V b,float height,int seed,float power=1){
    // A laminar plume leaves a nozzle and breaks into droplets further out.
    for(int i=0;i<6500;i++){
        float t=hash1(i*9+seed)+s.seconds*(.54f+.088f*hash1(i+115));
        t-=floorf(t);
        float q=t*(1+.13f*hash1(i+44));
        float w=hash1(seed+8*i),g=hash1(seed+i+103);
        V p=mix(a,b,q)+V((w-.5f)*.584f*q,4*t*(1-t)*height*(.85f+.236f*g),(hash1(i+5)-.5f)*.71*t);
        float gain=.21f+.58f*w;
        s.point(p,.0051f+.013f*g,{1,.963f,.899f},power*gain*(1-.64f*t),1.09f);
    }
}
inline void edge(Set &s,V a,V b){
    s.solidBox({a.x,-.18,a.z},{b.x,.14,b.z},{.67,.49,.33});
    s.solidBox({a.x-.057,.14,a.z},{b.x+.057,.29,b.z},{.893,.780,.638});
}
inline void energy(Set& s){
    auto& f=s.f;float t=s.path;
    // Flight from the splash zone. The lens crosses the reflected arch
    // at the foot of the tower, then lifts toward its entrance.
    float tt=.5f-.5f*cosf(PI*t);
    V pos(1.12f-8.39f*t,2.73f-1.61f*sinf(PI*t)+1.2f*tt,-3+10*t);
    f.camera(pos,V(mix(1.6f,-12.8f,tt),6.84f+1.65f*t,33),67);
    s.backdrop(2,64,28.6,36,0,.794);
    reflections::surface(f,s.seconds,2,64,36,.794f);
    edge(s,{-27,0,35.35},{27,0,36.03});
    edge(s,{-22,0,-14},{-21,0,35});
    for(int j=0;j<5;j++){
        float z=1.4f+3.35f*j;
        fan(s,{4.41f+j*.54f,.045f,z},{-1.72f+j*.96f,.024f,z+3.7f},4.44f+.249f*j,195+j*250,.93);
        for(int i=0;i<205;i++){
            V p={4.41f+j*.54f,.13f+.114f*hash1(i+51),z};
            s.point(p+V(hash1(i)*.43f-.20f,0,hash1(i+90)*.44f),.071f,s.ivory,.058f);
        }
    }
    s.glitter(32,-5,30,42,2230);
    f.glow(.89f*f.w,f.h*.04f,.32f*f.w,.44f*f.h,s.amber,.089*(1-.71*t));
}
inline void universe(Set &s){
    auto &f=s.f;
    float t=s.path;
    V pos(3.22f-1.79f*t,1.39f+2.46f*t,-2+11.8f*t);
    f.camera(pos,{4.63f-11.3f*t,9.51f-1.37f*t,35},65);
    s.backdrop(4,67,29.27f,42,0,.777f);
    reflections::surface(f,s.seconds,4,67,42,.777f,.66f);
    // Short colonnaded railing resting on the high canal wall.
    auto a=V(-1.6,0,42.f),b=V(-1.3,0,-2.4);
    terrace(s,a,b);
    for(int j=0;j<5;j++){
        float z=42-j*10;
        f.rect(4,{-32,0,z},{-1.66f,0,z},{-1.66f,0,z-10},{-32,0,z-10},.786f,.8f,.96f,.96f);
    }
    for(int j=0;j<8;j++) {
        float z=3.8f+j*4.1f;
        V pos(-1.49,.08f,z);
        V stone(.899f,.789f,.69f);
        s.solidBox(pos+V(-.245,0,-.25),pos+V(.24,1.21,.25),stone);
        s.lathe(pos,{{1.21,.27},{1.28,.28},{1.29,.16},{1.42,.14},{1.45,.25},{1.64,.36},{1.7,.39},{1.82,.43},{1.89,.41},{1.91,.02}},stone,.08f,36,.095);
        s.reeds(pos+V(0,1.71,0),.70,252+j,61);
        for(int i=0;i<82;i++){
            float r=.54f*sqrtf(hash1(i*73+j)),a=i*2.399f;V loc=pos+V(cosf(a)*r,2.09+.14*hash1(i+18)-.39*r*r,sinf(a)*r);
            V tint=mix(V(.85,.156,.05),V(1,.86,.468),hash1(i+j*31));
            s.lathe(loc,{{0,.017},{.052,.063},{.084,.036},{.088,.005}},tint,.02,6);
        }
    }
    terrace(s,{13.8,0,-6},{16.4,0,24});
    s.glitter(37,3,24,42,1690);
    fountain(s,{-20.99f,.12f,41.72f},5.23f,8.7f,4882,1.24f);
}
inline void fineArts(Set& s){
    float t=s.path;
    auto &f=s.f;
    V pos(-4.5f+10.7f*t,1.19f+.57f*sinf(t*PI)+1.19f*t,-2.f+7.9f*t);
    f.camera(pos,{4.1f+4.62f*t,8.25f+2.54f*t,37},65);
    s.backdrop(5,68,26.99f,39,0,.707f);
    reflections::surface(f,s.seconds,5,68,39,.707f);
    for(int j=0;j<27;j++){
        float d=hash1(j+5);
        s.reeds({-2.41f+3.34f*hash1(j+6),-.31f,.58f+2.71f*hash1(j+710)},1.31f+.58f*d,472+j,93);
    }
    for(int j=0;j<9;j++)s.reeds({-6.8f-j*.17f,-.43f,1.27f*j},1.87f+.66f*hash1(51+j),38+j,206);
    s.glitter(32,-11,24,27,1400);
    s.birds(2,-.185f,.565f,.067f,true);
    f.glow(f.w*(.124f-.27f*t),f.h*.23f,f.w*.476f,f.h*.81f,s.amber,.167f);
}
inline void hort(Set& s){
    auto &f=s.f;
    float t=s.path,u=smooth(0,1,t);
    // Look over the garden wall and descend almost to the water.
    V pos(6.72f-11.99f*t,2.01f-.71f*sinf(t*PI)+1.64f*u,-1+12.7f*t);
    f.camera(pos,{.32f-1.91f*t,8.83f+3.82f*u,39},65);
    s.backdrop(16,72,28.46,42,0,.707f);
    reflections::surface(f,s.seconds,16,72,42,.707f);
    edge(s,{8.06f,0,-15},{13.39f,0,39});
    terrace(s,{8.f,0,-8},{8.,0,36});
    for(int j=0;j<8;j++){
        V p{9.19f,0,5.7f+4.44f*j};
        s.lathe(p,{{0,.54f},{1.19f,.46f},{1.22f,.51f},{1.29f,.51f},{1.32f,.25f},{1.54f,.32f},{1.61f,.54f},{1.83f,.69f},{2.19f,.71f},{2.25f,.78f},{2.33f,.73f},{2.45f,.65f},{2.57f,.41f},{2.72f,.33f},{2.74f,.29f},{2.78f,0}},V(.92,.80,.65),.087f,56,.077f);
        s.lathe(p+V(0,2.73f,0),{{0,.14f},{.052f,.21f},{.163f,.23f},{.311f,.173f},{.42f,.038f},{.43f,0}},{.917,.83,.653},.14f);
    }
    fountain(s,{-.60f,.18f,41.5f},3.58f,2.f,2800);
    s.glitter(39,-2,11,46,2059);
    for(int i=0;i<87;i++){
        float a=2*PI*hash1(i),r=hash1(i+39);
        float x=8.2f*r*cosf(a)-.7f,y=18.99f+5.14f*r*sinf(a);
        float strength=smooth(.954f,1,sinf(3*s.seconds+442*hash1(i+73)));
        s.point({x,y,41.9f},.31f,s.ivory,.83f*strength,1.37f);
    }
}
}

