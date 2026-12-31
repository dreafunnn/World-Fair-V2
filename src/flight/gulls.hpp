#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

// A small orthographic bird in local axes: starboard, up, forward.
// Rasterize only its projected rectangle, with depth testing even at a steep bank.
namespace fair_gull {
struct V {
    float x,y,z;
    V operator+(V v) const {return {x+v.x,y+v.y,z+v.z};}
    V operator-(V v) const {return {x-v.x,y-v.y,z-v.z};}
    V operator*(float k) const {return {x*k,y*k,z*k};}
};
inline float smooth(float lo,float hi,float t) {
    t=std::clamp((t-lo)/(hi-lo),0.f,1.f);
    return t*t*(3-2*t);
}
inline V mix(V a,V b,float t) {return a+(b-a)*t;}
struct Vertex {V p,paint;};
struct Face {Vertex a,b,c;};
struct Sample {float z=1.e10f; std::uint32_t rgb=0;};

struct Bird {
    float x,y,span,light,sy,cy,sp,cp,sb,cb;
    std::vector<Face> faces;
    Bird(float x0,float y0,float size,float bank,float phase,float backlight,int dir):
        x(x0),y(y0),span(size),light(std::clamp(backlight,0.f,1.f)) {
        const float yaw=(dir<0?-1:1)*(.68f+.052f*std::sin(phase*.179f));
        const float pitch=.34f+.038f*std::cos(phase*.107f);
        sy=std::sin(yaw); cy=std::cos(yaw);
        sp=std::sin(pitch); cp=std::cos(pitch);
        // Cancel the foreshortened wing's apparent tilt before applying the roll.
        float roll=bank-std::atan2(sy*sp,cp)+.041f*std::sin(phase*.203f);
        sb=std::sin(roll); cb=std::cos(roll);
        faces.reserve(1024);
    }
    V project(V p) const {
        float u=p.x*cb+p.y*sb, v=p.y*cb-p.x*sb, d=p.z*cy-u*sy;
        return {x+span*(u*cy+p.z*sy),y-span*(v*cp+d*sp),d*cp-v*sp};
    }
    void quad(Vertex a,Vertex b,Vertex c,Vertex d){
        faces.push_back({a,b,c});faces.push_back({a,c,d});
    }
    // Wing sections run from the shoulder through a shallow elbow bend and a
    // raised wrist into swept, independently lagging primary feathers.
    void wing(int side,float t,float power) {
        constexpr int n=32;
        constexpr float chord[]={0,.08f,.32f,.69f,.91f,1};
        Vertex prev[6],curr[6];
        float s=.018f,h=.013f;
        for(int i=0;i<=n;++i){
            float u=i/float(n),q=(i-.5f)/n;
            float elbow=smooth(.06f,.36f,q), wrist=smooth(.41f,.68f,q);
            float hand=smooth(.55f,1.f,q);
            float sweep=.135f+.18f*elbow-.46f*wrist-.19f*hand;
            float beat=std::sin(t-.21f*elbow-.69f*wrist-.33f*hand);
            float angle=sweep+power*((.31f+.24f*wrist)*beat+.04f*std::sin(2*t))
                      +side*.025f*std::sin(t*.34f + q);
            if(i>0){s+=(.482f/n)*std::cos(angle); h+=(.482f/n)*std::sin(angle);}
            float u2=u*u,u4=u2*u2;
            float edge=.063f-.016f*smooth(0,.23f,u)+.038f*smooth(.2f,.55f,u)-.158f*u2*u;
            float length=(.111f+.022f*smooth(.22f,.57f,u))*(1-u4);
            float vane=std::sin(3.141593f*(u*12.f));
            float feather=vane*vane*smooth(.57f,.88f,u);
            float facing=std::cos(angle)*(sb*sy*cp+cb*sp)-
                         std::sin(angle)*side*(sy*cb*cp-sb*sp);
            // The camera can see the cool underside as a wing rolls away.
            float top=smooth(-.065f,.065f,facing);
            float shadow=.97f+.04f*std::cos(angle*2)+.018f*side*std::sin(angle);
            for(int j=0;j<6;++j){
                float f=chord[j];
                float z=edge-length*f + .006f*feather*f*f;
                float camber=.009f*(1-u4)*(4*f*(1-f));
                float twist=.012f*power*std::cos(t-.8f*u)*(f-.37f)*u;
                V pos=project({side*s,h+camber+twist,z});
                float border=smooth(.65f,.97f,f)+.28f*(1-smooth(0,.2f,f));
                V upper=mix({213,213,203},{254,249,231},border);
                V lower=mix({125,138,149},{181,185,183},border);
                V col=mix(lower,upper,top)*shadow;
                float primaries=smooth(.697f+.106f*f,.794f+.107f*f,u);
                col=mix(col,mix({48,55,62},{80,83,86},top),primaries);
                col=col*(1.f-.15f*feather*f);
                if(i==n-1 && j>=3)col=mix(col,{222,221,210},.46f);
                curr[j]={pos,col};
                if(i && j)quad(prev[j-1],curr[j-1],curr[j],prev[j]);
            }
            std::copy_n(curr,6,prev);
        }
    }
    // Cross sections of the folded tail, body, neck, head, and hooked bill.
    void body(float t,float power) {
        struct Ring {float z, h, width, height; V color;};
        const V tail={237,233,217},grey={189,190,183},white={252,247,232},bill={222,158,65};
        Ring rings[]={
            {-.180f,.004f,.050f,.001f,tail},{-.163f,.004f,.046f,.004f,tail},
            {-.108f,.001f,.029f,.007f,tail},{-.079f,.001f,.024f,.016f,grey},
            {-.033f,.002f,.035f,.030f,grey},{ .024f,.000f,.037f,.036f,grey},
            {.069f,.000f,.029f,.031f,white},{.095f,.007f,.020f,.020f,white},
            {.112f,.015f,.022f,.023f,white},{.133f,.016f,.022f,.022f,white},
            {.146f,.013f,.015f,.014f,white},{.148f,.012f,.009f,.008f,bill},
            {.173f,.012f,.006f,.005f,bill},{.183f,.009f,.001f,.002f,bill}};
        Vertex prev[12],curr[12];
        for(int i=0;i<14;++i){
            Ring r=rings[i];
            float adjust=.006f*power*std::cos(t-.9f)*smooth(.07f,.16f,-r.z)
                         +.006f*smooth(.067f,.12f,r.z);
            for(int j=0;j<12;++j){
                float a=j*(6.28318530718f/12),sn=std::sin(a),cs=std::cos(a);
                float dz=i==0?.008f*cs*cs:0;
                V p=project({r.width*sn,r.h+r.height*cs+adjust,r.z+dz});
                V col=r.color;
                if(i==4||i==5)col=mix(white,col,smooth(-.1f,.75f,cs));
                float diffuse=.695f+.305f*std::clamp((cs*cb-sn*sb)-.21f*sn,-.6f,1.f);
                col=mix({85,101,120},col*diffuse,.94f);
                if(i==9 && (j==2||j==10))col={52,55,59};
                curr[j]={p,col};
            }
            if(i)for(int j=0;j<12;++j) {
                int k=(j+1)%12;
                quad(prev[j],curr[j],curr[k],prev[k]);
            }
            std::copy_n(curr,12,prev);
        }
    }

    void render(unsigned char* dst,int w,int h) const {
        float left=x,right=x,top=y,bottom=y;
        for(const auto& f:faces)for(V a:{f.a.p,f.b.p,f.c.p}){
            left=std::min(left,a.x); right=std::max(right,a.x);
            top=std::min(top,a.y); bottom=std::max(bottom,a.y);
        }
        int x0=std::max(0,int(std::floor(left))), x1=std::min(w,int(std::ceil(right)));
        int y0=std::max(0,int(std::floor(top))), y1=std::min(h,int(std::ceil(bottom)));
        if(x0>=x1 || y0>=y1)return;
        int aa=span<56?6:(span<175?4:(span<470?3:2));
        int nx=(x1-x0)*aa,ny=(y1-y0)*aa;
        std::vector<Sample> samples(std::size_t(nx)*ny);
        auto local=[&](V a){return V{(a.x-x0)*aa-.5f,(a.y-y0)*aa-.5f,a.z};};
        for(const Face &f:faces){
            V a=local(f.a.p), b=local(f.b.p), c=local(f.c.p);
            V ab=b-a,ac=c-a;
            float det=ab.x*ac.y-ab.y*ac.x;
            if(std::abs(det)<1.e-6f)continue;
            float inv=1/det;
            int l=std::max(0,int(std::ceil(std::min({a.x,b.x,c.x}))));
            int r=std::min(nx-1,int(std::floor(std::max({a.x,b.x,c.x}))));
            int lo=std::max(0,int(std::ceil(std::min({a.y,b.y,c.y}))));
            int hi=std::min(ny-1,int(std::floor(std::max({a.y,b.y,c.y}))));
            for(int j=lo;j<=hi;++j)for(int i=l;i<=r;++i){
                float u=((i-a.x)*ac.y-(j-a.y)*ac.x)*inv;
                float v=((j-a.y)*ab.x-(i-a.x)*ab.y)*inv;
                if(u<-.00001f||v<-.00001f||u+v>1.00001f)continue;
                auto &hit=samples[std::size_t(j)*nx+i];
                float depth=a.z+u*ab.z+v*ac.z;
                if(depth>=hit.z)continue;
                hit.z=depth;
                V col=f.a.paint*(1-u-v)+f.b.paint*u+f.c.paint*v;
                col=mix(col,{43,47,53},light);
                hit.rgb=(std::uint32_t(std::min(col.x,255.f))<<16)
                       |(std::uint32_t(std::min(col.y,255.f))<<8)
                       |std::uint32_t(std::min(col.z,255.f));
            }
        }
        for(int j=y0;j<y1;++j)for(int i=x0;i<x1;++i){
            int covered=0,red=0,green=0,blue=0;
            for(int syi=0;syi<aa;++syi){
                auto row=samples.data()+std::size_t((j-y0)*aa+syi)*nx+(i-x0)*aa;
                for(int s=0;s<aa;++s){
                    auto pixel=row[s].rgb;
                    if(pixel){
                        ++covered; red+=pixel>>16; green+=(pixel>>8)&255; blue+=pixel&255;
                    }
                }
            }
            if(!covered)continue;
            unsigned char* rgb=dst+3*(std::size_t(j)*w+i);
            // A slight veil of atmosphere unifies the bird with the distance.
            float alpha=.946f/(aa*aa),base=1-alpha*covered;
            rgb[0]=static_cast<unsigned char>(rgb[0]*base+alpha*red+.5f);
            rgb[1]=static_cast<unsigned char>(rgb[1]*base+alpha*green+.5f);
            rgb[2]=static_cast<unsigned char>(rgb[2]*base+alpha*blue+.5f);
        }
    }
};
} // namespace fair_gull

// RGB24 top-to-bottom. Positive bank lowers the right wing. Use unwrapped
// phase = initial offset + 2*pi*beatsPerSecond*time to interleave flight/glide.
inline void gull(unsigned char* rgb,int w,int h,float x,float y,float span,
                 float bank,float phase,float backlight,int dir){
    if(!rgb||w<1||h<1||!(span>0)||x+span<0||x-span>w||y+span<0||y-span>h)return;
    using namespace fair_gull;
    float power=fair_gull::smooth(-.39f,.61f,std::sin(phase*.183f+.85f));
    Bird bird(x,y+span*.007f*power*std::sin(phase-.35f),span,bank,phase,backlight,dir);
    bird.wing(-1,phase,power);bird.wing(1,phase,power);bird.body(phase,power);
    bird.render(rgb,w,h);
}
