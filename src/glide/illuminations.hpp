#pragma once
#include "lagoon.hpp"
namespace lights {
inline void torch(Set& s,V base,bool lit,int seed){
    V stone=lit?V(.443,.332,.209):V(.86,.74,.62),bronze=lit?V(.22,.114,.029):V(.54,.337,.158);
    s.solidBox(base-V(.344,0,.344),base+V(.344,.16,.344),stone*.94);
    s.lathe(base,{{.16,.346},{.21,.337},{.25,.261},{.281,.232},{.32,.27},{.38,.217},{1.4,.176},{1.43,.22},{1.48,.23},{1.52,.264},{1.57,.271},{1.62,.23},{1.67,.215},{1.67,.01}},stone,lit?.11f:.18f,64,.074f);
    s.lathe(base,{{1.64,.18},{1.69,.24},{1.72,.263},{1.75,.207},{1.832,.112},{1.958,.099},{2.01,.212},{2.03,.243},{2.08,.322},{2.133,.401},{2.286,.474},{2.294,.494},{2.338,.493},{2.351,.431},{2.274,.378},{2.22,0}},bronze,.55f,72,.047f);
    for(int j=0;j<20;j++){
        float a=j*PI/10;
        V p=V(cosf(a),0,sinf(a));
        s.lathe(base+p*.37f,{{2.103,.029},{2.14,.075},{2.218,.085},{2.286,.063}},bronze,.72f,9);
    }
    if(!lit)return;
    auto &f=s.f;
    // Each gas jet has a light-emitting core and curls with rising hot air.
    V center=base+V(0,2.348,0),p=f.project(center);
    if(p.z<.5f||p.x<-f.w*.25f||p.x>f.w*1.25f)return;
    float scale=f.focal/p.z;
    float sec=s.seconds;
    float level=.85f+.093f*sin(13*sec+seed)+.057f*sin(17*sec+2*seed);
    f.glow(p.x,p.y-.112f*scale,1.85f*scale,1.85f*scale,{1,.424,.135},level*.318f);
    f.glow(p.x,p.y-.12f*scale,.76f*scale,.76f*scale,{1,.49,.13},level*.89f);
    for(int i=0;i<140;i++){
        float r=.28f*sqrtf(hash1(i+seed)),a=2*PI*hash1(i*9+seed*13),speed=1.7f+.73f*hash1(i*17);
        float life=s.seconds*speed+hash1(i+499);
        life-=floorf(life);
        float size=1-life;
        V v=center+V(r*cosf(a)*size+.23f*life+.111f*life*sinf(11*sec-life*7+seed),
           life*level*(.57f+hash1(i+6)*.58f)*(1-1.26f*r),r*sinf(a));
        auto q=f.project(v);
        float b=scale*(.034f+.079f*size);
        auto col=mix(V(1,.89,.36),V(1,.233,.012),life);
        f.glow(q.x,q.y,b,b*2.31,col,.51f*size);
    }
}
inline void ages(Set& s,bool night){
    auto &f=s.f;float p=s.path;
    if(!night){
        // A quick track beside the pool, turning back to the tower.
        V pos(12.f-15.62f*p,1.78f+3.40f*smooth(.074f,.79f,p),-4.85f+5.71f*p);
        f.camera(pos,V(2.18f-5.91f*p,11.76f-.3f*p,40),67);
        s.backdrop(9,69,32.55f,43,0,.839f);
        reflections::surface(f,s.seconds,9,69,43,.839f,.83f);
        s.glitter(40,3,34,47,1762);
        s.solidBox({-31,-.11,42.41},{30,.17,43.04},{.862,.741,.606});
        s.solidBox({-32,-.22,2.47},{32,.221,4},{.813,.702,.554});
        s.solidBox({-32,.22,2.43},{32,.32,4.02},{.971,.849,.702});
        for(int i=0;i<7;i++)torch(s,{-20+6.76*i,.32,3.32},false,i+41);
        f.glow(f.w*(.72f+.31f*p),f.h*.014f,f.w*.35f,f.h*.68f,s.ivory,.092f);
    }else{
        V pos(-13.62f+14.2f*p,1.95f+2.46f*p,-2.95f+5.13f*p);
        f.camera(pos,V(-.91f+6.48f*p,10.95f,42),70);
        s.backdrop(18,71,31.41f,44,0,.79f);
        reflections::surface(f,s.seconds,18,71,44,.79f,.67f);
        s.glitter(41,-4,35,43,1753,true);
        s.solidBox({-26,-.15,3.6},{18,.18,4.77},{.36,.244,.166});
        s.solidBox({-26,.18,3.51},{18,.27,4.8},{.61,.446,.297});
        for(int i=0;i<7;i++)torch(s,{-22.41+6.25*i,.27,4.18},true,i+21);
        for(int j=0;j<120;j++){
            float a=hash1(5*j)+s.seconds*.25f;a-=floorf(a);
            V pos{-12.81f+14.1f*hash1(5*j+1)+2.33f*a,.283f+5*a,39.8f+2.16f*hash1(5*j+2)};
            s.point(pos,1.1f+1.84f*a,{.95,.67,.49},.079f*sinf(PI*a),1.8f);
        }
        V globe=f.project({-5.82,5.8,43});
        f.glow(globe.x,globe.y,f.w*.124f,f.w*.079f,{1,.332,.087},.215f+.075f*sinf(s.seconds*1.74f));
    }
}
inline void tower(Set& s){
    auto& f=s.f;float t=s.path;
    V pos{-10.43f+13.4f*t,2.43f+9.4f*t,-1+5.58f*t};
    V aim{-3.0f-3.33f*t,12.85f+4.144f*t,41};
    f.camera(pos,aim,71);
    s.backdrop(8,71,34.46f,47);
    for(int j=0;j<1034;j++){
        float v=.041f+hash1(j)*.665f;
        float u=.383f+(hash1(j+1241)-.5f)*(.013f+.24f*v);
        auto col=maps[8].m[0].read(u,v);
        if(col.x<110||col.x<col.z)continue;
        V world{(u-.5f)*71,34.46f-v*39.94f,46.9};
        float a=smooth(.901,1,sinf(hash1(j+53)*17+s.seconds*(3+hash1(315+j)*3.9)));
        auto p=f.project(world);
        float rad=.0022f*f.w*(.762f+hash1(j+71));
        if(a>0){
            f.glow(p.x,p.y,rad,rad,{1,.954,.799},a);
            f.glow(p.x,p.y,rad*3.92f,rad*.26f,{1,.978,.895},a*.62f);
            f.glow(p.x,p.y,rad*.236f,rad*2.54f,s.amber,a*.728f);
        }
    }
    for(int j=0;j<3;j++){
        float angle=-.88f+.39f*j+.331f*sinf(1.84f*t+.76f*j);
        for(int n=0;n<392;n++){
            float v=float(n)/392;
            V p=f.project({18.7f+angle*22*v,12.6f+24*v,46.89});
            float r=(.005f+.039f*v)*f.w;
            f.glow(p.x,p.y,r,2.773f*f.h/720,j==0?V(.93,.71,.4):V(.96,.94,1),.147f*(1-v));
        }
    }
}
}
