// Camera and casting guide for the generative video pass. The two visitors
// seen at the canal reappear here very close to the opening camera.
// This only provides the initial condition. All performance, perspective
// changes, motion and ambience in the completed shot come from the video.
#include "engine.hpp"
#include <array>
using XY=std::array<float,2>;
static const XY outline[]={
{149,399},{148,264},{151,250},{154,249},{153,240},{155,228},{153,228},{154,203},{157,193},
{160,173},{163,159},{166,150},{170,145},{186,140},{190,139},{190,135},{187,133},{184,126},
{175,123},{169,119},{170,115},{181,110},{182,103},{185,100},{193,98},{201,97},{211,98},
{214,99},{217,101},{218,109},{228,110},{231,113},{230,117},{224,121},{216,124},
{214,129},{213,134},{211,136},{215,140},{229,144},{234,147},{237,153},{242,170},{247,185},
{249,173},{252,163},{258,158},{272,153},{273,149},{268,144},{267,138},{256,137},{250,134},
{249,130},{250,127},{259,123},{259,117},{265,116},{264,112},{268,114},{273,115},{279,111},
{286,109},{292,109},{295,112},{295,121},{304,123},{308,127},{308,129},{303,134},{296,136},
{293,141},{289,147},{290,153},{301,157},{310,161},{314,165},{320,181},{324,197},{324,206},
{325,218},{324,228},{326,237},{324,252},{322,254},{340,348},{346,399}
};
float coverage(float x,float y){
    float nearest=9;bool inside=false;
    XY u=outline[std::size(outline)-1];
    for(auto v:outline){
        float dx=v[0]-u[0],dy=v[1]-u[1];
        float rx=x-u[0],ry=y-u[1];
        if((u[1]>y)!=(v[1]>y) && rx<dx*(ry/dy))inside=!inside;
        float s=std::clamp((rx*dx+ry*dy)/(dx*dx+dy*dy),0.f,1.f);
        float a=rx-s*dx,b=ry-s*dy;
        nearest=std::min(nearest,a*a+b*b);
        u=v;
    }
    return std::clamp(.42f+(inside?1.f:-1.f)*sqrtf(nearest)*.65f,0.f,1.f);
}
int main(int argc,char**argv){
    if(argc!=4)return 2;
    maps[1].load("assets/scratch/build/01.rgb");
    maps[10].load("assets/scratch/build/10.rgb");
    const float lateral=atof(argv[1]), brim=atof(argv[2]), magnification=atof(argv[3]);
    const int w=1672,h=940;
    std::vector<unsigned char> rgb(w*h*3);
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        V c=maps[1].m[0].read((i+.5f)/w,(j+.5f)/h);
        float x=(i-lateral)/magnification+239.f, y=(j-brim)/magnification+97.f;
        if(x>140 && x<350 && y>94){
            V dress=maps[10].m[0].read((x+900.5f)/w,(y+540.5f)/941);
            c=mix(c,dress*V(.975,.975,.99),coverage(x,y));
        }
        putRGB(&rgb[(w*j+i)*3],c);
    }
    return fwrite(rgb.data(),1,rgb.size(),stdout)==rgb.size()?0:1;
}
