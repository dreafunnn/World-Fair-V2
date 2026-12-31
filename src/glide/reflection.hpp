#pragma once
// The reflected ray hits the opposite wall of the court. Filter at the
// footprint of one pixel on the water and move two trains of small waves
// in different directions. Only the water is displaced.
namespace reflections {
struct Slopes {
    V m[256][256];
    Slopes(){
        for(int y=0;y<256;y++)for(int x=0;x<256;x++){
            V sum{};
            for(int j=0;j<42;j++){
                float a=hash1(71*j+2)*PI*2;
                float k=2.2f+36.f*hash1(81*j+125)*hash1(91*j+378);
                float u=roundf(k*std::cos(a)),v=roundf(k*std::sin(a));
                float f=sinf(2*PI*((x*u+y*v)/256+hash1(j+28)));
                sum=sum+V(u,v,f*f*k)*(f/(k+.04f)*.216f);
            }
            m[y][x]=sum;
        }
    }
    inline V read(float x,float y)const{
        int a=(int)floorf(x),b=(int)floorf(y);float dx=x-a,dy=y-b;
        a&=255;b&=255;
        int c=(a+1)&255,d=(b+1)&255;
        return mix(mix(m[b][a],m[b][c],dx),mix(m[d][a],m[d][c],dx),dy);
    }
};
inline void surface(Film& f,float sec,int plate,float width,float far,float waterLine,float scale=1){
    static const Slopes ripple;
    float texHeight=width*.5625f;
    float y0=f.origin.y;bool dark=plate==18;
    V color=dark?V(22,21,21):plate==5?V(39,48,39):V(47,72,68);
    for(int j=0;j<f.h;j++){
        V ray=f.front+f.up*((f.h*.5f-j-.5f)/f.focal);
        if(ray.y>=-.00001f)continue;
        float z=-y0/ray.y;
        if(z>far+12.f)continue;
        V base=f.origin+ray*z;
        V step=f.right*(z/f.focal);
        float fine=1-smooth(9,32,z);
        float sr=.83f-.43f*sat(-ray.y);
        
        for(int i=0;i<f.w;i++){
            int k=j*f.w+i;
            if(f.depth[k]>1/z)continue;
            V p=base+step*(i+.5f-.5f*f.w);
            if(p.z>far+.1f||p.z<f.origin.z-.3f)continue;
            V n=ripple.read(30*p.x+sec*8,62*p.z+sec*10.3f);
            V b=ripple.read(57*p.x+sec*4.8f,125*p.z-sec*11.f);
            n=n+b*(.51f+.23f*fine);
            float q=(far-p.z)/max(.44f,p.z-f.origin.z);
            float nx=(.005f+.012f*fine)*n.x,ny=(.014f+.028f*fine)*n.y;
            float u=.5f+(p.x+(p.x-f.origin.x)*q+nx*(far-p.z)*scale)/width;
            float v=waterLine-(y0*q+ny*(far-p.z)*scale)/texHeight;
            if(u<0)u=fabsf(u);
            if(u>1)u=2-u;
            if(v>waterLine)v=2*waterLine-v;
            auto picture=maps[plate].m[1].read(u,v);
            float glint=std::max(0.f,n.y*1.06f+n.x*.8f-1.58f);
            V c=mix(color,picture,sr)*V(.85f,.88f,.855f)+V(1,.888,.60)*((dark?16.f:39.f)*glint*glint);
            if(dark)c=c*V(1,.93,.91);
            float a=smooth(0,1.05f,far-p.z)*smooth(.0,.025,-ray.y);
            c=mix(maps[plate].m[1].read(u,waterLine)*.86f,c,a);
            putRGB(&f.rgb[k*3],c);
            f.depth[k]=1/z;
        }
    }
}
}

