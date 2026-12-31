#pragma once
// Passage through the colonnade. Metres, y up, x down the promenade.
// All dimensions are scenic approximations. The trees and the far bank
// are drawn from plate 05, the marble and glazed ceramic from plate 06.
namespace palace_gallery {
inline P vein(V x,float u,float v,V light={1,1,1}){
    return P(x,u/1672.f,v/941.f,light);
}
const V sun=unit(V(-.82,.28,.64));
const V ash{.79,.83,.93}, ivory{2.37,2.31,2.23};
static constexpr float span=6.98f;
static constexpr float edge=span*.5f;
inline V chalk(float v){return {v,v,v};}
inline float square(float v){return v*v;}
void lagoon(Film& f,float t) {
    // View from the bridge to the other bank. Angles at the new camera
    // position differ markedly from the view at the old one.
    const float radius=83, step=.00088f;
    auto wrap=[&](float x,float y){
        float a=.184f+(x-836)*step;
        float cycle=fabsf(fmodf(x-1666+568*3,568)-284);
        float u=(x<1666?x:1382+cycle);
        if(u<0)u=-u;
        float v=y+smooth(1659,1920,x)*(12.f*sinf(.031f*x)+14.f)*smooth(489,229,y);
        if(y>651){
            float q=smooth(651,890,y);
            v+=q*(1.5f*sinf(.011f*u+.102f*y+8*t)+.75f*cosf(.034f*u+.24f*y-13*t));
            u+=q*1.34f*cosf(.085f*y-.064f*u-8*t);
        }
        return vein(V(-2+radius*sinf(a),1.65f+(564-y)*radius*step,-1+radius*cosf(a)),u,std::max(1.f,v));
    };
    for(int i=7;i<190;i++) {
        float x=14*i;
        float probeX=(x-836.f)*step+.184f;
        if(dot(f.front,V(sinf(probeX),0,cosf(probeX)))<.65f)continue;
        P u=wrap(x,-218),v=wrap(x+14,-218);
        for(int j=0;j<=54;j++){
            float y=j==0?1:j==1?651:j==54?1250:651+5*(j-1);
            P a=wrap(x,y),b=wrap(x+14,y);
            f.quad(5,u,v,b,a);
            u=a;v=b;
        }
    }
}
inline float dist(float x){return fabsf(x-roundf(x/span)*span);}
inline V bounce(float x,float z){
    // Soft penumbra and ambient occlusion on the paving.
    float travel=x-edge-1.28125f*(-z);
    float shaft=dist(travel)*.616f;
    float soft=.032f+.023f*fabsf(z);
    float brightness=smooth(.847f-soft,.847f+soft,shaft);
    float stone=sqrtf(square(dist(x-edge))+z*z);
    float inner=std::max(0.f,stone-1.27f);
    float ao=.56f+.44f*smooth(0.f,.79f,inner);
    float curb=.11f*smooth(-.1f,.79f,z);
    float base=1-.59f*(1-smooth(1.07f,1.29f,shaft))*smooth(-4.1f,-2.4f,z);
    // A short parapet casts a continuous shadow on the inner edge.
    float wall=smooth(.9f,-.65f,z);
    return mix(ash*.96f,ivory,brightness*base*wall)*((1-curb)*ao);
}
void paving(Film& f){
    // Saw-cut sandstone in broad staggered courses.
    for(int j=-5;j<=0;j++)for(int i=-12;i<=12;i++){
        const float step=1.38f;
        float x=i*step+(j&1)*.69f, z=j*step;
        V delta=V(x+.69,0,z+.69)-f.origin;
        if(dot(delta,f.front)<0.f || fabsf(dot(delta,f.right))>1.5f+.70f*dot(delta,f.front))continue;
        int key=abs(i*1359+j*9737);
        V tint=chalk(.94f+.115f*hash1(key));
        float u0=1080.f+hash1(key+83)*75.f;
        float v0=865.f+hash1(key+127)*13.f;
        auto point=[&](int a,int b){
            float u=a/18.f,v=b/18.f;
            float xx=x+step*u,zz=z+step*v;
            float U=(i&1)?1-u:u, W=(j&1)?1-v:v;
            return vein({xx,0,zz},u0+168*U,v0+52*W,bounce(xx,zz)*tint*((a==0||b==0)?.915f:1.f));
        };
        P row[19];
        for(int b=0;b<=18;b++){
            P last;
            for(int a=0;a<=18;a++) {
                P p=point(a,b);
                if(a&&b)f.quad(6,last,row[a],p,row[a-1]);
                last=row[a];row[a]=p;
            }
        }
    }
    for(int i=-20;i<=14;i++){
        const float x=i*1.37f;
        auto strip=[&](float z,float y,float Z,float Y,float v,float Vv,V a){
            f.quad(6,vein({x,y,z},1331,v,a),vein({x+1.368f,y,z},1384,v,a),
              vein({x+1.368f,Y,Z},1384,Vv,a),vein({x,Y,Z},1331,Vv,a));
        };
        strip(.96f,.0f,.96f,.305f,848,837,ash*1.21f);
        strip(.96f,.304f,.92f,.307f,848,842,ash*.72f);
        strip(.92f,.305f,.92f,.355f,848,828,ash*1.12f);
        strip(.92f,.355f,.965f,.38f,844,833,ivory*.86f);
        strip(.965f,.38f,1.38f,.38f,847,833,ivory*.99f);
    }
}
struct Ring {float y,r,v;};
const Ring profile[]={
    {.46f,1.245f,749}, {.53f,1.245f,740}, {.59f,1.197f,733},
    {.638f,1.137f,727},{.895f,1.137f,697},{.936f,1.181f,690},
    {.973f,1.181f,684},{1.032f,1.145f,678},{1.091f,1.032f,670},
    {1.132f,.958f,662},{1.174f,.958f,657},{1.2f,1.011f,654},
    {1.244f,1.071f,650},{1.30f,1.098f,644},{1.36f,1.074f,636},
    {1.385f,1.022f,632},{1.404f,.92f,628},{1.427f,.92f,623},
    {1.446f,.981f,622},{1.492f,1.00f,619},{1.526f,.966f,615},
    {1.583f,.891f,608},{1.664f,.848f,600}
};
void shaft(Film& f,float x,float z,float tone){
    V center{x,0,z};
    float L=len(center-f.origin);
    if(dot(center-f.origin,f.front)<-2.4f)return;
    // Rusticated square plinth, followed by a turned socle and turquoise frieze.
    for(int i=0;i<4;i++){
        V n{sin(i*PI*.5f),0,-cos(i*PI*.5f)}, r{-n.z,0,n.x};
        V shade=mix(ash,ivory,sat(.05f+.73f*dot(n,sun)))*tone;
        V c=center+n*1.245f;
        if(dot(c-f.origin,n)>0)continue;
        for(int j=-1;j<=1;j++){
            V a=c+r*((j-.498f)*.83f),b=c+r*((j+.498f)*.83f);
            float U0=j==0?1071:1158, U1=j==0?1149:1226;
            f.quad(6,vein(a,U0,793,shade*.75f),vein(b,U1,793,shade*.75f),
                       vein(b+V(0,.475,0),U1,746,shade),vein(a+V(0,.475,0),U0,746,shade));
            V d=center+r*((j-.498f)*.83f),e=center+r*((j+.498f)*.83f);
            f.rect(6,a+V(0,.475,0),b+V(0,.475,0),e+V(0,.475,0),d+V(0,.475,0),.68,.795,.723,.83,ivory*.74f);
        }
    }
    int pieces=L<9?120:L<17?72:48;
    auto direction=[](float th){return V(sinf(th),0,-cosf(th));};
    for(int i=0;i<pieces;i++){
        float t0=i*2*PI/pieces,t1=(i+1)*2*PI/pieces;
        V n0=direction(t0),n1=direction(t1);
        if(dot(n0,center-f.origin)>1.36f)continue;
        auto lit=[&](V n){
            float D=dot(n,sun);
            float shadow=smooth(-.18f,.82f,D);
            V light=mix(ash,ivory*.92f,shadow);
            return light*(tone*(1+.18f*std::pow(std::max(0.f,1.f-fabsf(D)),5.f)));
        };
        V q0=lit(n0),q1=lit(n1);
        float tlo=(i%(pieces/12))*12.f/pieces,thi=tlo+12.f/pieces;
        auto turn=[&](Ring ring,V n,float s,V light,int id){
            float occlusion=(id==1||id==9||id==10||id==16)?.79f:1.f;
            return vein(center+n*ring.r+V(0,ring.y,0),1147+94*s,ring.v,light*occlusion);
        };
        P a,b;
        for(int j=0;j<int(sizeof(profile)/sizeof(Ring));j++){
            P c=turn(profile[j],n0,tlo,q0,j),d=turn(profile[j],n1,thi,q1,j);
            if(j)f.quad(6,a,b,d,c);
            a=c;b=d;
        }
        // Flutings are cut into the shaft as well as picked out by the raking light.
        float v0=(i%(pieces/6))*6.f/pieces, v1=v0+6.f/pieces;
        auto flute=[&](float y,float v,V n,float f0,float th,V q){
            float r=.849f-.0092f*(y-1.66f)-(.013f-.013f*cosf(24*th))*smooth(1.65f,2,y);
            float groove=1.f-.068f*(1-cosf(th*24));
            return vein(center+n*r+V(0,y,0),1163+83*f0,v,q*groove);
        };
        for(int j=0;j<=5;j++){
            float y=j==0?1.66f:j==1?1.89f:j==2?6.48f:j==3?9.04f:j==4?11.18f:13.f;
            float v=j==0?600:j==1?570:j==2?105:j==3?379:j==4?140:329;
            P c=flute(y,v,n0,v0,t0,q0),d=flute(y,v,n1,v1,t1,q1);
            if(j)f.quad(6,a,b,d,c);
            a=c;b=d;
        }
    }
}
// Planting sits on the outside of the low parapet. Each curved sword leaf
// is a pair of folded strips, lit independently on either side of its ridge.
void iris(Film& f,float t) {
    for(int group=-30;group<=23;group++){
        int key=group*997+41015;
        V root{group*.4f+hash1(key)*.28,-.063f,1.48f+.44f*hash1(key+1)};
        V diff=root-f.origin;
        if(dot(diff,f.front)<.24f || fabsf(dot(diff,f.right))>1.24f+.69f*dot(diff,f.front))continue;
        float scale=.62f+.72f*hash1(key+13);
        for(int i=0;i<29;i++){
            int id=key+7*i;
            float ang=i*2.4f+hash1(id+1);
            V side{cosf(ang),0,-sinf(ang)},axis{sinf(ang),0,cosf(ang)};
            float glint=smooth(.48f,.937f,dot(sun,axis));
            float reach=scale*(.08f+hash1(id+2)*.53f);
            float height=scale*(1.19f-reach*.43f)*(.67f+.33f*hash1(id+4));
            float width=scale*(.023f+.018f*hash1(id+5));
            float gust=.021f*sinf(4.7f*t+3.f*root.x)*hash1(id+6);
            V green=mix(V(.13,.16,.047),V(.56,.51,.12),glint);
            green=green*(.79f+.55f*hash1(id+3));
            V rear=green*(.84f-.27f*hash1(id+1));
            V old[3];float light=0;
            for(int j=0;j<=5;j++){
                float u=j*.2f, w=width*(1-u*u);
                V p=root+axis*(reach*(.15f+.42f*u+.61f*u*u)+gust*u*u)
                      +V(0,height*u-.67f*reach*u*u*u,0);
                p.z=std::max(1.43f,p.z);
                V pts[3]={p-side*w,p+axis*w*.48f,p+side*w};
                float illum=.23f+1.13f*u;
                if(j){
                    for(int m=0;m<2;m++){
                        V col=(m==1?green:rear);
                        f.quad(0,P(old[m],0,0,col*light),P(old[m+1],0,0,col*light),
                           P(pts[m+1],0,0,col*illum),P(pts[m],0,0,col*illum));
                    }
                }
                for(int m=0;m<3;m++)old[m]=pts[m];
                light=illum;
            }
        }
    }
}

}
inline void columns(Film& f,float t) {
    using namespace palace_gallery;
    const float q=t*.45f+.55f*t*t*(3-2*t);
    V eye{-12.78f+17.f*t-2.26f*t*t,1.455f+.78f*q+.49f*sinf(PI*t)+1.05f*q*q*q,-5.30f+.83f*t+8.03f*t*t+1.60f*q*q*q};
    float yaw=(46.f-26.3f*q+2.4f*sinf(q*PI))*PI/180, tilt=(-.029f+.137f*q);
    f.camera(eye,eye+V(sinf(yaw),tilt,cosf(yaw)),68.4f);
    for(int i=-3;i<6;i++)shaft(f,edge+i*span,0,.97f+.06f*hash1(i));
    paving(f);
    iris(f,t);
    lagoon(f,t);
    // Subtle flare as the eye leaves the shade of the arcade.
    float scatter=smooth(.54f,.79f,t);
    f.glow(-.11f*f.w,.31f*f.h,.55f*f.w,.56f*f.w,V(1,.65,.33),.12f*scatter);
    for(int j=0;j<126;j++){
        V pos{-14+21*hash1(3*j),.57f+hash1(3*j+1)*3.2f+.22f*t,
              -4.6f+hash1(3*j+2)*8.7f};
        pos.x+=.63f*t;
        V p=f.project(pos);
        if(p.z<.36f||p.x<1||p.x>=f.w-1||p.y<1||p.y>=f.h-1)continue;
        if(f.depth[int(p.y)*f.w+int(p.x)]>1.f/p.z)continue;
        float r=.61f+.00092f*f.w/p.z;
        f.glow(p.x,p.y,r,r,{1,.83,.55},.36f*square(sinf(6.2f*t+j)));
    }
}
