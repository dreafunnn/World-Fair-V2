#pragma once
#include "production.hpp"
// Trajectory from the rotunda's copper parapet to the wide view of the bay.
// The final camera fixes the horizon and field of view of plate seven.
namespace westward {
inline float sq(float x){return x*x;}
inline V gain(float k){return V(k,k,k);}
struct Outlook: Set {
    V axis{22.22,24.34,42};
    V light=unit(V(-.732,.32,.584));
    float extent=1.36f, tilt=-.255f;
    Outlook(Film& ff,float time):Set(ff,time,3.6f){}
    void panorama(){
        // Beyond the moving roof, the bay and the receding fairgrounds.
        V forward=unit(V(0,tilt,1)), vertical=cross(forward,{1,0,0});
        V horizon{0,42,0};
        auto landmark=[&](float x,float y,float inv){
            float a=extent*(x-836)/1672,b=extent*(470-y)/1672;
            return horizon+(forward+V(a,0,0)+vertical*b)/inv;
        };
        auto corner=[&](float u,float v){
            // A low relief in the grounds maintains the horizon at infinity.
            float h=max(0.f,(v-229)/712);
            V pos=landmark(u,v,.001f+.00195f*h*h);
            float x=u<0?-u*.54f:u;
            if(x>1671)x=1671-(x-1671)*.53f;
            float y=v<0?1-v*.02f:v;
            if(x<386&&v>184&&v<517){
                float w=smooth(177,243,v)*smooth(539,448,v)*smooth(376,223,x);
                y+=w*(.71f*sinf(.18f*u+.55f*v+8*t)+.41f*cosf(.11f*u-.26f*v-11*t));
            }
            return P(pos,x/1672,y/940);
        };
        for(int i=-34;i<190;i++){
            P a,b;
            for(int j=-2;j<=103;j++){
                float y=j<0?j*215:j*10;
                P c=corner(i*10,y),d=corner(i*10+10,y);
                if(j>-2)f.quad(7,a,b,d,c);
                a=c;b=d;
            }
        }
    }
    // Copper tiles gradate from powdered verdigris on the shadow side to
    // the bright narrow reflection of the setting sun on the near shoulder.
    void copper(){
        constexpr int n=288,m=46;
        const float r=7.42f,h=4.85f;
        auto patch=[&](int i,int j,float u,float v){
            float a=i*(2*PI/n),w=j*1.165f/m;
            float k=sinf(w)/sinf(1.165f);
            float y=h*(cosf(w)-cosf(1.165f))/(1.f-cosf(1.165f));
            float radius=r*k+((i%8==0)?.024f*k:0.f);
            V d{sinf(a),0,-cosf(a)};
            V p=axis+d*radius+V(0,y,0);
            V N=unit(d*sinf(w)+V(0,cosf(w),0));
            V H=unit(light+unit(f.origin-p));
            float lum=sat(dot(N,light));
            float fresnel=1.f-sat(dot(N,unit(f.origin-p)));
            float gloss=powf(sat(dot(N,H)),17);
            float glint=.25f*powf(sat(dot(N,H)),122);
            V color=mix(V(.69,.696,.82),V(1.58,1.35,1.19),lum);
            color=color+V(1,.96,.84)*(gloss*.65f+glint)+V(.18,.22,.3)*fresnel;
            color=color*(.908f+.071f*hash1(i/8+47*(j/3))+.048f*hash1(i+387*j));
            if(i%8==0)color=color*1.073f;
            if(i%8==1)color=color*.924f;
            return P(p,(1387+137*u)/1672,(596+86*v)/941,color);
        };
        for(int i=0;i<n;i++){
            int span=16;
            float a=float(i%span)/span,b=a+1.f/span;
            if((i/span)%2){a=1-a;b=1-b;}
            P c,d;
            for(int j=0;j<=m;j++){
                float y=j/float(m);
                float v=y<.5f?2*y:2-2*y;
                P p=patch(i,j,a,v),q=patch(i+1,j,b,v);
                if(j)f.quad(7,c,d,q,p);
                c=p;d=q;
            }
        }
    }
    void drum(){
        const float base=7.46f;
        auto band=[&](float low,float r,float high,float R,int slices,
                      float u,float v,float U,float W,V tint,int tex=7){
            for(int i=0;i<slices;i++){
                auto pt=[&](int id,float y,float d,float s,float q){
                    float a=(id-.5f)*PI*2/slices+.169f;
                    V ray{sinf(a),0,-cosf(a)},p=axis+ray*d+V(0,y,0);
                    float gain=.594f+.63f*smooth(-.79f,.47f,dot(ray,light))+.19f*sat(r-R);
                    return P(p,s/1672.f,q/941.f,tint*gain);
                };
                f.quad(tex,pt(i,low,r,u,W),pt(i+1,low,r,U,W),
                         pt(i+1,high,R,U,v),pt(i,high,R,u,v));
            }
        };
        V shade{.81,.82,.91},warm{1.04,1.01,1.01};
        // An inner drum behind the cornice removes bright pinholes where
        // the carved twelve-sided panels meet the round moulding above.
        band(-15,7.48,.08,7.36,64,1482,746,1534,758,shade*.52f);
        band(-4.59,7.65,-4.15,7.68,36,1482,746,1534,758,shade*.73f);
        band(-2.47,7.68,-2.06,7.68,36,1482,746,1534,758,shade*.81f);
        band(-5.1,7.95,-4.96,8.11,24,1482,868,1554,881,shade);
        band(-4.96,8.11,-4.71,8.11,24,1482,868,1554,881,warm);
        band(-4.71,8.11,-4.5,7.97,24,1482,868,1554,881,warm);
        band(-4.5,7.97,-4.37,8.01,24,1482,868,1554,881,shade);
        band(-4.37,8.01,-2.29,8.01,12,1360,784,1551,861,warm);
        band(-2.29,8.01,-2.10,8.11,24,1482,868,1554,881,shade);
        band(-2.10,8.11,-2.01,8.19,24,1482,868,1554,881,warm);
        band(-2.01,8.19,-1.81,8.18,32,1475,765,1566,772,shade);
        band(-1.81,8.18,-1.71,8.23,32,1482,868,1554,881,shade);
        band(-1.71,8.23,-1.54,8.31,32,1482,868,1554,881,warm);
        band(-1.54,8.31,-1.44,8.13,32,1482,868,1554,881,warm*1.27f);
        band(-1.44,8.13,-.79,8.13,24,1452,739,1531,753,warm);
        band(-.79,8.13,-.71,8.17,32,1482,868,1554,881,warm);
        band(-.71,8.17,-.54,7.80,32,1482,868,1554,881,warm*1.32f);
        band(-.54,7.80,-.37,7.65,64,1482,868,1554,881,shade);
        band(-.37,7.65,.02,base,36,1504,713,1560,721,warm);
        band(.02,base,.078,7.34,64,1482,868,1554,881,shade);
        band(-5.71,7.87,-5.05,7.87,24,1482,868,1554,881,warm);
        band(-5.96,7.94,-5.71,7.91,12,1023,257,1168,266,warm,5);
        band(-6.42,7.88,-5.96,7.94,12,1026,264,1167,281,warm,5);
        band(-14,7.84,-6.42,7.88,12,985,289,1194,477,warm,5);
        // Pier reliefs and the row of urn finials on the crown.
        for(int j=0;j<12;j++){
            float a=(j-.5f)*PI/6+.169f;
            V d{sinf(a),0,-cosf(a)},right{cosf(a),0,sinf(a)};
            V p=axis+d*8.18f;
            V lightShade=warm*(.68f+.5f*sat(dot(d,light)));
            f.rect(7,p-right*.54+V(0,-2,0),p+right*.54+V(0,-2,0),
                    p+right*.54+V(0,-4.7,0),p-right*.54+V(0,-4.7,0),
                    1293.f/1672,758.f/941,1344.f/1672,851.f/941,lightShade);
            V l{0,1,0};
            for(int s:{-1,1}){
                V c=p+right*(s*.538f);
                f.rect(7,c-l*2.03,c-l*2.03-d*.53,c-l*4.61-d*.53,c-l*4.61,
                    .774,.8,.797,.89,lightShade*.76f);
            }
            auto cap=[&](float y,float r,float h,float v,float b){
                V x=p+d*(r-.45f)+l*y;
                f.rect(7,x-right*r,x+right*r,x+right*r-l*h,x-right*r-l*h,
                      1488.f/1672,v/941,1553.f/1672,b/941,lightShade);
                for(int dir:{-1,1}){
                    V a=x+right*(dir*r);
                    f.rect(7,a,a-d*.75,a-d*.75-l*h,a-l*h,
                      1488.f/1672,v/941,1553.f/1672,b/941,lightShade*(dir<0?1.24f:.72f));
                }
                f.rect(7,x-right*r,x+right*r,x+right*r-d*.75,x-right*r-d*.75,
                      1488.f/1672,868.f/941,1553.f/1672,879.f/941,lightShade*1.38f);
            };
            cap(-4.51,.59,.178,869,881);
            cap(-4.69,.71,.138,765,777);
            cap(-2.03,.58,.168,869,882);
            cap(-1.84,.65,.19,738,756);
            cap(-1.67,.69,.17,865,881);
            cap(-1.54,.67,.14,865,881);
            cap(-1.31,.58,.23,741,753);
            lathe(p-d*.37f,{{-.71,.22},{-.5,.32},{-.46,.32},{-.42,.29},{-.36,.23},
                {-.33,.24},{-.3,.24},{-.24,.12},{-.17,.11},{-.14,.13},{-.09,.18},{-.05,.2},
                {.074,.20},{.133,.154},{.15,.208},{.171,.21},{.18,.17},{.20,.16},
                {.24,.11},{.251,.05},{.28,.083},{.33,.079},{.41,.001}},V(.79,.594,.412),.16f,34,.084f);
        }
    }
    void draw(){
        float a=path;
        V eye{18.48f-18.48f*a,26.5f+15.5f*(1.f-sq(1.f-.78f*a))/.9516f,24.f*(1-a*a*.43f-a*.57f)};
        f.camera(eye,eye+V(-.021f*(1.f-a),-.262f+.007f*a,1),68.431f);
        copper();drum();panorama();
        f.glow(.088f*f.w,.036f*f.h,.26f*f.w,.22f*f.w,V(1,.63,.28),.16f);
        birds(3,-.096f,.208f,.063f,true);
        // Small catches of sun on the outer harbour.
        for(int i=0;i<450;i++){
            float u=hash1(12*i+754),v=hash1(12*i+839);
            float x=132+160*(u-.5f),y=180+197*v;
            V ray=unit(V(0,tilt,1));
            V sky=cross(ray,{1,0,0});
            V far=V(0,42,0)+(ray+V((x-836)/1229,0,0)+sky*((470-y)/1229))*995.f;
            V o=f.project(far);
            if(o.x<0||o.x>f.w||o.y<0||o.y>f.h)continue;
            float k=smooth(.81f,1.f,sinf(i*37.1f+t*(8+hash1(i)*11)));
            if(k>0)f.glow(o.x,o.y,.0034f*f.w,.0012f*f.h,{1,.85,.4},k*.73f);
        }
    }
};
}
inline void aerial(Film& f,float t){westward::Outlook(f,t).draw();}
