#include "shots.hpp"
#include <atomic>
#include <chrono>
#include <utility>
#include <type_traits>
using Clock=std::chrono::steady_clock;
constexpr int rate=60;
constexpr float lensAspect=16.f/9.f;

static void expose(Film& f,int id,float time,float duration){
    makeShot(id,f,time,duration);
    // At a subpixel join between polygons, take the nearest horizontal sample.
    for(int j=0;j<f.h;j++){
        for(int i=0;i<f.w;i++){
            int k=j*f.w+i;
            if(f.depth[k]>0.f)continue;
            int last=i, r=i;
            while(r<f.w&&f.depth[j*f.w+r]<=0.f)r++;
            int other=(i==0?(r<f.w?r:0):i-1);
            for(;last<r;last++)for(int c=0;c<3;c++)
              f.rgb[(j*f.w+last)*3+c]=f.rgb[(j*f.w+other)*3+c];
            i=r-1;
        }
    }
}
// Two temporal samples give a short cinematographic shutter without
// doubling the duration of the shot or smearing from one edit to another.
static void render(std::vector<unsigned char>& out,int id,int n,int total,int w,int h,bool full){
    Film f(w,h);
    float duration=float(total)/rate;
    expose(f,id,(n+(full?.34f:.5f))/total,duration);
    if(full){
        Film g(w,h);expose(g,id,(n+.66f)/total,duration);
        for(size_t i=0;i<f.rgb.size();i++)f.rgb[i]=(f.rgb[i]+int(g.rgb[i])+1)>>1;
    }
    const float fade=id==8?smooth(total-.55f,total-44,n+.5f):1;
    for(int y=0;y<h;y++){
        float dy=(y+.5f)/h-.5f;
        for(int x=0;x<w;x++){
            float dx=(x+.5f)/w-.5f;
            float radius=dx*dx+dy*dy;
            float gain=fade*(1-.432f*radius*radius);
            auto p=&f.rgb[(y*w+x)*3];
            for(int c=0;c<3;c++)p[c]=byte3(gain*p[c]);
        }
    }
    out.swap(f.rgb);
}
int main(int argc,char**argv){
    if(argc<3){fprintf(stderr,"Usage: ride SHOT FRAME_COUNT [preview]\n");return 2;}
    int id=atoi(argv[1]),frames=atoi(argv[2]);
    bool full=argc==3;
    int w=full?1920:960,h=full?1080:540;
    loadTextures();
    auto start=Clock::now();
    constexpr int jobs=7;
    for(int base=0;base<frames;base+=jobs){
        std::vector<std::thread> pool;
        std::vector<unsigned char> data[jobs];
        for(int i=0;i<jobs&&base+i<frames;i++){
            pool.emplace_back([&,i](){render(data[i],id,base+i,frames,w,h,full);});
        }
        for(auto& thread:pool)thread.join();
        for(auto& frame:data)if(frame.size()&&fwrite(frame.data(),1,frame.size(),stdout)!=frame.size())return 1;
    }
    fprintf(stderr,"Scene %02d, %d frames in %.1fs\n",id,frames,std::chrono::duration<double>(Clock::now()-start).count());
}
