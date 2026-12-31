#pragma once
// Canary Island date palms. The trunk and the old cut petioles use the
// immediate left trunk in the South Gardens plate. Spines, fronds and
// individual leaflets are free-standing geometry, moving in a soft breeze.
namespace avenue {
struct Palm {
    Film& f;
    V base;
    float h;
    int seed;
    float seconds;
    bool night;
    const V up={0,1,0}, sun=unit({-.78,.73,-.17});
    V lean={};
    float rnd(int i)const{return hash1(seed*379+i);}
    V out(float a)const{return {cosf(a),0,sinf(a)};}
    V stalk(float q)const{return base+lean*(q*(2-q))+up*(h*.735f*q);}
    void trunk(){
        auto ring=[&](int i,int j){
            float q=j/44.f,a=i*2*PI/18;
            V n=out(a);
            float r=(.0298f+.004f*rnd(i%18+42*j)+.0017f*sinf(9*a+j*PI))*
                (1+.24f*smooth(.78f,1.f,q)+.26f*smooth(.14f,0,q)-.067f*q);
            float y=std::min(1.f,std::abs(2*q-1));
            float u=.035f+.028f*n.x+.005f*n.z;
            float lit=(.747f+.439f*sat(dot(n,sun)+.16f))*(.73f+.27f*smooth(1,.63f,q));
            V tint=night?V(.236,.244,.288)*(.81f+.58f*sat(n.z)):V(1.08,1.08,1.03)*lit;
            return P(stalk(q)+n*(r*h),u,.226f+.499f*y,tint);
        };
        P prev[19],row[19];
        for(int j=0;j<=44;j++){
            for(int i=0;i<=18;i++)row[i]=ring(i,j);
            if(j>0)for(int i=0;i<18;i++)f.quad(1,prev[i],prev[i+1],row[i+1],row[i]);
            std::copy(row,row+19,prev);
        }
    }
    void fronds(){
        const V center=stalk(1);
        constexpr int count=31,leaflets=25;
        for(int j=0;j<count;j++){
            int id=900+j*197;
            float q=(j+.67f*rnd(id+61))/count;
            float angle=rnd(788)*2*PI+j*2.39996f+.15f*rnd(id+51);
            float spread=(.19f+.924f*smooth(0,.64f,q));
            float lift=1.071f-.682f*q+.083f*(rnd(id+53)-.5f);
            float droop=.204f+.979f*q*q+.107f*(rnd(id+44)-.5f);
            float scale=(.252f+.048f*rnd(id+58))*h;
            V axis=out(angle),side=out(angle+PI*.5f);
            float twist=rnd(id+22)*.46f-.23f;
            float wind=.018f*sinf(2.06f*seconds+3.12f*angle+seed);
            auto stem=[&](float t){
                float tip=t*t;
                V v=axis*(spread*t*(1-.156f*t))+up*(lift*t-droop*tip)+side*((twist+wind)*tip);
                return center+v*scale;
            };
            auto bar=[&](V p,V b,V axis,float x,float y,V c){
                f.quad(0,{p-axis*x,0,0,c},{p+axis*x,0,0,c},{b+axis*y,0,0,c},{b-axis*y,0,0,c});
            };
            float upper=1-.52f*q;
            V tint=mix(V(.264,.249,.069),V(.547,.49,.187),rnd(id+77));
            tint=tint*upper;
            if(night)tint=tint*V(.307,.296,.434);
            for(int i=0;i<13;i++){
                float u=i/13.f,v=(i+1)/13.f;
                float a=(.014f-.012f*u)*h*.34f,b=(.014f-.012f*v)*h*.34f;
                V p=stem(u),q=stem(v);
                bar(p,q,side,a,b,tint*V(1.48,1.20,1.3));
                bar(p,q,up,a,b,tint*.72f);
            }
            for(float dir:{-1.f,1.f})for(int i=0;i<leaflets;i++){
                int n=id+4*i+(dir<0?0:87);
                float s=.066f+.933f*(i+.68f*rnd(n))/leaflets;
                float span=scale*(.124f+.139f*sinf(s*PI))*(.681f+.47f*rnd(n+1));
                float drop=.37f+.34f*rnd(n+2)+q*.24f;
                float sweep=.3f+s*.631f;
                float blade=.022f*scale*(.732f+.46f*rnd(n+3));
                V root=stem(s),tan=unit(stem(s+.003f)-root);
                // Folded pinnae incline upward at their base then hang
                // under gravity. Opposing rows interleave over the rachis.
                V nrm=unit(side*(dir*.46f)+up*(.52f-q)+axis*.66f);
                float fac=.58f+.71f*sat(dot(nrm,sun))+.23f*rnd(n+65);
                V gold=night?V(.334f,.229f,.115f):V(1.f,.836f,.341f);
                float flare=powf(rnd(n+89),9.f)*(.18f+.38f*sat(dot(nrm,sun)));
                auto point=[&](float t,float edge){
                    float bend=(.43f-q*.42f+twist*dir)*t-drop*t*t;
                    V p=root+(side*(dir*(.81f-.43f*s)*t)+up*bend+axis*(sweep*t))*span;
                    p=p+(tan+up*(.23f*dir))*(edge*blade*(1-t*t));
                    V c=mix(tint,gold,flare*(.3f+t*.7f))*fac*(.71f+.31f*t+.29f*edge*dir);
                    return P(p,0,0,c);
                };
                P l=point(0,-1),r=point(0,1);
                for(int k=1;k<=3;k++){
                    P ll=point(k/3.f,-1),rr=point(k/3.f,1);
                    f.quad(0,l,r,rr,ll);l=ll;r=rr;
                }
            }
        }
    }
    void draw(){
        V p=f.project(base+up*(h*.62f));
        if(p.z<-.46f*h)return;
        if(p.z>h*.48f&&(p.x<-.55f*h*f.focal/p.z||p.x>f.w+.55f*h*f.focal/p.z))return;
        lean=out(2*PI*rnd(441))*(.013f*h);
        fronds();
        trunk();
    }
};
}
inline void palm(Film& f,V base,float totalHeight,int seed,float seconds,bool night){
    avenue::Palm model{f,base,totalHeight,seed,seconds,night};
    model.draw();
}
