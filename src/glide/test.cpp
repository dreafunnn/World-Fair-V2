#include "shots.hpp"
int main(int argc,char**argv){
    loadTextures();
    int first=atoi(argv[1]),N=atoi(argv[2]),W=atoi(argv[3]);
    for(int a=4;a<argc;a++){
        int k=atoi(argv[a]);
        for(int i=0;i<N;i++){
            Film f(W,W*9/16);
            makeShot(k,f,(i+.02f)/(N-.96f),4.8f);
            int missing=0;for(float d:f.depth)missing+=d<=0.f;
            if(missing>0)fprintf(stderr,"%d/%d missing %.3f%%\n",k,i,100.f*missing/(f.w*f.h));
            if(first) fwrite(f.rgb.data(),1,f.rgb.size(),stdout);
        }
    }
}
