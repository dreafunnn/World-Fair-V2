#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

// Canal model: a period, magnetically towed miniature, without engine exhaust.
// Geometry is in the coordinate system of view 12. Z follows the open lane
// toward the paired gates, while Y measures height above the waterline.
namespace canal_model {
using Byte = unsigned char;
struct P { float x,y,z; };
struct Tint {
    float r,g,b;
    Tint operator*(float s) const {return {r*s,g*s,b*s};}
    Tint operator+(Tint c) const {return {r+c.r,g+c.g,b+c.b};}
};
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float sqr(float x){return x*x;}
inline float fall(float x){x=sat(x);return x*x*(3-2*x);}
inline float edge(P a,P b,float x,float y){return (x-a.x)*(b.y-a.y)-(y-a.y)*(b.x-a.x);}
struct Sample { float depth=1.e9f;Tint c={0,0,0}; };
constexpr int aa=3;
constexpr float tau=6.28318531f;
template<typename Map> struct Ship {
    Map project;
    int ox=0,oy=0,nx=0,ny=0;
    float advance=0;
    float flat=1;
    std::vector<Sample> buffer;
    P locate(float x,float y,float z)const{
        // Perspective fit from the channel edges and their common vanishing point.
        float d=z+advance-.355f*y;
        float k=1/(1+.00089f*d);
        auto s=project(std::clamp((831.f+(162.f+x)*k)/1672.f,.001f,.999f),
                       std::clamp((350.f+(500.f-.94f*y)*k)/941.f,.001f,.999f));
        return {s.x,s.y,d};
    }
    P screen(P p)const{
        P q=locate(p.x,p.y*flat,p.z);
        return {(q.x-ox)*aa,(q.y-oy)*aa,q.z};
    }
    void tri(P a,P b,P c,Tint color){
        a=screen(a);b=screen(b);c=screen(c);
        float div=edge(a,b,c.x,c.y);
        if(std::fabs(div)<.0001f)return;
        int x0=std::max(0,(int)std::floor(std::min({a.x,b.x,c.x})));
        int x1=std::min(nx-1,(int)std::max({a.x,b.x,c.x}));
        int y0=std::max(0,(int)std::floor(std::min({a.y,b.y,c.y})));
        int y1=std::min(ny-1,(int)std::max({a.y,b.y,c.y}));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float u=edge(b,c,x+.5f,y+.5f)/div, v=edge(c,a,x+.5f,y+.5f)/div;
            if(u<-.001f||v<-.001f||u+v>1.001f)continue;
            auto &s=buffer[y*nx+x];
            float d=c.z+u*(a.z-c.z)+v*(b.z-c.z);
            if(d<s.depth)s={d,color};
        }
    }
    void quad(P a,P b,P c,P d,Tint col){tri(a,b,c,col);tri(c,d,a,col);}
    void wire(P a,P b,float thickness,Tint col){
        P sa=screen(a),sb=screen(b);
        float dx=sb.x-sa.x,dy=sb.y-sa.y;
        float length=std::sqrt(dx*dx+dy*dy);
        if(length<.15f)return;
        float size=thickness*.54f,u=dy/length*size,v=dx/length*size;
        auto corner=[&](P p,float q){return P{p.x+q*u,p.y+q*v,p.z};};
        quad(corner(a,-1),corner(a,1),corner(b,1),corner(b,-1),col);
    }
    void cabin(float x,float y,float z,float w,float h,float len,Tint col,Tint roof){
        P a={x-w,y,z-len},b={x+w,y,z-len},c={x+w,y,z+len},d={x-w,y,z+len};
        P A={a.x,y+h,a.z},B={b.x,y+h,b.z},C={c.x,y+h,c.z},D={d.x,y+h,d.z};
        quad(a,b,B,A,col*.64f);quad(a,d,D,A,col*.87f);quad(b,c,C,B,col*.47f);
        quad(c,d,D,C,col*.75f);quad(A,B,C,D,roof);
    }
    void cylinder(float x,float y,float z,float r,float h,Tint base,Tint top){
        for(int j=0;j<20;j++){
            float a=j*tau/20,b=(j+1)*tau/20;
            P A{x+r*std::cos(a),y,z+r*std::sin(a)},B{x+r*std::cos(b),y,z+r*std::sin(b)};
            P C{B.x,y+h,B.z},D{A.x,y+h,A.z};
            float l=.59f+.52f*std::max(0.f,-std::cos(a)*.82f+std::sin(a)*.57f);
            quad(A,B,C,D,base*l);tri(C,D,{x,y+h,z},top);
        }
    }
    void build(){
        Tint ivory{239,222,183},wood{189,145,98},rail{214,192,155},iron{37,35,31},dark{14,19,20};
        constexpr int steps=44;
        auto width=[](float u){
            // Elliptical fantail, parallel midbody, narrow, raked bow.
            return 24.5f*std::sqrt(std::max(0.f,1-std::pow(std::max(0.f,1-u/.31f),2.f)))
                *(1-.987f*std::pow(std::max(0.f,(u-.617f)/.383f),1.67f));
        };
        for(int side:{-1,1}){
            auto point=[&](int i,float level,float scale){
                float u=(float)i/steps;
                return P{side*width(u)*scale,level+std::max(0.f,level/16.f)*(4*std::pow(u,7.f)+2*std::pow(1-u,8.f)),(2*u-1)*130*(.958f+.042f*level/16.f)};
            };
            for(int i=0;i<steps;i++){
                auto layer=[&](float y,float y2,float w,float w2,Tint color){
                    quad(point(i,y,w),point(i+1,y,w),point(i+1,y2,w2),point(i,y2,w2),color);
                };
                float shade=side<0?.91f:.60f;
                layer(0,1.55f,.91f,.933f,{75,40,28});
                layer(1.55f,15,.933f,1,Tint{32,40,42}*shade);
                layer(15,16,1,1,rail*.85f);
                quad(point(i,16,0),point(i,16,1),point(i+1,16,1),point(i+1,16,0),wood*(.90f+.056f*(i%2)));
                wire(point(i,18.6f,1),point(i+1,18.6f,1),.82f,rail);
                if(i%2==0)wire(point(i,16,1),point(i,18.6f,1),.69f,iron);
            }
        }
        // Cargo hatches, ventilators, teak wheelhouse, and little lifeboats.
        for(float z:{-89.f,-48.f,62.f,86.f}){
            cabin(0,16.3f,z,11,3.7f,9.5f,iron,wood*1.09f);
            for(int j=-1;j<=1;j++)wire({-10,20.14f,z+j*5},{10,20.14f,z+j*5},.76f,{104,76,52});
        }
        cabin(0,16,3,17,9,35,ivory,wood);
        cabin(0,25,6,17.75f,1.4f,33,ivory,ivory);
        cabin(0,26.4f,7,11.5f,8,21,ivory,wood);
        cabin(0,34.4f,21,18,6,10,ivory,ivory);
        cabin(0,40.4f,21,19,1,11,ivory,ivory);
        for(int j=-3;j<=3;j++){
            cabin(4.f*j,19,-32.22f,1.08f,2.5f,.26f,iron,dark);
            cabin(3.f*j,29,-14.25f,1.05f,3,.25f,iron,dark);
            cabin(4.f*j,36,10.7f,1.45f,2.65f,.3f,dark,iron);
        }
        for(int i:{-1,1}){
            cylinder(i*7.f,26,-20,1.75f,8,rail,ivory);
            for(float z:{-14.f,11.f}){
                float x=i*19.f;
                for(float dz:{-7.4f,7.4f})
                    wire({x,19,z+dz},{x+2*i,31,z+dz},1.1f,iron);
                for(int j=0;j<16;j++){
                    float a=tau*j/16,b=tau*(j+1)/16;
                    P A{x+3.7f*std::cos(a),30,z+10*std::sin(a)},B{x+3.7f*std::cos(b),30,z+10*std::sin(b)};
                    tri(A,B,{x,31,z},ivory*.94f);tri(A,B,{x,24,z},rail*.72f);
                }
            }
        }
        // Single funnel with a muted red band and a narrow black cap.
        cylinder(0,34.4f,-3,6.2f,12,{59,57,51},iron);
        cylinder(0,46.4f,-3,6.25f,5.8f,{173,66,36},iron);
        cylinder(0,52.2f,-3,6.6f,4.1f,iron,{75,70,58});
        cylinder(0,56.3f,-3,5.35f,.16f,dark,{9,10,10});
        for(float z:{-69.f,75.f}){
            float high=z>0?79.f:72.f;
            cylinder(0,16.4f,z,1.43f,25,wood*.76f,iron);
            cylinder(0,41.4f,z,.92f,high-41.4f,wood*.76f,ivory);
            wire({-10,high-10,z},{10,high-10,z},1.53f,iron);
            for(int sign:{-1,1}){
                wire({0,high,z},{sign*19.f,18,z-12},.65f,iron);
                wire({0,high,z},{0,19,z+sign*43.f},.65f,iron);
                wire({0,36,z},{sign*17.f,20,z+12},1.04f,wood*.63f);
            }
        }
        wire({0,72,-69},{0,79,75},.65f,iron);
        // Small hardware in the afternoon sun. Vent caps, steering gear and bollards.
        for(int side:{-1,1}){
            cylinder(14.f*side,16.8f,-90,1.2f,2.7f,iron,rail);
            cylinder(11.f*side,18,95,1.45f,3.f,iron,rail);
            cylinder(8.3f*side,41.4f,24,1.15f,2.f,rail,ivory);
            cylinder(7.f*side,34.5f,4,1.4f,4.f,wood,ivory);
            for(int n=0;n<4;n++){
                float a=side*18.9f;
                wire({a,30.8f,-21.f+n*4.f},{a,30.8f,-19.f+n*4.f},.66f,wood);
            }
        }
        cabin(0,19.1f,-111,8,4,5,ivory,wood);
        wire({0,19,-126},{0,36,-132},1.3f,iron);
        tri({0,36,-132},{0,30,-132},{-8,30,-140},{166,55,36});
    }
    void render(Byte* rgb,int w,int h,float t) {
        advance=5+1080*t*(1.18f-.18f*t);
        P root=locate(0,0,0),left=locate(-66,0,-145),right=locate(71,0,-145);
        P above=locate(0,90,130),below=locate(0,-90,-131);
        auto limit=[](int n,int hi){return std::clamp(n,0,hi);};
        int x0=limit(int(left.x)-10,w),x1=limit(int(right.x)+12,w);
        int y0=limit(int(above.y)-10,h),y1=limit(int(below.y)+55,h);
        if(x1<=x0||y1<=y0)return;
        ox=x0;oy=y0;nx=(x1-x0)*aa;ny=(y1-y0)*aa;
        buffer.resize(nx*ny);
        auto set=[](Byte* p,Tint v){
            p[0]=Byte(std::clamp(v.r+.5f,0.f,255.f));
            p[1]=Byte(std::clamp(v.g+.5f,0.f,255.f));
            p[2]=Byte(std::clamp(v.b+.5f,0.f,255.f));
        };
        flat=-.77f;build();
        P corner=locate(1,0,0),far=locate(0,0,1);
        float dx=corner.x-root.x,dy=corner.y-root.y,ex=far.x-root.x,ey=far.y-root.y;
        float det=dx*ey-dy*ex;
        if(std::fabs(det)<.00001f)return;
        float invK=.00089f/(1+.00089f*advance);
        for(int j=y0;j<y1;j++)for(int i=x0;i<x1;i++){
            Byte* p=rgb+3*(j*w+i);
            Tint water{float(p[0]),float(p[1]),float(p[2])};
            float u=i+.5f-root.x,v=j+.5f-root.y;
            float x=(u*ey-v*ex)/det,z=(v*dx-u*dy)/det;
            float denom=1-invK*z;x/=denom;z/=denom;
            if(std::fabs(x)>49||z>155)continue;
            float radius=std::sqrt(sqr((x-4)/31)+sqr((z+8)/147));
            float shade=fall((1.38f-radius)*2.67f)*.53f;
            water=water*(1-shade);
            // Small reflection broken up by short transverse ripples.
            float streak=std::sin(.756f*j+13*t)+.48f*std::sin(.452f*j+.153f*i-28*t);
            int rx=(i-ox)*aa+int(aa*streak*1.27f);
            int ry=(j-oy)*aa+int(aa*std::sin(.52f*j-.11f*i+7*t));
            if(rx>=4&&rx<nx-5&&ry>=3&&ry<ny-4){
                // Disturbed water integrates highlights across the local wave slope.
                Tint reflection{0,0,0};int count=0;
                for(int v=-2;v<4;v+=2)for(int u=-4;u<6;u+=2){
                    auto &s=buffer[(ry+v)*nx+rx+u];
                    if(s.depth<1.e8f){reflection=reflection+s.c;count++;}
                }
                float ratio=(.73f+streak*.045f)/15;
                water=water*(1-ratio*count)+(reflection*.23f+Tint{2,6,7}*count)*ratio;
            }
            // Low-amplitude stern wake inside a narrow, placid model lock.
            float tail=-z-93, dist=std::fabs(x), time=7*t;
            float bend=std::sin(.17f*z+2*time)*1.22f;
            float foam=fall(tail/23)*fall(1-tail/285)*fall((47-dist)/9);
            float edgeWake=std::exp(-sqr((dist-17-tail*.115f-bend)/2.4f));
            float swash=std::sin(z*.44f+.10f*dist-time*4);
            float turbulence=std::exp(-sqr(x/(10+std::max(0.f,tail)*.073f)));
            float wake=foam*(.23f*edgeWake+.147f*turbulence)*(.78f+.22f*swash);
            float bow=std::exp(-sqr((dist-24.8f*fall((130-z)/88)-3)/2.5f))*fall((130-z)/13)*fall((z+93)/140);
            wake+=bow*(.15f+.045f*std::cos(.31f*z-8*time));
            water=water*(1-wake)+Tint{197,211,194}*wake;
            set(p,water);
        }
        std::fill(buffer.begin(),buffer.end(),Sample{});
        flat=1;build();
        for(int j=y0;j<y1;j++)for(int i=x0;i<x1;i++){
            Byte *p=rgb+3*(j*w+i);
            Tint color{0,0,0};
            int count=0;
            for(int a=0;a<aa;a++)for(int b=0;b<aa;b++){
                auto &s=buffer[((j-y0)*aa+a)*nx+(i-x0)*aa+b];
                if(s.depth<1.e8f){color=color+s.c;++count;}
            }
            if(count){
                Tint bg{float(p[0]),float(p[1]),float(p[2])};
                // Keep near-black shadows warm in the ambient daylight of the exhibit.
                float ambient=.965f+.037f*std::sin(1.81f*j+.69f*i);
                set(p,(color*ambient+Tint{5,4,3}*count+bg*(aa*aa-count))*(1.f/(aa*aa)));
            }
        }
    }
};
} // namespace canal_model

template<class Map> inline void steamer(unsigned char* rgb,int w,int h,float t,Map project){
    if(!rgb||w<1||h<1)return;
    canal_model::Ship<Map> boat{project,0,0,0,0,0,1,{}};
    boat.render(rgb,w,h,std::clamp(t,0.f,1.f));
}
