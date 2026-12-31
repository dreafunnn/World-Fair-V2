#pragma once
#include "engine.hpp"
#include "../flight/gulls.hpp"
#include <thread>
struct Set {
    Film& f;
    float t,seconds;
    float path; // gently ease in and out without stopping at every edit
    Set(Film &film,float u,float dur):f(film),t(u),seconds(dur*u),path(.64f*u+.36f*smooth(0,1,u)){}
    V amber={1,.74,.36},ivory={1,.926,.81};
    void point(V p,float size,V col,float strength,float rx=1.f){
        V o=f.project(p);
        if(o.z<=.09f||o.x<0||o.x>=f.w||o.y<0||o.y>=f.h)return;
        if(f.depth[(int)o.y*f.w+(int)o.x]>(1.08f/o.z))return;
        float radius=max(.68f,size*f.focal/o.z);
        f.glow(o.x,o.y,radius*rx,radius,col,strength);
    }
    // Canvas across the far side of a set. Wrapped side wings remain outside
    // normal framing but allow the virtual lens to look past the inner court.
    void backdrop(int id,float width,float top,float depth,float v0=0,float v1=1,float u0=0,float u1=1){
        float height=width*.5625f*(v1-v0)/(u1-u0),bottom=top-height,a=width*.5f;
        f.rect(id,{-a,top,depth},{a,top,depth},{a,bottom,depth},{-a,bottom,depth},u0,v0,u1,v1);
        for(int i:{-1,1}){
            float x=a*i,ux=i>0?u1:u0;
            f.rect(id,{x,top,depth},{x*2,top,depth},{x*2,bottom,depth},{x,bottom,depth},ux,v0,ux-i*(u1-u0)*.50f,v1);
        }
        f.rect(id,{-a*2,top+height,depth},{a*2,top+height,depth},{a*2,top,depth},{-a*2,top,depth},0,u0+.009f,1,.001f);
    }
    void line(V a,V b,float r,V col){
        V q=unit(cross(a-f.origin,b-a))*r;
        f.rect(0,a-q,a+q,b+q,b-q,0,0,1,1,col);
    }
    void solidBox(V a,V b,V c){
        V p{a.x,a.y,b.z},q{b.x,a.y,a.z},r{a.x,b.y,a.z},l{a.x,b.y,b.z},m{b.x,b.y,a.z},n{b.x,a.y,b.z};
        auto side=[&](V a,V b,V d,V e,float k){f.rect(0,a,b,d,e,0,0,1,1,c*k);};
        side(r,m,q,a,.84);side(l,b,n,p,.77);side(r,l,p,a,.66);side(m,b,n,q,.89);side(r,m,b,l,1);side(p,n,q,a,.43);
    }
    void lathe(V pos,const std::vector<std::pair<float,float>>& profile,V color,float metal=0,int n=30,float flute=0){
        // Profile pairs are height then radius. Simulated warm bounce and broad metallic highlights.
        for(unsigned i=1;i<profile.size();i++){
            float a=profile[i-1].first,r=profile[i-1].second,b=profile[i].first,s=profile[i].second;
            if(fabsf(a-b)+fabsf(r-s)<.000001f)continue;
            float dig=r-s;
            auto at=[&](float angle,float y,float radius){
                float co=cosf(angle),si=sinf(angle);
                float grooves=1.f-flute*(.5f+.5f*cosf(16*angle));
                V point=pos+V(co*grooves*radius,y,si*grooves*radius);
                V N=unit(V((b-a)*co,dig,(b-a)*si)),L=unit(V(-.83,.63,-.43));
                float lam=sat(dot(L,N));
                float shine=powf(sat(dot(unit(L+unit(f.origin-point)),N)),27);
                float gain=(.55f+.59f*lam+.12f*N.y)*grooves*(.76f+.24f*sat((y+.025f)*6));
                V tint=color*gain+V(1,.80,.59)*(metal*shine);
                return P(point,0,0,tint);
            };
            auto pa=at(0,a,r),pb=at(0,b,s);
            for(int j=1;j<=n;j++){
                float q=2*PI*j/n;
                auto ca=at(q,a,r),cb=at(q,b,s);
                f.quad(0,pa,pb,cb,ca);pa=ca;pb=cb;
            }
        }
    }
    void rail(V origin,V right,float length,float h,bool lit=false){
        V bronze=lit?V(.28,.147,.067):V(.47,.294,.128);
        int steps=max(1,int(length/1.8f));
        for(int i=0;i<=steps;i++){
            auto pos=origin+right*(length*i/steps);
            lathe(pos,{{0,.084f},{.068f,.089f},{.11f,.054f},{.135f,.06f},{.18f,.042f},{h-.09f,.031f},{h-.07f,.069f},{h,.082f},{h+.05f,.062f},{h+.072f,.015f}},bronze,.59,14);
        }
        for(float height:{h,h-.47f}){
            float radius=height==h?.048f:.019f;
            V y{0,height,0};
            for(int i=0;i<16;i++){
                auto pt=[&](int j){float a=PI*j/8;return origin+y+(V(0,sinf(a),0)+cross({0,1,0},right)*cosf(a))*radius;};
                V a=pt(i),b=pt(i+1);
                V c=bronze*(.81f+.42f*sinf(PI*i/8))+amber*(i==6?.57f:0.f);
                f.rect(0,a,b,b+right*length,a+right*length,0,0,1,1,c);
            }
        }
    }
    void reeds(V base,float height,int seed,int count){
        auto h=[&](int i){return hash1(i+seed*1759);};
        for(int j=0;j<count;j++){
            int i=j*13;float a=2*PI*h(i);V D=V(cosf(a),0,sinf(a));
            V off=base+D*(.5f*h(i+1)*height);
            float len=height*(.33f+.67f*h(i+2)),bend=.16f+.41f*h(i+3);
            V color=mix(V(.097,.137,.054),V(.38,.42,.147),h(i+4)*h(i+8));
            if(j%20==1)color={.42,.34,.15};
            auto leaf=[&](float u,float side){
                V p=off+D*(u*u*bend*len)+V(.028f*u*u*sinf(seconds*1.52f+off.z*3),len*u*(1-.241f*u*u),0);
                V l=cross({0,1,0},D)*(.019f*height*side*(1-u*u));
                V c=color*((.37f+.89f*u)*(1+side*.32f));
                if(j%11==3)c=c+amber*(.19f*u);
                return P(p+l,0,0,c);
            };
            for(int z=0;z<5;z++){
                float u=.2f*z;
                f.quad(0,leaf(u,-1),leaf(u,1),leaf(u+.2f,1),leaf(u+.2f,-1));
            }
        }
    }
    // Real ground surface, caustic glints follow space instead of screen points.
    void pool(int id,float far,float fullWidth,float u,float v,float span,float endv,float strength=.85f){
        float half=fullWidth*.5f;
        const int nx=198,ny=139;
        P prev[nx+1],row[nx+1];
        for(int j=0;j<=ny;j++){
            float q=float(j)/ny;
            float z=mix(far,-18,q);
            for(int i=0;i<=nx;i++){
                float x=-half+fullWidth*i/nx;
                float wave=sinf(.74f*x-4.26f*z+seconds*3.08f)+.78f*sinf(7.83f*z+.9f*x+seconds*4.13f);
                float dz=sinf(x*1.92f+z*3.9f+seconds*2.17f)+.42f*wave;
                float a=smooth(.0,.072,q)*strength;
                float uu=u+(x/fullWidth)*span;
                if(uu<0)uu=-uu;
                if(uu>1)uu=2-uu;
                float vv=mix(v,endv,q);
                float bright=1+a*.04f*wave;
                V tint={bright,bright,bright};
                row[i]=P({x,a*.014f*wave,z},uu+a*.0018f*dz,vv+a*.0045f*wave,tint);
                if(i>0&&j>0)f.quad(id,prev[i-1],prev[i],row[i],row[i-1]);
            }
            std::copy(row,row+nx+1,prev);
        }
    }
    void glitter(float z,float x,float spread,float deep,int count=600,bool dark=false){
        for(int j=0;j<count;j++){
            float u=hash1(3*j),v=hash1(3*j+1);
            float a=smooth(.72f,1,sinf(93*v+seconds*(2.1f+2.7f*u)));
            if(a==0)continue;
            point({x+spread*(u-.5f),.027f,z-deep*v},.011f+.016f*hash1(3*j+2),dark?amber:ivory,.45f*a,3.54f);
        }
    }
    void birds(int n,float x,float y,float scale,bool sunset=false){
        for(int i=0;i<n;i++){
            float q=t-.107f*i;
            float a=x+q*1.27f,b=y+.042f*sinf(3.9f*q+i*.47f)+.038f*i-.071f*q;
            float w=scale*(1-.1f*i)*(1+.61f*sinf(PI*q));
            gull(f.rgb.data(),f.w,f.h,a*f.w,b*f.h,f.w*w,.35f*sinf(q*4+i*.46f),7.7f*seconds+13*i,sunset?.29f:.35f,1);
        }
    }
};

