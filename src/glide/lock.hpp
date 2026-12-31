#pragma once
#include "production.hpp"
// A different angle on the very same model steamer as the overview. The
// coordinates below are in the shipbuilder's units of the earlier shot.
namespace miraflores {
constexpr float tau=2*PI;
inline float sq(float x){return x*x;}
inline P photo(V pos,float u,float v,V k={1,1,1}){
    return P(pos,u/1672.f,v/941.f,k);
}
inline V brightness(float v){return V(v,v,v);}
struct Vessel {
    Film &f;
    V T;
    float t;
    void tri(V a,V b,V c,V color){
        V k=color/255;
        f.tri(0,{a+T,0,0,k},{b+T,0,0,k},{c+T,0,0,k});
    }
    void quad(V a,V b,V c,V d,V color){
        if(color.x>117&&color.y>97&&a.y>15&&fabsf(a.y-b.y)<.6f&&fabsf(c.y-d.y)<.6f&&fabsf(a.y-c.y)<.6f){
            // Grain and slight variation in the paint on horizontal surfaces
            V q=color/255;
            auto teak=[&](V p){
                float u=p.x*.8f,v=p.z*.24f;
                return photo(p+T,866+u*.5f,745+v,V(1.06f,1.152f,1.23f)*q);
            };
            f.quad(12,teak(a),teak(b),teak(c),teak(d));
        }else f.rect(0,a+T,b+T,c+T,d+T,0,0,1,1,color/255);
    }
    void wire(V a,V b,float thickness,V col){
        V w=unit(cross(a+T-f.origin,b-a))*(thickness*.5f);
        quad(a-w,a+w,b+w,b-w,col);
    }
    void cabin(float x,float y,float z,float w,float h,float len,V col,V roof){
        V a={x-w,y,z-len},b={x+w,y,z-len},c={x+w,y,z+len},d={x-w,y,z+len};
        V A={a.x,y+h,a.z},B={b.x,y+h,b.z},C={c.x,y+h,c.z},D={d.x,y+h,d.z};
        quad(a,b,B,A,col*.75f);quad(a,d,D,A,col*.97f);quad(b,c,C,B,col*.47f);
        quad(c,d,D,C,col*.75f);quad(A,B,C,D,roof);
    }
    void cylinder(float x,float y,float z,float r,float h,V base,V top){
        for(int j=0;j<20;j++){
            float a=j*tau/20,b=(j+1)*tau/20;
            V A{x+r*std::cos(a),y,z+r*std::sin(a)},B{x+r*std::cos(b),y,z+r*std::sin(b)};
            V C{B.x,y+h,B.z},D{A.x,y+h,A.z};
            float l=.59f+.52f*std::max(0.f,-std::cos(a)*.82f+std::sin(a)*.57f);
            quad(A,B,C,D,base*l);tri(C,D,{x,y+h,z},top);
        }
    }
    void build(){
        V ivory{247,228,194},wood{200,156,114},rail{214,192,155},iron{37,35,31},dark{14,19,20};
        constexpr int steps=44;
        auto width=[](float u){
            // Elliptical fantail, parallel midbody, narrow, raked bow.
            return 24.5f*std::sqrt(std::max(0.f,1-std::pow(std::max(0.f,1-u/.31f),2.f)))
                *(1-.987f*std::pow(std::max(0.f,(u-.617f)/.383f),1.67f));
        };
        for(int side:{-1,1}){
            auto point=[&](int i,float level,float scale){
                float u=(float)i/steps;
                return V{side*width(u)*scale,level+std::max(0.f,level/16.f)*(4*std::pow(u,7.f)+2*std::pow(1-u,8.f)),(2*u-1)*130*(.958f+.042f*level/16.f)};
            };
            for(int i=0;i<steps;i++){
                auto layer=[&](float y,float y2,float w,float w2,V color){
                    quad(point(i,y,w),point(i+1,y,w),point(i+1,y2,w2),point(i,y2,w2),color);
                };
                float shade=side<0?.91f:.60f;
                layer(0,1.55f,.91f,.933f,{75,40,28});
                layer(1.55f,6.3f,.933f,.958f,V{29,35,39}*shade);
                layer(6.3f,10.4f,.958f,.98f,V{37,45,49}*shade);
                layer(10.4f,15,.98f,1,V{40,46,47}*shade);
                layer(13.6f,14.2f,1,1,wood*.68f);
                if(i>7&&i<35&&i%2==1){
                    V p=point(i,11.92f,1.f);
                    V r=unit(point(i+1,11.92f,1.f)-p);
                    V n=unit(cross(r,V(0,1,0)))*(-side);
                    p=p+n*.24f;
                    for(int j=0;j<10;j++){
                        float a=tau*j/10,b=tau*(j+1)/10;
                        V d1=r*cosf(a)+V(0,sinf(a),0),d2=r*cosf(b)+V(0,sinf(b),0);
                        tri(p,p+d1*1.12f,p+d2*1.12f,rail*.77f);
                        tri(p+n*.07f,p+d1*.78f+n*.07f,p+d2*.78f+n*.07f,dark);
                    }
                }
                layer(15,16,1,1,rail*.85f);
                quad(point(i,16,0),point(i,16,1),point(i+1,16,1),point(i+1,16,0),wood*(1.02f+.035f*(i%2)));
                wire(point(i,18.6f,1),point(i+1,18.6f,1),.82f,rail);
                if(i%2==0)wire(point(i,16,1),point(i,18.6f,1),.69f,iron);
            }
        }
        for(int sign:{-1,1}){
            float s=sign;
            for(float z:{-93.f,-84.f,-54.f,-43.f,58.f,67.f}){
                V at{s*14,16.4,z};
                wire(at,at+V(0,2,0),1.5f,iron);
                wire(at+V(0,2,-.65),at+V(0,2,.65),1.15f,rail);
            }
            for(int j=0;j<18;j++){
                float u=j/17.f;
                float q=.12f+u*.725f;
                float v=(2*q-1)*130;
                V p{width(q)*s*.997f,16.4,v};
                V a=p+V(0,3.1,0);
                wire(p,a,.48f,rail);
                if(j>0){
                    float old=q-.725f/17;
                    wire(p+V(0,1.55,0),V(width(old)*s*.997f,17.95,(2*old-1)*130),.45f,iron);
                }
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
                    V A{x+3.7f*std::cos(a),30,z+10*std::sin(a)},B{x+3.7f*std::cos(b),30,z+10*std::sin(b)};
                    tri(A,B,{x,31,z},ivory*.94f);tri(A,B,{x,24,z},rail*.72f);
                }
            }
        }
        for(int sign:{-1,1}){
            float s=sign;
            // Windows, eyebrow strip, rail uprights, derricks and hatch edges
            for(int i=-4;i<=4;i++){
                float v=7*i+4.f;
                cabin(17.13f*s,19,v,.18f,3.24f,1.99f,iron,dark);
                cabin(17.29f*s,19.6f,v,.175f,2.5f,1.4f,V(43,70,77),iron);
                wire({18*s,25,v-3},{18*s,31,v-3},.58f,rail);
            }
            wire({18*s,31,-27},{18*s,31,29},.72f,ivory);
            for(int i=-2;i<=2;i++){
                cabin(18.08f*s,36,20+3.8f*i,.14f,2.9f,1.31f,dark,iron);
                cabin(11.64f*s,28,7+7.53f*i,.24f,3.8f,1.53f,iron,rail);
                cabin(6.52f*i,36,31.11f,2.23f,2.78f,.12f,dark,iron);
            }
            for(float z:{-69.f,75.f}){
                wire({15*s,17,z+6},{0,53,z},.62f,iron);
                wire({0,45,z},{14*s,48,z-8},.81f,rail);
                wire({14*s,48,z-8},{0,57,z},.42f,dark);
                wire({14*s,48,z-8},{14*s,26,z-8},.48f,dark);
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
        wire({0,17,-121},{0,36,-132},1.56f,rail);
        for(int i=0;i<8;i++){
            auto flag=[&](int k,float j){
                float u=k*.125f;
                return V(-6*u+1.9f*u*sinf(11*t+7*u),36-j-.92f*u,-132-11*u+.42f*u*sinf(13*t+4*u));
            };
            for(int j=0;j<7;j++)quad(flag(i,j),flag(i+1,j),flag(i+1,j+1),flag(i,j+1),
                j<4&&i<4?V(39,50,69):j%2?ivory:V(169,56,37));
        }
    }
};
// Low masonry, railway guides, painted-metal hoists and miniature navigation
// lights. Density and spacing follow the working exhibit in plate twelve.
struct Chamber: Set {
    Chamber(Film& image, float progress):Set(image,progress,4.65f){}
    V white={.91,.832,.69},iron={.192,.175,.143};
    void strip(V a,V b,V c,V d,float u,float v,float U,float W,V hue){
        f.quad(12,photo(a,u,v,hue),photo(b,U,v,hue),photo(c,U,W,hue),photo(d,u,W,hue));
    }
    void post(float x,float z,int sign){
        V at{x,20,z};
        lathe(at,{{0,4.4},{2.5,4.4},{3.5,2.7},{6,2.1},{32,1.74},{33,1.95},{34,1.63}},white,.17f,18);
        solidBox(at+V(-2,31,-14),at+V(2,33,14),white);
        for(int i:{-1,1}){
            V k=at+V(0,23,11*i);
            lathe(k,{{0,2.5},{1,2.5},{1.6,2},{5.3,2},{6,2.5},{7,2.5},{8,1}},iron,.17f,14);
            lathe(k,{{8,2.3},{10.8,2.25},{12,.1}},white,.14f,14);
        }
        V m{x,20.1f,z},n{x+(sign==1?19:9),20.1f,z+(sign==1?12:6)};
        V dark={.49,.45,.38};
        f.rect(0,m+V(-.9,0,.9),m+V(.9,0,-.9),n+V(.9,0,-.9),n+V(-.9,0,.9),0,0,1,1,dark);
        if(sign==1)f.rect(0,n+V(.82,0,10),n+V(-.82,0,10),n+V(-.82,0,-11),n+V(.82,0,-11),0,0,1,1,dark);
    }
    void beacon(float z){
        // A little white tower on the bank, matching the model beacons.
        V at{173,15,z};
        V stone{.78f,.697f,.588f};
        lathe(at,{{0,12},{10,12},{11,10},{13,10},{14,9},{30,7},{31,8},
          {32,8},{35,12},{36,12},{37,7}},stone,.096f,24);
        lathe(at,{{37,7},{47,7},{48,7}},iron*.94f,.17f,18);
        for(int j=0;j<10;j++){
            V p=at+V(7*cosf(tau*j/10),36,7*sinf(tau*j/10));
            line(p,p+V(0,12,0),.76f,white);
        }
        lathe(at,{{47,9},{48,9.5},{49,9.5},{54,2},{55,2},{56,.12f}},white,.14f,24);
        lathe(at,{{55,1.4f},{58,1.55f},{59,.08f}},V(.72,.203,.09),.26f,12);
        solidBox(at+V(-11,11,-2),at+V(-9,23,2),iron);
    }
    void concrete(){
        beacon(297);
        for(int side:{-1,1}){
            for(int j=-4;j<=4;j++){
                float z=180*j;
                if(side>0)continue;
                float a=side*123,b=side*650;
                strip({a,-.05f,z},{a,-.05f,z+180},{b,-.05f,z+180},{b,-.05f,z},730,876,804,911,brightness(.82f));
                float x=-249;
                strip({x,20,z},{x,20,z+180},{x,-3,z+180},{x,-3,z},738,578,773,644,brightness(.78f));
                strip({x,20,z},{x,20,z+180},{x-59,20,z+180},{x-59,20,z},856,751,874,786,brightness(.9f));
                solidBox({x-2,20,z},{x,20.72f,z+180},iron);
            }
        }
        for(int side:{1,-1}){
            float x=side*66, b=side*124;
            for(int i=-8;i<=8;i++){
                float z=90*i;
                float shade=.80f+.10f*hash1(i+127);
                strip({x,20,z},{x,20,z+90},{x,-3,z+90},{x,-3,z},738,578,773,644,
                      brightness(shade*(side>0?1.04f:.75f)));
                strip({x,20,z},{x,20,z+90},{b,20,z+90},{b,20,z},856,751,874,786,
                      brightness(.9f+.055f*hash1(601+i)));
                float r=side*65;
                auto band=[&](float p,float q,float y,float h,V col){
                    if(p>q)std::swap(p,q);
                    solidBox({p,y,z},{q,h,z+89.95f},col);
                };
                band(r,x,10,13,iron);
                band(r,x,.11f,2,V(.153,.146,.121));
                band(r,x,16,20.12f,white*.75f);
                band(x,side*68,20.14f,21,V(.185,.152,.12));
                band(side*71,side*72,20.1f,20.42f,V(.47,.393,.322));
                band(side*98,side*99,20.1f,20.22f,V(.64,.594,.508));
                band(side*121,side*124,20.07f,21,white);
                strip({b,21,z},{b,21,z+90},{b,-13,z+90},{b,-13,z},738,578,773,644,brightness(.74f));
                if(i%2==0)post(77*side,z+36,side);
                lathe({69.f*side,20.4,z+24},{{0,1.13},{2.73,1.2},{3,1.83},{4,1.83},{4.15f,.04f}},iron,.17f,9);
                if(side==1){
                    line({68,21,z},{68,21,z+90},.38f,white);
                    line({123,21,z},{123,21,z+90},.41f,white);
                }
            }
        }
        for(int side:{-1,1}){
            V a{66.f*side,-2,697}, b{0,-2,667},top{0,34,0};
            strip(a+top,b+top,b,a,741,577,777,644,brightness(.85f));
            line(a+top,b+top,1.44f,iron);
            line(a+top+V(0,-3,0),b+top+V(0,-3,0),1.23f,white);
            line(a,b+top,.88f,white*.63f);
        }
    }
    void land(){
        // Sculpted tableland behind the lock and a far cloth drape of forest.
        for(int j=-5;j<9;j++) {
            float a=334*j,b=a+334;
            float u0=(j&1)?22:385,u1=407-u0;
            strip({588,468,a},{588,468,b},{588,-18,b},{588,-18,a},u0,232,u1,693,brightness(.86f));
        }
        strip({-135,420,868},{605,420,868},{605,-63,868},{-135,-63,868},22,239,384,692,brightness(.87f));
        // The nearer bank is a soft turf surface, broken by handmade bushes.
        for(int i=0;i<10;i++)for(int j=-9;j<=10;j++){
            float x=123+53*i,z=116*j;
            V w0=V(x+26,23,z+58)-f.origin;
            if(dot(w0,f.front)<-85||fabsf(dot(w0,f.right))>94+.61f*dot(w0,f.front))continue;
            auto soil=[&](int a,int b){
                float u=.20f*a,v=.20f*b;
                float X=x+53*u,Z=z+116*v;
                float st=smooth(124,262,X);
                float Y=17+(23+10*sinf(.018f*Z+.012f*X)+4*sinf(.022f*X+.039f*Z))*st;
                float light=(.9f+.11f*sinf(.024f*X+.022f*Z)+.085f*sinf(.041f*Z-.052f*X));
                light*=1-.27f*st;
                light*=1.f-.44f*smooth(35,3,sqrtf(sq(X-184)+sq(Z-303)));
                float U=1140+71*((i&1)?1-u:u);
                float W=704+56*((j&1)?1-v:v);
                return photo({X,Y,Z},U,W,brightness(light));
            };
            P row[9];
            for(int a=0;a<=5;a++){
                P last;
                for(int b=0;b<=5;b++){
                    P p=soil(a,b);
                    if(a&&b)f.quad(12,last,row[b],p,row[b-1]);
                    last=row[b];row[b]=p;
                }
            }
        }
        for(int i=0;i<107;i++){
            int key=i*53+1833;
            V ctr{197+hash1(key)*292,24,-690+hash1(key+1)*1792};
            float r=27+48*hash1(key+2);
            if(dot(ctr-f.origin,f.front)<-r||fabsf(dot(ctr-f.origin,f.right))>.72f*dot(ctr-f.origin,f.front)+1.65f*r)continue;
            float h=r*(.62f+.48f*hash1(key+3));
            auto w=[&](int a,int b){
                float u=(a-4)*.25f,v=(b-4)*.25f;
                float q=sat(1.f-.78f*(u*u+v*v));
                float height=q*(h+16*hash1(key+a*17+b));
                float gain=(.53f+.54f*q+.26f*hash1(key+b*146+a))*(1-.36f*u);
                return photo(ctr+V(r*u,height-16,r*v),185+hash1(key+4)*80+u*70,
                             362+hash1(key+5)*146+v*70,brightness(gain));
            };
            for(int a=0;a<8;a++)for(int b=0;b<8;b++)
                f.quad(12,w(a,b),w(a+1,b),w(a+1,b+1),w(a,b+1));
            // Small textured tufts break up coarse foliage silhouettes.
            for(int n=0;n<28;n++){
                int s=key+861*n;
                float angle=tau*hash1(s+13);
                float d=.956f*hash1(s+14);
                V ctr2=ctr+V(d*r*sinf(angle),h*(1-d*d*.93f)-10,d*r*cosf(angle));
                float area=4+12*hash1(s+121);
                float U=90+192*hash1(s+12),W=367+167*hash1(s+33);
                V tint=V(.85,.94,.87)*(.82f+.76f*hash1(s+20)-.38f*sinf(angle));
                auto p=[&](float x,float y){
                    V world=ctr2+V(.37f*x-.64f*y,y,x)*area;
                    return photo(world,U+x*35,W-y*31,tint*(.7f+.30f*y));
                };
                f.quad(12,p(-1,-.42),p(-.33,1),p(.97,.39),p(.57,-1));
            }
        }
    }
};
inline V get(const unsigned char* p){return V(p[0],p[1],p[2]);}
// Ship-local shadow map, rendered from the sun and sampled under the real
// camera. The map is rigidly attached to the moving miniature so thin rigging
// casts a consistent shadow instead of slipping across a second sampling grid.
void sunlight(Film& f,Vessel &boat){
    Film rays(615,280);
    V c=boat.T+V(0,21,0);
    rays.camera(c+V(-395,625,-197),c,24.7f);
    Vessel shell{rays,boat.T,boat.t};
    shell.build();
    V lo=f.project(c);
    int div=f.w/3;
    for(int y=max(0,int(lo.y)-div);y<min(f.h,int(lo.y)+div);y++){
        V step=f.right/f.focal;
        V axis=f.front+f.up*((.5f*f.h-y-.5f)/f.focal)+step*(.5f-.5f*f.w);
        for(int x=max(0,int(lo.x)-div);x<min(f.w,int(lo.x)+div);x++){
            int n=y*f.w+x;
            V offset=(axis+step*x)/max(f.depth[n],.00001f),p=f.origin+offset;
            if(fabsf(p.x)>58||fabsf(p.z-boat.T.z)>159)continue;
            V light=rays.project(p);
            int i=int(light.x-.5f),j=int(light.y-.5f);
            if(i<1||i>=rays.w-1||j<1||j>=rays.h-1)continue;
            float u=light.x-.5f-i,v=light.y-.5f-j;
            const float* shadow=&rays.depth[j*rays.w+i];
            float threshold=1.f/(light.z-.72f);
            float alpha=mix(mix(shadow[0]>threshold,shadow[1]>threshold,u),
                            mix(shadow[rays.w]>threshold,shadow[rays.w+1]>threshold,u),v);
            if(alpha>.003f){
                auto dst=&f.rgb[3*n];
                V k=mix(V(1,1,1),V(.58,.645,.776),alpha*(p.y<.15f?.47f:1.f));
                putRGB(dst,get(dst)*k);
            }
        }
    }
}
// Very shallow focus at the edges of a physical miniature. Horizontal and
// vertical box blur are blended with the sharp image according to the focus.
void thinLens(Film& f,V center){
    int radius=max(1,int(f.w*.0034f)),w=f.w,h=f.h;
    float inv=1.f/(2*radius+1);
    float z=f.project(center).z;
    std::vector<unsigned char> line(f.rgb.size());
    for(int y=0;y<h;y++){
        if(y>.34f*h&&y<.70f*h)continue;
        const auto* row=f.rgb.data()+y*w*3;
        V sum;
        for(int i=0;i<2*radius;i++)sum=sum+get(row+3*i);
        for(int i=radius;i<w-radius;i++){
            sum=sum+get(row+3*(i+radius));
            putRGB(&line[3*(y*w+i)],sum*inv);
            sum=sum-get(row+3*(i-radius));
        }
    }
    std::vector<V> acc(w);
    for(int j=0;j<2*radius;j++)
        for(int i=radius;i<w-radius;i++)acc[i]=acc[i]+get(&line[3*(j*w+i)]);
    for(int y=radius;y<h-radius;y++){
        if(y>.337f*h&&y<.719f*h){
            y=int(.719f*h);
            std::fill(acc.begin(),acc.end(),V());
            for(int j=-radius;j<radius;++j)
              for(int i=radius;i<w-radius;++i)acc[i]=acc[i]+get(&line[3*((j+y)*w+i)]);
        }
        float amt=max(smooth(.32f,.02f,y/float(h)),smooth(.73f,.998f,y/float(h)));
        for(int x=radius;x<w-radius;x++){
            int n=y*w+x;

            acc[x]=acc[x]+get(&line[3*(n+radius*w)]);
            if(amt>0){
                auto* color=&f.rgb[3*n];
                float amount=amt*(.51f+.44f*smooth(.10f,.38f,fabsf(f.depth[n]*z-1.f)));
                putRGB(color,mix(get(color),acc[x]*inv,amount));
            }
            acc[x]=acc[x]-get(&line[3*(n-radius*w)]);
        }
    }
    // Extend the blurred colour right to the image boundary.
    for(int j=0;j<radius;j++){
        std::copy_n(&f.rgb[3*radius*w],3*w,&f.rgb[j*3*w]);
        std::copy_n(&f.rgb[3*(h-radius-1)*w],3*w,&f.rgb[(h-j-1)*3*w]);
    }
    for(int j=0;j<h;j++){
        for(int i=0;i<radius;i++){
            auto* row=&f.rgb[j*w*3];
            std::copy_n(row+3*radius,3,row+3*i);
            std::copy_n(row+3*(w-radius-1),3,row+3*(w-1-i));
        }
    }
}
void water(Film& f,Vessel &boat,float t){
    // Draw an inverted-camera view of the entire vessel. Sample the
    // reflection from rays through a rippled surface in world space.
    auto mirror=[&](){
        f.origin.y=-f.origin.y;f.front.y=-f.front.y;
        f.right.y=-f.right.y;f.up.y=-f.up.y;
    };
    mirror();boat.build();mirror();
    auto reflection=std::move(f.rgb);
    f.rgb.resize(f.w*f.h*3);
    std::fill(f.depth.begin(),f.depth.end(),0.f);
    const float size=f.w/1920.f;
    int w=f.w,h=f.h;
    V r=f.right/f.focal;
    for(int y=0;y<h;y++){
        V base=f.front+f.up*((.5f*h-y-.5f)/f.focal)+r*(.5f-.5f*w);
        if(base.y>=-.00001f)continue;
        float distance=-f.origin.y/base.y;
        V axis=f.origin+base*distance, step=r*distance;
        if (distance>1505.f)continue;
        // The canal walls occupy most of these rows, so skip hidden water.
        if(fabsf(axis.x)>68.f&&fabsf(axis.x+step.x*w)>68.f&&axis.x*(axis.x+step.x*w)>0)continue;
        int i0=0,i1=w-1;
        if(fabsf(step.x)>1.e-5f){
            float a=(-67-axis.x)/step.x,b=(67-axis.x)/step.x;
            if(a>b)std::swap(a,b);
            i0=max(0,int(a));i1=min(w-1,int(b)+1);
        }
        for(int i=i0;i<=i1;i++){
            float x=axis.x+i*step.x,z=axis.z+i*step.z-boat.T.z;
            if(fabsf(x)>68)continue;
            float arc=fabsf(x),dwall=66-arc;
            float breeze=.65f*sinf(.225f*x+.46f*z-19.2f*t)+.62f*sinf(.498f*x-.248f*z+12.7f*t)
                +.29f*sinf(1.1f*z+.28f*x-35*t);
            float wake=smooth(0,25,-z-94)*smooth(315,20,-z-94);
            float bend=1.85f*sinf(.18f*z-9*t);
            float wakeCrest=smooth(5.5f,0,fabsf(arc-17+.113f*(z+95)-bend));
            float broken=smooth(17,0,arc-4)*(.23f+.47f*sq(sinf(.41f*z+.25f*x-29*t)));
            float bow=smooth(2.6f,0,fabsf(arc-24.8f*smooth(0,86,130-z)-3))*smooth(130,117,z)*smooth(-92,48,z);
            float froth=.38f*wake*(wakeCrest+.82f*broken)+.27f*bow;
            float shade=smooth(1.39f,.84f,sq((x-7)/36)+sq((z+5)/146));
            V water=mix(V(49,87,88),V(69,107,106),smooth(-65,60,x));
            water=water*((.895f+.037f*breeze-.31f*shade)*(.46f+.54f*smooth(0,20,dwall)));
            float wobble=(1+2.4f*froth)*size;
            int px=int(i+wobble*(4.18f*breeze+1.48f*sinf(1.62f*z+.74f*x-15*t)));
            int py=int(y+wobble*(3.22f*sinf(.84f*x+.254f*z-11*t)+.67f*breeze));
            if(px>=2&&px<w-2&&py>=1&&py<h-1){
                auto p=&reflection[(py*w+px)*3];
                V light=get(p)+get(p+6)+get(p-6);
                if(light.x>0||light.y>0)water=water*.43f+light*.101f;
            }
            int index=y*w+i;
            f.depth[index]=1.f/distance;
            putRGB(&f.rgb[index*3],mix(water,V(211,226,208),froth*(.83f+.27f*breeze)));
        }
    }
}
}
inline void lockFlight(Film& f,float t){
    using namespace miraflores;
    float q=.6f*t+.4f*smooth(0,1,t);
    V center{0,0,-185+370*t};
    float theta=.798f+1.329f*q,radius=343-66*q;
    V eye=center+V(-radius*sinf(theta),211-39*q,-radius*cosf(theta));
    f.camera(eye,center+V(0,22,0),61.8f);
    Vessel boat{f,center,t};
    Chamber canal(f,t);
    water(f,boat,t);
    boat.build();
    canal.concrete();
    canal.land();
    sunlight(f,boat);
    canal.glitter(529,0,124,1080,1400);
    thinLens(f,center+V(0,24,0));
}
