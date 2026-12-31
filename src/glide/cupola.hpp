#pragma once
// Palace of Horticulture. Dimensions and structural member counts from
// Frank Morton Todd, The Story of the Exposition, vol. II, p. 23.
// Frond arrangement, glazing pattern, joints and underside of the crown
// are illustrative. The 185-foot extreme height includes exterior ornament.
namespace palms1915 {
struct House {
    Film& f;
    float t;
    static constexpr float foot=.3048f;
    static constexpr float R=76*foot;
    static constexpr float drum=24*foot;
    static constexpr float spring=23.3f;
    static constexpr float step=2*PI/24;
    static constexpr float endAngle=1.397f;
    static constexpr float rise=1.108f;
    const V light=unit(V(.38,.82,.565));
    const V iron={.26,.258,.225},sunny={.797,.697,.481};
    V radial(float a)const {return {sinf(a),0,cosf(a)};}
    V shell(float a,float b,float offset=0)const {
        float r=R-offset;
        return radial(a)*(r*cosf(b))+V(0,spring+r*rise*sinf(b),0);
    }
    // Narrow strips between the glazed facets.
    void strip(V a,V b,V x,V y,V colour){
        f.quad(0,{a-x,0,0,colour},{b-y,0,0,colour},{b+y,0,0,colour},{a+x,0,0,colour});
    }
    void girder(V a,V b,V x,V y,V v0,V v1,V color,float glint){
        // Rolled steel section, with sun raking one edge of its flange.
        strip(a,b,x,y,color*.94f);
        strip(a+v0,b+v1,x,y,color*.84f);
        V shade=mix(color,sunny,glint*.64f);
        f.quad(0,{a,0,0,color},{b,0,0,color},{b+v1,0,0,shade},{a+v0,0,0,shade});
        strip(a+v0+x,b+v1+y,x*.16f,y*.16f,mix(color,sunny,glint));
    }
    P pane(V pt,float tint){
        V d=unit(pt-f.origin);
        float glow=powf(sat(dot(d,light)),18);
        float u=.694f+d.x*.213f;
        float v=.029f+.333f*(1-d.y);
        float haze=powf(sat(1-d.y),2.4f);
        return P(pt,u,v,mix(V(1.213,1.139,1.057),V(1.49,1.264,1.078),.45+.44*haze+.17*glow)*tint);
    }
    // Build the continuous glass shell first. The panes meet on the ribs.
    void roof(){
        constexpr int n=192,bands=44;
        for(int j=0;j<bands;j++){
            float p=j*endAngle/bands,q=(j+1)*endAngle/bands;
            for(int i=0;i<n;i++){
                float a=i*2*PI/n,b=(i+1)*2*PI/n;
                float tint=.964f+.062f*hash1(i+j*n);
                f.quad(9,pane(shell(a,p),tint),pane(shell(b,p),tint),pane(shell(b,q),tint),pane(shell(a,q),tint));
                V normal=radial(a+PI*.5f);
                if(i%8&& (p<1.01f||i%2==0)){
                    const float w=.036f;
                    strip(shell(a,p,.025f),shell(a,q,.025f),normal*w,normal*w,{.527,.537,.517});
                }
                if(j%4){
                    V da=unit(shell(a,q)-shell(a,p))*.035f;
                    V db=unit(shell(b,q)-shell(b,p))*.035f;
                    strip(shell(a,p,.038f),shell(b,p,.038f),da,db,{.47,.47,.444});
                }
            }
        }
        // Eleven ring beams, each curved to the 24 arched members.
        for(int j=0;j<11;j++)for(int i=0;i<n;i++){
            float p=j*endAngle/11;
            float a=i*2*PI/n,b=(i+1)*2*PI/n;
            V x=shell(a,p,.08f),y=shell(b,p,.08f);
            V va=shell(a,p,.303f)-x,vb=shell(b,p,.303f)-y;
            V da=unit(shell(a,p+.01f)-shell(a,p))*.068f;
            V db=unit(shell(b,p+.01f)-shell(b,p))*.068f;
            float spec=.30f+.55f*sat(dot(unit(x-y),light));
            girder(x,y,da,db,va,vb,iron,spec);
        }
        for(int i=0;i<24;i++){
            float a=i*step;
            V side=radial(a+.5f*PI);
            float spec=.15f+.83f*sat(dot(side,light));
            for(int j=0;j<44;j++){
                float p=j*endAngle/44,q=(j+1)*endAngle/44;
                V x=shell(a,p,.03f),y=shell(a,q,.03f);
                V v0=shell(a,p,.69f)-x,v1=shell(a,q,.69f)-y;
                girder(x,y,side*.144f,side*.144f,v0,v1,iron*.64f,spec);
                strip(x+v0*.72f,y+v1*.72f,side*.076f,side*.076f,iron);
                // Diagonal ties brace alternating bays.
                if(i%2==0&&j%4==0&&j<36){
                    float end=p+endAngle/11;
                    V a0=shell(a,p,.12f),a1=shell(a+step,p,.12f),b0=shell(a,end,.12f),b1=shell(a+step,end,.12f);
                    strip(a0,b1,side*.022f,side*.022f,iron*1.23f);
                    strip(a1,b0,side*.022f,side*.022f,iron*1.23f);
                }
            }
        }
        crown();
    }
    void crown(){
        // Circular compression member below the decorative basket.
        float y=shell(0,endAngle).y;
        float rad=R*cosf(endAngle);
        struct Band {float r,y; V c;};
        const Band details[]={{rad+.03f,.04f,iron},{rad-.05f,-.72f,iron*.55f},{rad-.24f,-.72f,iron*.83f},
                {rad-.30f,-.62f,sunny*.59f},{rad-.48f,-.58f,iron*.71f},{rad-.56f,-.26f,iron*.45f},
                {rad-.76f,-.26f,sunny*.6f},{rad-.81f,-.09f,iron*.48f},{2.90f,.0f,iron*.43f},
                {2.65f,1.13f,iron*.62f},{2.55f,1.17f,sunny*.55f},{.89f,1.52f,iron*.76f},
                {.79f,1.20f,sunny*.59f},{.54f,1.15f,iron*.59f},{0,1,iron*.76f}};
        for(int i=0;i<144;i++){
            float a=i*2*PI/144,b=(i+1)*2*PI/144;
            auto pos=[&](const Band &d,float ang){return radial(ang)*d.r+V(0,y+d.y,0);};
            for(unsigned j=1;j<sizeof(details)/sizeof(Band);j++){
                float amp=.88f+.27f*sat(dot(radial(a),light))+.067f*hash1(i+923);
                V c=details[j].c*amp;
                f.rect(0,pos(details[j-1],a),pos(details[j-1],b),pos(details[j],b),pos(details[j],a),0,0,1,1,c);
            }
            if(i%6==0){
                V s=radial(a+PI*.5f)*.044f;
                strip(pos(details[2],a),pos(details[13],a),s,s,sunny*.34f);
            }
        }
    }
    void walls(){
        constexpr float lower=spring-drum;
        constexpr int div=192;
        for(int i=0;i<div;i++){
            float a=i*2*PI/div,b=(i+1)*2*PI/div;
            auto pt=[&](float angle,float y,float inset=0){return radial(angle)*(R-inset)+V(0,y,0);};
            V ax=radial(a+PI*.5f);
            for(int j=0;j<10;j++){
                float p=lower+drum*j/10,q=lower+drum*(j+1)/10;
                float v=.976f+.037f*hash1(i*17+j);
                f.quad(9,pane(pt(a,p),v),pane(pt(b,p),v),pane(pt(b,q),v),pane(pt(a,q),v));
                strip(pt(a,p,.06f),pt(b,p,.06f),{0,.026f,0},{0,.026f,0},iron*1.58f);
            }
            if(i%8){
                strip(pt(a,lower,.079f),pt(a,spring,.079f),ax*.034f,ax*.034f,iron*1.38f);
            }else{
                girder(pt(a,lower),pt(a,spring),ax*.143f,ax*.143f,radial(a)*-.64f,radial(a)*-.64f,iron,.31f);
                strip(pt(a,lower,.21f),pt(a+step,spring,.21f),ax*.029f,ax*.029f,iron*1.18f);
                strip(pt(a,spring,.21f),pt(a+step,lower,.21f),ax*.029f,ax*.029f,iron*1.18f);
            }
            float u=(i%16)/16.f;
            float u0=.087f+.221f*u,u1=u0+.221f/16;
            f.rect(17,pt(a,lower),pt(b,lower),pt(b,-1),pt(a,-1),u0,.146f,u1,.729f,{.92f,.92f,.93f});
            for(float h:{lower,lower-.24f,lower-.38f}){
                V dy(0,.062f,0);
                strip(pt(a,h,.19f),pt(b,h,.19f),dy,dy,iron);
            }
        }
    }
    // Crown form of royal palms, individual pinnae along paired leaflets.
    // Render against the glass so the undersides read as backlit foliage.
    void palm(V pos,float height,float width,int seed,bool far=false){
        const V up(0,1,0);
        auto rand=[&](int n){return hash1(n+seed*835);};
        V lean=radial(rand(5)*2*PI)*(.035f*height);
        auto trunkAt=[&](float u){return pos+lean*(u*(2-u))+up*(height*u);};
        auto trunkSkin=[&](float u,float v){
            V normal=radial(v*2*PI);
            float r=width*.052f*(1-.44f*u+.23f*smooth(.83f,.96f,u));
            V color=mix(V(.18,.153,.115),V(.257,.289,.138),smooth(.73f,.88f,u));
            float lit=.59f+.67f*sat(dot(normal,light));
            return P(trunkAt(u)+normal*r,.342f+.0044f*sinf(v*2*PI),.677f-.205f*u,color*(3.89f*lit));
        };
        for(int i=0;i<16;i++)for(int j=0;j<7;j++){
            float a=i/16.f,b=(i+1)/16.f,u=j/7.f,v=(j+1)/7.f;
            f.quad(17,trunkSkin(u,a),trunkSkin(v,a),trunkSkin(v,b),trunkSkin(u,b));
        }
        V base=trunkAt(1.f);
        const int count=far?11:17;
        const int blades=far?18:36;
        for(int j=0;j<count;j++){
            int idx=211*j+717;
            float frac=(j+.65f*rand(idx))/count;
            float angle=j*2.39995f+rand(351)*2*PI+.27f*rand(idx+1);
            float lift=.36f+.74f*(1-frac);
            float arch=.32f+.61f*frac+.179f*rand(idx+9);
            float amount=width*(.85f+.261f*rand(idx+2));
            V side=radial(angle+.5f*PI),axis=radial(angle);
            // Stems bow out from the clustered leaf bases.
            auto stalk=[&](float q){
                float span=(.39f+.71f*smooth(.03f,.68f,frac));
                V p=axis*(span*q*(1-.12f*q))+up*(lift*q-arch*q*q)
                      +side*(.19f*(rand(idx+37)-.5f)*q+.015f*sinf(2.4f*t+angle+q)*q*q);
                return base+p*amount;
            };
            auto size=[&](float q){return (.012f-.011f*q)*amount;};
            V mul=mix(V(.181,.209,.107),V(.474,.478,.179),rand(idx+45));
            for(int b=0;b<14;b++){
                float q=b/14.f,r=(b+1)/14.f;
                V a=stalk(q),c=stalk(r);
                strip(a,c,side*size(q),side*size(r),mul*.72f);
                strip(a,c,up*size(q),up*size(r),mul*.66f);
            }
            float twist=(rand(idx+311)-.5f)*.788f;
            for(float dir:{-1.f,1.f})for(int k=0;k<blades;k++){
                int n=idx+3*k+(dir<0?120:20);
                float q=.081f+.919f*(k+.72f*rand(n))/blades;
                float span=amount*(.153f+.22f*sinf(q*PI))*(.82f+.33f*rand(n+1));
                float pitch=twist*dir+.42f*(1-frac)-.27f*rand(n+2);
                float droop=(.42f+.57f*rand(n+5))*(1.21f-.5f*q);
                float drift=.47f+.51f*q;
                float width=amount*(far?.023f:.0117f);
                V root=stalk(q);
                V tangent=unit(stalk(q+.002f)-root);
                V color=mul*(.37f+.59f*rand(n+6));
                V tipColor=mix(color,V(.958,.866,.403),.03f+.24f*powf(rand(n+7),4));
                auto segment=[&](float u,float sign){
                    float lateral=(.92f-.54f*q)*(u-.26f*u*u);
                    V p=root+(side*(dir*lateral)+up*(u*pitch-u*u*droop)+axis*(drift*u-.196f*u*u))*span;
                    p=p+(tangent+up*(.28f*dir))*(width*sign*(.59f+.41f*sinf(u*PI))*(1-u*u));
                    float lit=.505f+.58f*u+.26f*sign*dir;
                    lit*=1.f+.18f*sinf(23.f*q+u*14.f+j+1.7f*t);
                    lit*=1.f+.72f*powf(rand(n+28),4);
                    return P(p,0,0,mix(color,tipColor,u*u)*lit);
                };
                P l=segment(0,-1),r=segment(0,1);
                for(int s=1;s<=3;s++){
                    P ll=segment(s/3.f,-1),rr=segment(s/3.f,1);
                    f.quad(0,l,r,rr,ll);l=ll;r=rr;
                }
            }
        }
    }
    void canopy(){
        palm({-3.79f,0,-2.14f},8.26f,3.27f,119);
        palm({3.85f,0,-2.55f},8.85f,3.73f,717);
        palm({-5.98f,0,3.24f},12.44f,3.86f,859);
        palm({4.84f,0,3.63f},13.12f,3.94f,836);
        for(int i=-3;i<=3;i++){
            if(i==0)continue;
            palm(radial(i*.301f)*14.41f,9.72f+hash1(302+i)*3.15f,3.49f,99+i,true);
        }
    }
    void scatter(){
        V o=f.project(f.origin+light*100.f);
        if(o.z<1)return;
        float amp=.52f+.48f*smooth(.25f,.64f,t);
        f.glow(o.x,o.y,f.w*.48f,f.w*.48f,{1,.82f,.52f},.23f*amp);
        f.glow(o.x,o.y,f.w*.21f,f.w*.21f,{1,.846f,.61f},.39f*amp);
        f.glow(o.x,o.y,f.w*.068f,f.w*.068f,{1,.91f,.8f},.64f*amp);
        f.glow(o.x,o.y,f.w*.024f,f.w*.024f,{1,.97f,.91f},.88f*amp);
    }
    // A half-pixel low-pass on high contrast edges of the thin glazing bars.
    void edges(){
        const int w=f.w;
        std::vector<unsigned char> hold=f.rgb;
        for(int j=1;j<f.h-1;j++)for(int i=1;i<w-1;i++){
            int a=3*(j*w+i);
            auto u=hold.data()+a;
            auto high=max(max(u[-2],u[4]),max(u[1-w*3],u[1+w*3]));
            auto low=min(min(u[-2],u[4]),min(u[1-w*3],u[1+w*3]));
            if(max(high,u[1])-min(low,u[1])<37)continue;
            for(int c=0;c<3;c++){
                const auto p=u+c;
                int res=12*p[0]+p[-3]+p[3]+p[-3*w]+p[3*w]+8;
                f.rgb[a+c]=static_cast<unsigned char>(res>>4);
            }
        }
    }
    void draw(){
        float pitch=.516f+.853f*(.55f*t+.45f*smooth(0,1,t));
        float yaw=-.088f+.157f*t;
        V eye={1.34f-2.36f*t,2.74f+7.16f*t,-9.1f+6.94f*t};
        V aim=radial(yaw)*cosf(pitch)+V(0,sinf(pitch),0);
        f.camera(eye,eye+aim,84);
        canopy();walls();roof();scatter();edges();
    }
};
}
inline void cupola(Film& f,float t){palms1915::House{f,t}.draw();}
