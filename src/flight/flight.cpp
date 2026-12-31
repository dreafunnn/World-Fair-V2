// A short camera ride at the Panama-Pacific International Exposition.
// Calibrated photo-texture meshes in a right-handed view (image Y points down).
// Rendered entirely locally. Calls FFmpeg only for texture unpacking and the master.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cassert>
#include <vector>
#include <array>
#include <algorithm>
#include <thread>
#include <atomic>
#include <string>
#include <fstream>
#include "gulls.hpp"
#include "steamer.hpp"
using std::vector;
using std::min;
using std::max;
using byte = unsigned char;
using Frame = vector<byte>;
static constexpr int sw=1672, sh=940, fps=24;
static int W=1920,H=1080;
constexpr float pi=3.14159265f,ratio=16.f/9.f;
static inline float clamp(float x) {return min(1.f,max(0.f,x));}
static inline float frac(float x) {return x-floorf(x);}
static inline float lerp(float a,float b,float x){return a+(b-a)*x;}
static inline float sq(float x) {return x*x;}
static inline float ease(float t){ t=clamp(t);return t*t*(3.f-2.f*t); }
static inline float ramp(float a,float b,float x){return ease((x-a)/(b-a));}
static inline float randf(int n){
    unsigned u=(unsigned)n*747796405u+2891336453u;
    u=((u>>((u>>28u)+4u))^u)*277803737u;
    return float((u>>22u)^u)*(1.f/4294967296.f);
}
struct Point {float x,y,z,u,v;};
struct Eye {
    float x=0,y=0,z=0, zoom=1,shiftX=0,shiftY=0,roll=0;
    float cs=1,sn=0;
    // Back-project the depth field into XYZ, change the camera position,
    // then project on a shifted film plane. Focal units are relative to frame size.
    Point project(float u, float v, float inv)const{
        float s=zoom/max(.035f,1-z*inv);
        float a=(u-.5f-x*inv)*s, b=(v-.5f-y*inv)*s;
        return {W*(.5f+shiftX+a*cs-b*sn/ratio),H*(.5f+shiftY+b*cs+a*sn*ratio),inv,u*sw-.5f,v*sh-.5f};
    }
};
static constexpr int order[]={0,1,2,3,4,9,10,11,12,13,14,15,16,17,5,6,7,18,8};
static constexpr int cuts[]={0,108,204,282,384,504,576,684,864,960,1080,1248,1368,1488,1596,1692,1776,1896,1992};
constexpr int shots=sizeof(order)/sizeof(int)-1, duration=cuts[shots];
static Eye travel(int k,float t,float sec){
    Eye e;
    float q=t*.57f+.43f*ease(t),s=sinf(t*pi);
    switch(k){
      case 1: { // footfalls give way to smooth lift
        float lift=ramp(.1f,.87f,t);
        e.z=.035f+.83f*(.37f*t+.63f*t*t);
        e.x=.028f*s; e.y=.06f*e.z-.044f*lift;
        e.zoom=1.035f+.165f*t*t;
        e.shiftX=-.014f*s; e.shiftY=.012f+.02f*s-.035f*t*t;
        e.roll=-.017f*s+.012f*sin(2*pi*t);
        e.shiftY+=.0028f*sinf(sec*10)*(1-lift); break;
      }
      case 2: // cross to the left of the fountain and aim at the portal
        e.z=.025f+.77f*t; e.x=-.101f*q; e.y=.118f*q;
        e.zoom=1.061f+.398f*sq(q);e.shiftX=.005f+.199f*sq(q);
        e.shiftY=-.015f-.062f*q;
        e.roll=.025f-.069f*s;break;
      case 3: // traverse the barrel vault, following the ground plane
        e.z=.030f+1.08f*(t*.68f+.32f*t*t);e.x=.026f*s;e.y=.121f*e.z;
        e.zoom=1.058f+.17f*q;e.shiftX=.011f*s;e.shiftY=-.018f-.046f*q;
        e.roll=.022f*s;break;
      case 4: // gentle bank over the water
        e.z=.05f+.77f*q;e.x=.042f*t;e.y=.109f*t;
        e.zoom=1.088f+.21f*t; e.shiftX=-.015f-.065f*q;
        e.shiftY=-.008f-.036f*t; e.roll=.047f*s-.02f;break;
      case 5: // crest the vegetation at the edge and descend to the lagoon
        e.z=.025f+.78f*q;e.x=.071f*t; e.y=.052f*q+.019f*s;
        e.zoom=1.062f+.077f*t; e.shiftX=-.002f-.093f*q;
        e.shiftY=.022f+.107f*q; e.roll=-.042f*s+.008f;break;
      case 6: // slip left of the columns
        e.z=.024f+.79f*t;e.x=-.085f*q;e.y=.097f*t;
        e.zoom=1.05f+.185f*t;e.shiftX=.01f+.079f*q; e.shiftY=.014f+.036f*q;
        e.roll=.028f*s;break;
      case 7: // climb above the rotunda and arc towards the bay
        e.z=.035f+.705f*q;e.x=.12f*q;e.y=-.073f*q;
        e.zoom=1.076f+.058f*q;e.shiftX=-.021f+.078f*q;e.shiftY=.014f+.039f*q;
        e.roll=.022f-.047f*q;break;
      case 8: // slow at the lights
        e.z=.014f+.52f*(t+.16f*s);e.x=-.10f*q;e.y=-.119f*q;
        e.zoom=1.04f+.004f*q;e.shiftX=-.006f+.018f*q;e.shiftY=.013f+.024f*q;
        e.roll=-.008f*s;break;
      case 9: // From the garden path turn right toward the Fountain of the Earth
        e.z=.04f+.49f*q;e.x=.159f*q;e.y=.082f*q;
        e.zoom=1.04f+.20f*q;e.shiftX=.003f-.097f*q;e.shiftY=.022f+.069f*q-.129f*sq(q)*q;
        e.roll=-.012f*s;break;
      case 10: // The Zone, tracking to the ticket line
        e.z=.04f+.56f*t;e.x=.054f*t;e.y=.115f*t;
        e.zoom=1.07f+.33f*q;e.shiftX=-.007f-.043f*q;e.shiftY=-.01f-.058f*q;
        e.shiftY+=.0026f*sinf(sec*9.8f);e.roll=.009f*s;break;
      case 11: // Ride in the moving stands, turn from the receiver to the model
        e.z=.01f+.057f*q;e.x=-.021f*q;
        e.zoom=1.24f+.081f*q;e.shiftX=-.096f+.232f*q;e.shiftY=-.025f-.04f*q;
        e.roll=.007f*s;break;
      case 12: // Lean over the water as the model ship enters Miraflores
        e.z=.02f+.25f*q;e.x=.013f*s;e.y=.042f*q;
        e.zoom=1.04f+.69f*(.45f*t+.55f*ease(t));
        e.shiftX=-.009f-.091f*q;e.shiftY=-.023f-.184f*q;
        e.roll=-.016f*s;break;
      case 13: // Track through the grand arch of the Santa Fe attraction
        e.z=.05f+.497f*t;e.x=.061f*t;e.y=.028f*t;
        e.zoom=1.046f+.506f*sq(t);e.shiftX=-.012f-.068f*q;e.shiftY=-.02f-.257f*sq(t);
        e.shiftY+=.0028f*sinf(sec*10.2f);e.roll=-.008f*s;break;
      case 14: // Turn out of the open side, facing the light
        e.zoom=1.275f+.082f*q;e.shiftX=.115f-.240f*q*q;
        e.shiftY=-.042f+.068f*q;e.roll=.008f*s;
        e.shiftY+=.0014f*sinf(19*sec)+.0015f*sinf(7.4f*sec);break;
      case 15: // Lateral dolly. Near scenery races past the painted horizon.
        e.zoom=1.388f-.020f*q;e.x=.086f-.178f*t;e.z=.037f+.05f*t;
        e.shiftX=-.092f+.202f*t;e.shiftY=-.108f+.278f*q;
        e.shiftY+=.0015f*sinf(18*sec)+.0012f*cosf(7*sec);
        e.roll=-.014f*s+.0014f*cosf(sec*4.7f);break;
      case 16: // Look up from the pool to the green dome
        e.z=.032f+.79f*t;e.x=-.099f*q;e.y=.08f*q;
        e.zoom=1.045f+.143f*q;e.shiftX=.01f+.004f*q;e.shiftY=.014f+.097f*q;
        e.roll=.014f*s;break;
      case 17: // Enter the Cuban gardens
        e.z=.046f+.87f*(.5f*t+.5f*ease(t));e.x=.045f*s;e.y=.084f*q;
        e.zoom=1.053f+.252f*q;e.shiftX=-.018f*q;e.shiftY=-.02f-.027f*q;
        e.roll=-.016f*s;break;
      case 18: // The pool at night, passing a burning brazier
        e.z=.045f+.44f*t;e.x=-.18f*q;e.y=.065f*t;
        e.zoom=1.045f+.117f*q;e.shiftX=-.01f+.035f*q;e.shiftY=.021f+.048f*q-.1f*q*q;
        e.roll=.008f*s;break;
    }
    e.cs=cosf(e.roll);e.sn=sinf(e.roll);
    return e;
}
template<class T> static vector<T> readData(const std::string &path){
    vector<T> v(sw*sh);
    std::ifstream f(path,std::ios::binary);
    if(!f.read((char*)v.data(),v.size()*sizeof(T))){fprintf(stderr,"Bad or missing texture: %s\n",path.c_str());exit(1);}return v;
}
struct Pixel {byte c[3];};
struct View {
    int k=0;
    vector<Pixel> image;
    vector<uint16_t> d;
    vector<float> smooth;
    void load(int n){
        k=n;
        std::string base=std::string("assets/scratch/build/")+(n<10?"0":"")+std::to_string(n);
        image=readData<Pixel>(base+".rgb");d=readData<uint16_t>(base+".d16");
        // Suppress isolated depth noise without changing the captured color.
        smooth.resize(sw*sh);
        vector<float> scratch(sw*sh);
        for(int i=0;i<sw*sh;i++)smooth[i]=float(d[i])/65535;
        for(int p=0;p<3;p++) {
            int r=9;
            for(int j=0;j<sh;j++){
                auto row=&smooth[j*sw];float sum=row[0]*r;
                for(int x=0;x<=r;x++)sum+=row[x];
                for(int x=0;x<sw;x++){scratch[j*sw+x]=sum/(2*r+1);sum+=row[min(sw-1,x+r+1)]-row[max(0,x-r)];}
            }
            for(int x=0;x<sw;x++){
                float sum=scratch[x]*r;
                for(int y=0;y<=r;y++)sum+=scratch[sw*y+x];
                for(int y=0;y<sh;y++){smooth[y*sw+x]=sum/(2*r+1);sum+=scratch[sw*min(sh-1,y+r+1)+x]-scratch[sw*max(0,y-r)+x];}
            }
        }
    }
    float depth(float u,float v)const{
        int x=min(sw-1,int(u*sw)),y=min(sh-1,int(v*sh));
        // Fit connected pieces of masonry and walkable surfaces to the inferred
        // metric. Missing back faces at silhouettes must never be projected as
        // a curtain of texels stretching from a palm frond into the sky.
        float z=0;
        auto plane=[&](float back,float ground,float floor,float left,float right,float side){
            return back+max(0.f,max((v-ground)*floor,max((left-u)*side,(u-right)*side)));
        };
        float rel=0;
        switch(k){
            case 1: {
                // Plaza, hedgerow and palm avenue
                z=plane(.13f,.846f,2.5f,.23f,.812f,1.03f);
                z+=.07f*ramp(.28f,.42f,fabsf(u-.5f))*ramp(.46f,.06f,v);
                rel=.024f;break;
            }
            case 2: {
                // The lens travels obliquely toward the tower. The basin
                // and the jet of spray at the right advance at different rates.
                z=plane(.108f,.804f,2.7f,.07f,.865f,1.55f);
                z+=.152f*ramp(.40f,.625f,u)+.084f*ramp(.835f,.98f,u);
                rel=.016f;break;
            }
            case 3: {
                // Barrel vault. Inverse distance to a floor and two side
                // planes is linear in screen space. Circular section overhead.
                float side=fabsf((u-.5f)/.214f);
                float roof=max(0.f,(.48f-v)/.37f);
                float tunnel=sqrtf(sq(side)+sq(roof));
                z=.465f*max({1.f,tunnel,(v-.621f)/.153f});
                z=min(z,1.03f);
                rel=.008f;break;
            }
            case 4: {
                z=plane(.146f,.869f,1.40f,.247f,.88f,.54f);
                z+=.069f*ramp(.41f,.258f,u);
                rel=.021f;break;
            }
            case 5: {
                z=plane(.152f,.745f,1.32f,.31f,.985f,.86f);
                z+=.04f*ramp(.285f,.11f,u);
                rel=.019f;break;
            }
            case 6: {
                // Arcade along the lagoon. Pairs of columns at approximately
                // equal distance from the viewer share a tangent plane.
                z=plane(.138f,.676f,2.22f,.345f,.53f,1.45f);
                z=min(z,.678f);
                float slab=ramp(.39f,.558f,u)*ramp(.98f,.819f,u);
                z=lerp(z,.359f+.038f*u,slab*ramp(.91f,.768f,v));
                rel=.018f;break;
            }
            case 7: {
                z=.07f+.31f*ramp(.14f,.94f,v)+max(0.f,u-.64f)*ramp(.42f,.78f,v)*.49f;
                rel=.028f;break;
            }
            case 8: {
                z=.15f+.125f*ramp(.80f,1.14f,v)+max(0.f,v-.88f)*.51f;
                z+=ramp(.25f,.45f,fabsf(u-.47f))*ramp(.26f,.66f,v)*.098f;
                rel=.038f;break;
            }
            case 9:
                z=plane(.101f,.81f,1.87f,.27f,.97f,1.01f);
                z+=.044f*ramp(.57f,.78f,u);rel=.032f;break;
            case 10:
                z=plane(.142f,.712f,1.02f,.155f,1.f,.47f);
                z+=.087f*u;rel=.03f;break;
            case 11:
                z=.114f+.027f*v+.352f*ramp(.492f,.885f,u);
                rel=.051f;break;
            case 12:
                z=.074f+.244f*v;rel=.006f;break;
            case 13:
                z=plane(.205f,.925f,0.24f,.1f,.992f,.91f);
                z+=.040f*(1-u);rel=.010f;break;
            case 14:
                z=.119f+.189f*ramp(.08f,.99f,v);rel=.034f;break;
            case 15:
                z=.019f+.098f*ramp(.06f,.77f,v)+.23f*ramp(.665f,.982f,v);
                z+=.056f*ramp(.25f,.066f,u)+.049f*ramp(.692f,.974f,u);
                rel=.082f;break;
            case 16:
                z=plane(.17f,.717f,1.34f,.11f,.79f,.71f);rel=.023f;break;
            case 17:
                z=plane(.143f,.78f,1.48f,.434f,.59f,1.09f);
                z+=.085f*ramp(.195f,.02f,v);
                rel=.016f;break;
            case 18:
                z=plane(.124f,.90f,.43f,0.f,.99f,0);
                z+=.064f*ramp(.18f,.39f,u)*ramp(.62f,.51f,u)*ramp(.532f,.753f,v);
                z+=.11f*ramp(.59f,.85f,u);
                rel=.027f;break;
        }
        return z+rel*(smooth[y*sw+x]-z);
    }
    inline void fetch(float x,float y,byte* out)const {
        x=min(sw-1.001f,max(0.f,x));y=min(sh-1.001f,max(0.f,y));
        int xx=(int)x, yy=(int)y;
        float ax=x-xx,ay=y-yy;
        const Pixel *a=&image[yy*sw+xx];
        for(int i=0;i<3;i++){
            float top=lerp(a->c[i],a[1].c[i],ax);
            float bot=lerp(a[sw].c[i],a[sw+1].c[i],ax);
            out[i]=byte(lerp(top,bot,ay)+.5f);
        }
    }
};
static View scene[shots+1];
struct Raster {
    int k;
    float t,sec;
    Eye eye;
    const View& photo;
    Frame screen;
    vector<float> zbuf;
    Raster(int id,float t1,float sec1):k(id),t(t1),sec(sec1),eye(travel(k,t,sec)),photo(scene[k]),screen(W*H*3),zbuf(W*H,-1.f){}
    void triangle(const Point &a,const Point &b,const Point &c){
        float dx1=b.x-a.x,dx2=c.x-a.x,dy1=b.y-a.y,dy2=c.y-a.y;
        float denom=dx1*dy2-dy1*dx2;
        if(denom<=.0005f)return;
        float inv=1.f/denom;
        int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(W-1,int(max({a.x,b.x,c.x})));
        int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(H-1,int(max({a.y,b.y,c.y})));
        if(x0>x1||y0>y1)return;
        float du=b.u-a.u,dv=b.v-a.v,eu=c.u-a.u,ev=c.v-a.v;
        for(int y=y0;y<=y1;y++){
            float sy=y-a.y;
            float p0=(sy*dx1)*inv,q0=-(sy*dx2)*inv;
            for(int x=x0;x<=x1;x++){
                float v=p0-(x-a.x)*dy1*inv;
                float u=q0+(x-a.x)*dy2*inv;
                if(v<-.0006f||u<-.0006f||u+v>1.0006f) continue;
                int i=y*W+x;
                float z=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
                if(z<zbuf[i])continue;
                zbuf[i]=z;
                photo.fetch(a.u+u*du+v*eu,a.v+u*dv+v*ev,&screen[3*i]);
            }
        }
    }
    Point surface(float u,float v){
        float d=photo.depth(u,v);
        Point p=eye.project(u,v,d);
        // Surface of water: refracted and reflected parts of the scene
        // move in two groups of wind-driven capillary waves.
        float water=0;
        if(k==2) water=ramp(.1f,.154f,u)*ramp(.626f,.58f,u)*ramp(.836f-.06f*u,.855f-.06f*u,v);
        if(k==4) water=ramp(.448f,.47f,u)*ramp(max(.689f,.985f-.38f*u),max(.708f,1.004f-.38f*u),v);
        if(k==5) water=ramp(.236f,.278f,u)*ramp(.686f,.71f,v);
        if(k==6) water=ramp(.78f,.806f,u)*ramp(.61f,.627f,v)*ramp(.73f,.70f,v);
        if(k==7) water=.52f*ramp(.22f,.18f,u)*ramp(.165f,.20f,v)*ramp(.49f,.4f,v);
        if(k==9) water=.74f*ramp(.836f,.863f,v)*ramp(.029f,.077f,u-1.85f*(v-.849f)-.233f);
        if(k==12){
            float mouth=.49f+.109f*v;
            water=.21f*ramp(.605f,.68f,v)*ramp(.039f,.026f,fabsf(u-mouth));
        }
        if(k==16)water=.84f*ramp(.717f,.736f,v)*ramp(.93f,.842f,u);
        if(k==18){
            water=ramp(.779f,.811f,v)*ramp(.88f,.82f,u);
            // Air rising from the largest brazier.
            float flame=ramp(.772f,.824f,u)*ramp(.878f,.848f,u)*ramp(.482f,.57f,v)*ramp(.640f,.605f,v);
            p.u+=flame*(4.6f*sinf(52*u+52*v+sec*18)+1.9f*sinf(81*v+sec*26));
            p.v+=flame*(6*sinf(42*v+sec*18)+4.8f*sinf(75*u+73*v+sec*14));
        }
        if(k==10 && v<.119f && u>.318f && u<.68f){
            float flag=ramp(.109f,.036f,v);
            p.v+=flag*2.2f*sinf(5*sec-64*u);
        }
        if(k==17 && v>.389f&&v<.586f){
            float w=min(fabsf(u-.40f),fabsf(u-.617f));
            p.u+=ramp(.028f,.01f,w)*ramp(.389f,.586f,v)*1.75f*sinf(3*sec-35*v);
        }
        if(water>0){
            float a=sinf(69*u+235*v+sec*3.45f),b=cosf(172*v-sec*3.8f+23*u);
            p.v+=water*(a+1.1f*b+.47f*sinf(322*v+sec*4.8f+11*u));
            p.u+=water*(.9f*b+1.4f*cosf(55*u+110*v+sec*2.5f));
        }
        if(k==4 && u<.33f && v>.54f && v<.804f){
            float width=.104f+.048f*(v-.54f);
            float mask=ramp(width,width-.009f,fabsf(u-.188f))*ramp(.025f,.055f,fabsf(u-.188f))*ramp(.54f,.58f,v)*ramp(.798f,.754f,v);
            p.v+=mask*3.5f*sinf(128*v-sec*16+42*u);
        }
        if(k==2 && u>.768f) {
            float mask=ramp(1.033f-.30f*v,1.069f-.30f*v,u);
            p.v+=mask*4*sinf(v*117-sec*22+u*93);
            p.u+=mask*2*cosf(v*100-sec*14+u*71);
        }
        return p;
    }
    void mesh(){
        constexpr int step=3;
        int n=(sw+step-1)/step, m=(sh+step-1)/step;
        vector<Point> row(n+1),prev(n+1);
        for(int j=0;j<=m;j++){
            for(int i=0;i<=n;i++){
                float u=(float)i/n,v=(float)j/m;
                row[i]=surface(u,v);
                if(!i||!j)continue;
                auto &a=prev[i-1],&b=prev[i],&c=row[i-1],&d=row[i];
                // Keep diagonals within the same depth layer at silhouettes.
                if(fabsf(a.z-d.z)<fabsf(b.z-c.z)){
                    triangle(a,b,d);triangle(a,d,c);
                }else{triangle(a,b,c);triangle(b,d,c);}
            }
            row.swap(prev);
        }
        int missing=0;
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=y*W+x;
            if(zbuf[i]<0){
                missing++;
                int xp=x-1;
                if(x< W/2){xp=x+1;while(xp<W-1&&zbuf[y*W+xp]<0)++xp;}
                for(int ch=0;ch<3;ch++)screen[3*i+ch]=screen[3*(y*W+xp)+ch];
            }
        }
        if(missing>W*H*.001f)fprintf(stderr,"scene %d time %.2f outside frame %.2f%%\n",k,t,100.f*missing/(W*H));
    }
    void platform();
    void effects();
};
#include "rides.hpp"
#include "markers.hpp"
#include "effects.hpp"
Frame single(int shot,float u){
    Raster r(order[shot],u,u*(cuts[shot]-cuts[shot-1])/fps);
    r.mesh();if(r.k==11||r.k==14)r.platform();r.effects();return std::move(r.screen);
}
Frame exposure(float i){
    int k=1;
    while(i>=cuts[k]) k++;
    const int fade[]={0,5,3,5,6,4,3,5,4,3,6,6,4,6,4,6,11,6,0};
    float t=(i-cuts[k-1]+fade[k-1]+.5f)/(cuts[k]-cuts[k-1]+fade[k]+fade[k-1]);
    Frame a=single(k,t);
    int boundary=0;
    if(k>1 && i-cuts[k-1]<fade[k-1])boundary=k-1;
    if(k<shots && cuts[k]-i<=fade[k])boundary=k;
    if(boundary){
        int nb=boundary==k?k+1:k-1;
        float tt=(i-cuts[nb-1]+fade[nb-1]+.5f)/(cuts[nb]-cuts[nb-1]+fade[nb]+fade[nb-1]);
        Frame b=single(nb,tt);
        float amount=ease(.5f+.5f*(i+.5f-cuts[boundary])/fade[boundary]);
        if(nb<k)amount=1-amount;
        for(size_t j=0;j<a.size();j++)a[j]=byte(lerp(a[j],b[j],amount)+.5f);
    }
    float end=ramp(duration,duration-19,i+.5f);
    if(end<1)for(auto& v:a)v=byte(v*end+.5f);
    return a;
}
// Approximate a 180-degree shutter. Integrate multiple camera positions
// rather than smearing the output with a uniform blur.
Frame render(int idx) {
    if(idx==0||idx==duration-1||W<1280)return exposure(float(idx));
    Frame f=exposure(idx-.14f), b=exposure(idx+.14f);
    for(size_t j=0;j<f.size();j++)f[j]=byte((int(f[j])+int(b[j])+1)>>1);
    return f;
}
int main(int argc,char**argv){
    for(int j=1;j<=shots;j++)scene[j].load(j);
    std::string mode=argc>1?argv[1]:"master";
    if(mode=="sheet"){
        W=512;H=288;
        for(int i=1;i<=shots;i++){
            for(float t:{.002f,.49f,.997f}){
                Frame f=single(i,t);fwrite(f.data(),1,f.size(),stdout);
            }
        }
        return 0;
    }
    if(mode=="still"&&argc>=4){
        Frame f=single(atoi(argv[2]),atof(argv[3]));fwrite(f.data(),1,f.size(),stdout);return 0;
    }
    if(mode=="preview"){W=960;H=540;}
    int begin=(argc>2)?atoi(argv[2]):0;
    int finish=(argc>3)?atoi(argv[3]):duration;
    const int threads=5;
    for(int base=begin;base<finish;base+=threads){
        Frame frames[threads];
        vector<std::thread> pool;
        for(int i=0;i<threads&&base+i<finish;i++){
            pool.emplace_back([&,i](){frames[i]=render(base+i);});
        }
        for(auto& th:pool)th.join();
        for(auto& f:frames)if(!f.empty()&&fwrite(f.data(),1,f.size(),stdout)!=f.size())return 2;
        if((base-begin)%(10*threads)==0)fprintf(stderr,"frame %d of %d\n",base,finish);
    }
}
