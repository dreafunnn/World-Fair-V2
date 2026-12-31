#pragma once
// Santa Fe observation car. Distances are scenic-stage estimates in metres.
// Keep the real foreground on the near side of the wide painted cyclorama.
namespace santa_fe {
struct Rock {
    V centre; V size;
    float rake; int type, seed;
};
struct Edge { float x,y; };
static const V key = unit({.72f,.70f,-.24f});
struct Stage {
    Film& f;
    float t;
    V eye;
    bool fullSet=false;
    Stage(Film &film,float time) : f(film), t(time) {}
    // Horizon cloth and two sculpted wings. The upper edges of the wings
    // follow the two talus outlines in the observation car reference.
    void panorama(){
        auto cloth=[](float u,float v) {
            const float a=(u-.5f)*2;
            const float z=59.f-8.3f*a*a-7.f*smooth(.35f,.82f,v);
            return P({(u-.5f)*102,1.35f+(.339f-v)*58.7f,z},u,v);
        };
        for(int i=0;i<96;i++)for(int j=0;j<36;j++){
            float u=i/96.f, v=j/36.f,du=1/96.f,dv=1/36.f;
            f.quad(15,cloth(u,v),cloth(u+du,v),cloth(u+du,v+dv),cloth(u,v+dv));
        }
        constexpr Edge left[]={{318,132},{334,135},{351,148},{398,159},{436,161},{470,175},{485,190},{493,214},{532,225},{566,237},{604,250},{616,284},{629,320},{636,353},{641,390},{644,424}};
        constexpr Edge right[]={{1200,503},{1227,472},{1245,467},{1260,439},{1281,432},{1327,425},{1338,394},{1377,363},{1404,345},{1423,317},{1461,294},{1479,268},{1489,259},{1513,221},{1530,218},{1557,193},{1549,178},{1583,150},{1618,145},{1671,132}};
        auto wing=[&](const Edge* profile,int count,bool leftWall){
            auto point=[&](int i,int k,int j){
                const float w=k*.2f;
                float u=mix(profile[i].x,profile[i+1].x,w);
                float v=mix(profile[i].y,profile[i+1].y,w);
                float q=j*.05f;
                float h=sinf(u*.073f)*.5f+.5f*sinf(u*.197f);
                float x=leftWall ? -7.88f-.0357f*(644-u)+q*1.96f : 6.57f+.021f*(u-1200)-1.16f*q;
                float z=13.5f+.055f*h-1.24f*q-.08f*sinf(q*5.f);
                float limit=leftWall?618.f:642.f;
                float textY=mix(v+(leftWall?12:15),limit,q);
                float y=.0155f*((leftWall?341:510)-textY)-.86f+.034f*h;
                if(leftWall)u+=max(0.f,430-u)*smooth(244.f,342.f,textY);
                // The texture on the forward-facing talus is held just inside its rock silhouette.
                return P({x,y,z},u/1672.f,textY/941.f,{1.01f-.12f*q,.991f-.09f*q,1.012f-.062f*q});
            };
            for(int i=0;i<count-1;i++)for(int k=0;k<5;k++)for(int j=0;j<20;j++)
                f.quad(14,point(i,k,j),point(i,k+1,j),point(i,k+1,j+1),point(i,k,j+1));
        };
        wing(left,sizeof(left)/sizeof(Edge),true);
        wing(right,sizeof(right)/sizeof(Edge),false);
    }
    // Layered sandstone. Irregular rims and bands of undercut rock follow
    // the slight rake of each block. Texture wraps onto the chipped sides.
    void sandstone(const Rock &r){
        const float a=cosf(r.rake),b=sinf(r.rake);
        auto rotate=[&](V p){return V(p.x*a+p.z*b,p.y,p.z*a-p.x*b);};
        const int seed=r.seed;
        const float k=hash1(seed+114), m=hash1(seed+44);
        // Local rock chips scanned from the foreground of each scene.
        static const int swatch[][5]={{15,85,707,493,916},{15,1079,849,1370,934},{14,1383,659,1486,802},{15,250,704,567,857},{15,545,279,678,378}};
        auto patch=swatch[r.type];
        const int count=r.size.x>.51f ? 24:9;
        const int rows=count==24?10:4;
        P row[2][38];
        auto vert=[&](int i,int j){
            float t=i*(2*PI/count);
            float u=cosf(t),v=sinf(t);
            float x=copysignf(sqrtf(fabsf(u)),u),z=copysignf(sqrtf(fabsf(v)),v);
            float q=j/float(rows);
            float angular=1.f+.060f*sinf(3*t+16*k)+.048f*sinf(5*t+11*m)+.030f*cosf(8*t+9*k);
            float crack=.032f*sin(38*q+2*m+sin(3*t))+.018f*cosf(53*q+3*k);
            float scatter=hash1(seed*2197+i*41+j*3);
            float rim=(1.f-q*.22f+.037f*sinf(q*11+3*m)+crack-.105f*smooth(.67f,.85f,q))*(angular+.065f*(scatter-.5f));
            rim*=1.f-smooth(.746f,1.f,q);
            float top=(.07f*sinf(2*t+8*m)+.055f*cosf(4*t+3*k))*(1-smooth(.64f,.95f,q));
            V pole={rim*x+.12f*(k-.5f)*q, 2*std::min(1.f,q/.83f)-1+top+.04f*(scatter-.5f)+.13f*(q>.83f?(q-.83f)/.17f:0.f), rim*z};
            pole.y+=.21f*m*pole.x+.144f*(1-k)*pole.z;
            if(j==rows)pole={.12f*(k-.5f),1.12f,0};
            V pos=r.centre+rotate(pole*r.size);
            V normal=rotate(unit({u*u*u,.19f+.25f*q+smooth(.62f,.84f,q)*4.1f+.10f*sinf(35*q),v*v*v}));
            float light=.813f+.319f*dot(normal,key);
            light*=.58f+.44f*smooth(.0f,.71f,q);
            light*=1+.044f*sinf(q*38+5*k)+.057f*scatter;
            float texx=.5f+.416f*pole.x+.107f*pole.z;
            float texy=.51f-.365f*pole.y+.041f*pole.x-.174f*pole.z;
            if(m>.53f)texx=1-texx;
            return P(pos,mix(patch[1],patch[3],sat(texx))/1672.f,mix(patch[2],patch[4],sat(texy))/941.f,
                 V(.89f+k*.19f,.94f+k*.105f,.97f+k*.09f)*light);
        };
        for(int j=0;j<=rows;j++){
            auto now=row[j&1],prev=row[(j+1)&1];
            for(int i=0;i<count;i++)now[i]=vert(i,j);
            now[count]=now[0];
            if(j)for(int i=0;i<count;i++)
                f.quad(patch[0],prev[i],prev[i+1],now[i+1],now[i]);
        }
    }
    static float floorAt(float x,float z){
        return -.22f-.084f*(z-3.5f)-.12f*sinf(1.4f*x+z)-.055f*sinf(2.5f*x-1.7f*z)-1.26f*smooth(5.2f,8.7f,z);
    }
    struct Contact {float x,z,w,dw,strength;};
    std::vector<Contact> shadows;
    void ledge(){
        auto floorpoint=[&](int i,int j){
            float x=i*.212f,z=j*.211f;
            float h=hash1(i*201+j);
            float v=floorAt(x,z)+.094f*h;
            float val=(.65f+.34f*h)*(.71f+.142f*sinf(x*2.06f+z)+.065f*cosf(3.8f*x-z*4));
            for(auto& s:shadows){
                float u=(x-s.x)/s.w,v=(z-s.z)/s.dw;
                float d=sat(1-u*u-v*v);
                val*=1-d*s.strength;
            }
            return P({x,v,z},.739f+.068f*sinf(i*.67f+.207f*j),.942f+.039f*cosf(.66f*j)+.008f*sinf(i*.64f),V(1,1,1)*val);
        };

        for(int j=0;j<3;j++)for(int i=-10;i<10;i++){
            const int seed=(i+15)*300+j*17;
            const float x=1.49f*i+hash1(seed+4)*.78f;
            const float z=4.22f+j*1.24f+.81f*hash1(seed+2);
            if(!fullSet && fabsf(x-eye.x)>z*1.02f+1.95f)continue;
            float w=.58f+.69f*hash1(seed+6);
            float h=(.175f+.37f*hash1(seed+9))*(1.f+.11f*j);
            int material=hash1(seed+13)<.77f?0:3;
            shadows.push_back({x-.18f,z,w*1.32f,.78f+w*.5f,.29f});
            sandstone({{x,floorAt(x,z)-.09f,z},{w,h,.42f+w*.34f},hash1(seed+8)*1.09f-.54f,material,seed});
        }
        for(int j=0;j<150;j++){
            const int seed=33*j+19;
            const float x=hash1(seed)*22.f-11.f;
            const float z=3.f+hash1(seed+1)*4.7f;
            if(!fullSet && fabsf(x-eye.x)>z*.93f+.32f)continue;
            float w=.051f+.291f*hash1(seed+2)*hash1(seed+6);
            sandstone({{x,floorAt(x,z)+.043f,z},{w,w*.76f,w*.9f},hash1(seed+7),j%4,seed});
        }
        P grid[2][137];
        for(int j=14;j<=44;j++){
           for(int i=-67;i<=66;i++){
               if(!fullSet && fabsf(eye.x-i*.212f)>j*.211f*.94f+.7f) continue;
               auto r=grid[j&1]+(i+67),p=grid[1-(j&1)]+(i+67);
               *r=floorpoint(i,j);
               if(i>-67&&j>14&&(fullSet||fabsf(eye.x-i*.212f)<j*.211f*.94f+.15f)) f.quad(15,p[-1],p[0],r[0],r[-1]);
           }
        }
    }
    // Folded, backlit agave blades with a pale spine along either edge.
    void agave(float x,float z,float length,int seed,int leaves,bool dry=false){
        if(!fullSet && fabsf(x-eye.x)>z+.9f)return;
        V root(x,floorAt(x,z)+.117f,z);
        shadows.push_back({x-.11f*length,z,length*.65f,length*.48f,.78f});
        for(int i=0;i<leaves;i++){
            const int n=seed*151+i*17;
            float az=i*2.39996f+hash1(n)*.71f;
            float k=(i+hash1(n+1))/leaves;
            float tilt=(dry? .25f: .04f)+1.22f*k+.11f*hash1(n+2);
            V axis(sinf(az),0,cosf(az)),side(axis.z,0,-axis.x),up(0,1,0);
            float extent=length*(.82f+.31f*hash1(n+3))*(1-.24f*k);
            float width=length*(.022f+.023f*hash1(n+6))*(dry?.44f:1.f);
            V colour=dry?V(.48f,.34f,.18f):mix(V(.234f,.227f,.175f),V(.47f,.423f,.254f),hash1(n+4));
            if(k>.80f)colour=mix(colour,V(.52f,.342f,.197f),hash1(n+5));
            P rows[2][5];
            for(int j=0;j<=6;j++){
                float t=j/6.f;
                float bend=t*(.13f+.19f*hash1(n+9));
                V along=axis*sinf(tilt+bend)+up*cosf(tilt+bend);
                V normal=up*sinf(tilt+bend)-axis*cosf(tilt+bend);
                V p=root+along*(extent*t)+side*(t*t*(hash1(n+7)-.5f)*.10f*length);
                float w=width*(1-t*t)*(.88f+.26f*sin(PI*t));
                float light=(.4f+.91f*smooth(.03f,.93f,t))*(.82f+.25f*hash1(n+13));
                for(int jx=0;jx<5;jx++){
                    float s=jx==0?-1.f:jx==1?-.918f:jx==2?0:jx==3?.918f:1.f;
                    V nn=unit(normal-side*(s*.56f));
                    V lit=colour*(.77f+.59f*dot(nn,key));
                    if(jx==0||jx==4)lit=mix(lit,V(.98f,.77f,.44f),.54f);
                    if(jx==2)lit=lit*.75f;
                    rows[j&1][jx]=P(p+(side*s+normal*(.31f*fabsf(s)))*w,0,0,lit*light);
                }
                if(j)for(int l=0;l<4;l++)f.quad(0,rows[1-(j&1)][l],rows[1-(j&1)][l+1],rows[j&1][l+1],rows[j&1][l]);
            }
        }
    }
    // The bare snag echoes the photographed dead tree by the ride.
    void snag(float x,float z,float size,int seed){
        if(!fullSet && fabsf(x-eye.x)>z*1.04f+size*.55f)return;
        V root(x,floorAt(x,z)-.08f,z);
        const float ht=size;
        auto trunk=[&](float p){return root+V(.055f*sinf(3.1f*p)+p*.052f+.006f*sinf(23*p),p,.10f*p-.014f*cosf(5*p))*ht;};
        auto branch=[&](auto path, float thick,int keyid,int sides,int segments){
            P ring[2][13];
            for(int j=0;j<=segments;j++){
                float t=j/(float)segments;
                V n=unit(path(t+.001f)-path(t-.001f));
                V axis=unit(cross(n,V(.35f,.18f,1))),next=cross(axis,n);
                V p=path(t)+V(hash1(keyid+j*3)-.5f,0,hash1(keyid+j*7)-.5f)*thick*.38f;
                float radius=thick*powf(1.001f-t,.79f);
                for(int i=0;i<sides;i++){
                    float a=2*PI*i/sides;
                    V norm=axis*cosf(a)+next*sinf(a);
                    V pt=p+norm*(radius*(.69f+.47f*hash1(keyid+i)+.18f*hash1(keyid+j*31+i)));
                    V c=mix(V(.56f,.60f,.67f),V(1.44f,1.49f,1.46f),sat(dot(norm,key)+.15f));
                    float u=(318+97*cosf(a+.6f*t)+30*sinf(13*t))/1672.f;
                    float v=(815-91*t)/941.f;
                    ring[j&1][i]=P(pt,u,v,c);
                }
                ring[j&1][sides]=ring[j&1][0];
                if(j)for(int i=0;i<sides;i++) f.quad(15,ring[j&1][i],ring[j&1][i+1],ring[1-(j&1)][i+1],ring[1-(j&1)][i]);
            }
        };
        branch(trunk,.021f*ht,seed+61,12,32);
        for(int i=0;i<35;i++){
            int k=seed*74+61*i;
            float s=.095f+.848f*(i+hash1(k+71)*1.7f)/35.f;
            float theta=i*2.404f+hash1(k+3)*4.8f;
            bool big=i==5||i==13||i==16||i==22||i==29||i==33;
            if(i==13||i==22)theta=.2f;
            if(i==16||i==29)theta=3.54f;
            float span=(big?(i==13?.366f:.171f+.113f*hash1(k+11)):.011f+.048f*hash1(k+2))*(1-.47f*s)*ht;
            V start=trunk(s),dir(cosf(theta),0,sinf(theta));
            float turn=.126f+hash1(k+7)*.551f;
            auto b=[&](float q){return start+(dir*(q-.306f*q*q+.006f*sinf(16*q))+V(0,.048f*q+turn*q*q*q+.025f*sinf(9*q+k)*q,.053f*sinf(6*q)))*span;};
            branch(b,span*.044f,k,6,10);
            if(big)for(int j=1;j<7;j++){
                V p=b(j/7.f);
                V side(dir.z,0,-dir.x);
                auto tip=[&](float q){return p+(side*(q*(j%2?1.f:-1.f))+V(0,.39f*q+.56f*q*q,.33f*q))*span*(.14f+.189f*hash1(k+56+j));};
                branch(tip,span*.012f,k+j*7,4,4);
            }
        }
    }
    void planting(){
        snag(2.46f,5.55f,3.10f,512);
        agave(3.12f,4.62f,1.06f,40,71);
        agave(-1.90f,4.43f,1.29f,52,76);
        agave(-2.56f,4.69f,.91f,29,51);
        agave(-7.11f,4.81f,1.15f,71,64);
        agave(5.72f,5.14f,1.3f,2,61);
        for(int i=0;i<22;i++){
            float x=hash1(i*11)*20-10,z=3.65f+2.12f*hash1(i*11+2);
            agave(x,z,.37f+.46f*hash1(i*11+6),i+101,24,true);
        }
    }
    static Film makeShadowMap(){
        // All the dressing is anchored to the stage, so only one shadow map
        // is needed as the visitor moves past it.
        Film atlas(2048,1024);
        V center(0,0,5.7f);
        atlas.camera(center+key*36.f,center,43.f);
        Stage stage(atlas,.5f);
        stage.fullSet=true;
        stage.planting();stage.ledge();
        return atlas;
    }
    void shadow(){
        static const Film lights=makeShadowMap();
        const V r=f.right/f.focal,u=f.up/f.focal;
        auto relative=[&](V p){return V(dot(p,lights.right),dot(p,lights.up),dot(p,lights.front));};
        const V sx=relative(r),sy=relative(u),sf=relative(f.front),from=relative(f.origin-lights.origin);
        for(int j=f.h/2;j<f.h;j++){
            V line=sf+sy*(.5f*f.h-j-.5f);
            for(int i=0;i<f.w;i++){
                int index=f.w*j+i;
                float iz=f.depth[index];
                if(iz<.114f)continue;
                float z=1/iz;
                V q=from+(line+sx*(i+.5f-.5f*f.w))*z;
                float k=lights.focal/q.z;
                float x=lights.w*.5f+q.x*k-.5f,y=lights.h*.5f-q.y*k-.5f;
                if(x<1||x>=lights.w-2||y<1||y>=lights.h-2)continue;
                int a=int(x),b=int(y);
                auto lum=[&](int dx,int dy){
                    float inv=lights.depth[(b+dy)*lights.w+a+dx];
                    return smooth(.024f,.10f,(inv*q.z-1.f)*q.z);
                };
                float shade=mix(mix(lum(0,0),lum(1,0),x-a),mix(lum(0,1),lum(1,1),x-a),y-b);
                auto d=&f.rgb[index*3];
                for(int c=0;c<3;c++)d[c]=static_cast<unsigned char>(d[c]*(1.f-(.44f-c*.063f)*shade)+.5f);
            }
        }
    }
    void draw(){
        eye=V(6.0f-12.3f*t,1.35f,.16f*sinf(PI*t));
        float yaw=.067f-.173f*t;
        f.camera(eye,eye+V(sinf(yaw),-.054f+.034f*t,cosf(yaw)),64);
        planting();
        ledge();
        panorama();
        shadow();
    }
};
}
inline void canyon(Film& f,float t){santa_fe::Stage(f,t).draw();}
