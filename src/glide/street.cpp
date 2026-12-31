// Play the locally synthesized moving background onto a perspective set.
// One constant lens throughout. The camera passes the nearest lamps at
// head height while the audience heads toward the two attractions.
#include "production.hpp"
#include "illuminations.hpp"
#include "entrance.hpp"
#include "cupola.hpp"
void street(int id,Film &f,float phase){
    Set s(f,phase,3.2f);
    float t=s.path;
    if(id==17){
        V eye{-1.08f+1.84f*t,1.43f+.75f*t*t,4.39f*t};
        f.camera(eye,{.87f-.94f*t,2.7f+1.29f*t*t,15},68);
        s.backdrop(32,22.4f,9.41f,15,0,.998f);
        palms1915::House house{f,t};
        for(int i:{-1,1})for(int j=0;j<2;j++){
            float z=3.41f+4.38f*j;
            house.palm({i*2.67f,-1.87f,z},5.61f+j*1.83f,1.47f+.58f*j,72*i+86+j);
            for(int a=0;a<4 && j==0;a++){
               s.reeds({i*(1.91f+.37f*hash1(i*11+a)),-1.02f,z+.488f*a},2.14f+.72f*hash1(a+8),i*99+a,62);
            }
        }
        f.glow(.452f*f.w,.04f*f.h,.42f*f.w,.56f*f.h,{1,.82,.5},.081f);
        return;
    }
    const bool canal=id==10;
    V eye=canal?V(-1.76f+2.55f*t,1.86f+.23f*t,4.5f*t):V(-.48f+2.85f*t,1.81f+.031f*t,.22f+7.38f*t);
    V aim=canal?V(-.99f+2.26f*t,2.83f+1.00f*t,28):V(.23f+1.67f*t,3.47f-2.73f*t,27);
    f.camera(eye,aim,63.5);
    // The sign, garlands and entrance occupy the upper section. The last
    // few feet of the street below the crowd extend toward the viewer.
    float w=41.73f;
    float top=14.642f;
    float z=28;
    s.backdrop(32,w,top,z,0,.991f);
    if(canal){
        entrance::lamp(s,{-2.83,-.442,5.45},false);
        entrance::lamp(s,{4.92,-.403,8.86},false);
    }else{
        entrance::lamp(s,{-3.32,-.26,7.86},false);
    }
    f.glow(f.w*.913f,f.h*.084f,.343f*f.w,.54f*f.h,s.amber,.061f);
}
int main(int argc,char**argv){
    if(argc!=5)return 2;
    int w=atoi(argv[1]),h=atoi(argv[2]),n=atoi(argv[3]),id=atoi(argv[4]);
    // The high-resolution masonry, lettering and bulb trim remain fixed
    // as a man crosses the foreground of the second attraction.
    auto &surf=maps[32].m[0];
    if(id==13)maps[13].load("assets/scratch/build/13.rgb");
    if(id==17)maps[17].load("assets/scratch/build/17.rgb");
    std::vector<Surface::RGB> live(w*h);
    surf.w=w;surf.h=h;surf.data.resize(w*h);
    for(int i=0;i<8;i++){
        maps[32].m[i].w=w;maps[32].m[i].h=h;
        maps[32].m[i].data.resize(w*h);
    }
    for(int nframe=0;nframe<n;nframe++){
        if(fread(surf.data.data(),3,w*h,stdin)!=size_t(w*h))return 3;
        if(id==13){
            live=surf.data;
            float q=76.f*nframe/(n-1);
            constexpr float xs[]={-88,-75,-50,7,46,75,99,121,139,155,167};
            int k=std::min(9,int(q/8));
            float center=mix(xs[k],xs[k+1],q/8-k);
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                float u=(x+.5f)/w,v=(y+.5f)/h;
                // The local model's wider film gate trims top and bottom.
                V old=maps[13].m[0].read(u,.5f+(v-.5f)*.9697f);
                V c=live[y*w+x].val();
                auto get=[&](int i,int j){return live[std::clamp(y+j,0,h-1)*w+std::clamp(x+i,0,w-1)].val();};
                V clean=c*.5f+(get(1,0)+get(0,1)+get(-1,0)+get(0,-1))*.125f;
                float height=.02f+.38f*smooth(21,82,q);
                float w2=mix(44,29,smooth(29,77,q));
                float dx=fabsf(310*u-center);
                float person=smooth(w2+8,w2-8,dx)*smooth(height-.155f,height-.107f,v);
                float motion=smooth(6,27,len(clean-old));
                float alpha=max(person*(.61f+.39f*motion),smooth(.653f,.763f,v)*.985f);
                if(u<.14f&&q>68)alpha=0;
                V output=mix(old,clean,alpha);
                surf.data[y*w+x]={byte3(output.x),byte3(output.y),byte3(output.z)};
            }
        }
        maps[32].m[1].data=surf.data;
        Film f(1280,720);street(id,f,(nframe+.5f)/n);
        if(fwrite(f.rgb.data(),1,f.rgb.size(),stdout)!=f.rgb.size())return 4;
    }
}
