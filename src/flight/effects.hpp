// Atmospheric animation, ballistic spray, and animated wildlife.
// Water and glints are defined in the coordinates of the fair, then
// projected through the live camera, so they move with their surroundings.
void Raster::effects(){
    float scale=W/1920.f;
    auto spot=[&](float x,float y,float a,float b,float amount,float g=.93f,float blue=.78f){
        if(amount<.01f || x<-a||y<-b||x>W+a||y>H+b)return;
        a=max(.85f,a);b=max(.85f,b);
        int x0=max(0,(int)floorf(x-a)),y0=max(0,(int)floorf(y-b));
        int x1=min(W-1,(int)(x+a)),y1=min(H-1,(int)(y+b));
        float ax=1.f/a,ay=1.f/b;
        for(int v=y0;v<=y1;v++)for(int u=x0;u<=x1;u++){
            float r=sq((v-y)*ay)+sq((u-x)*ax);
            if(r>=1)continue;
            float alpha=min(1.f,amount*sq(1-r));
            auto q=&screen[3*(v*W+u)];
            q[0]+=int((255-q[0])*alpha);
            q[1]+=int((255-q[1])*alpha*g);
            q[2]+=int((255-q[2])*alpha*blue);
        }
    };
    auto jewel=[&](float u,float v,float intensity,float rad){
        if(intensity<.015f)return;
        auto o=eye.project(u,v,photo.depth(u,v));
        float r=rad*scale;
        spot(o.x,o.y,r*1.48f,r*1.48f,intensity*.24f);
        spot(o.x,o.y,r,.8f+r*.04f,intensity*.82f);
        spot(o.x,o.y,.8f+r*.04f,r*.68f,intensity*.72f);
        spot(o.x,o.y,r*.18f+1,r*.18f+1,intensity*1.4f,1,1);
    };
    if(k==12){
        auto project=[&](float u,float v){return eye.project(u,v,photo.depth(u,v));};
        fieldMarker(screen,4,.714f,.555f,.043f,.12f,project);
        fieldMarker(screen,5,.633f,.484f,.037f,.17f,project);
        steamer(screen.data(),W,H,t,[&](float u,float v){
            return eye.project(u,v,photo.depth(u,v));
        });
    }
    if(k==16){
        for(int i=0;i<2300;i++){
            float a=randf(i*6)*2*pi;
            float age=frac(randf(i*6+1)+sec*(1.72f+.24f*randf(i*6+2)));
            float u=.491f+(.054f+.011f*age)*cosf(a);
            float v=.664f+.009f*sinf(a)+.053f*age*age;
            auto o=eye.project(u,v,photo.depth(u,v));
            spot(o.x,o.y,1.36f*scale,(1.2f+age*4)*scale,
               (.05f+.22f*sq(sinf(i+sec*6)))*ramp(.001f,.2f,age)*ramp(1,.88f,age),1,1);
        }
        for(int j=0;j<148;j++){
            float u=.496f+.133f*(2*randf(j+14)-1),v=.10f+.237f*randf(j+23);
            if(sq((u-.496f)/.13f)+sq((v-.333f)/.24f)>1)continue;
            jewel(u,v,.76f*ramp(.966f,1,cosf(2.1f*sec+33*randf(j+5))),randf(j+8)*16+2);
        }
    }
    if(k==18){
        auto ember=[&](float u,float v,float size,int j){
            auto w=eye.project(u,v,photo.depth(u,v));
            float f=.82f+.108f*sinf(14*sec+13*j)+.074f*cosf(25*sec+j);
            float r=scale*size*eye.zoom;
            spot(w.x,w.y-r*.35f,2.05f*r,2.24f*r,.25f*f,.42f,.13f);
            for(int i=1;i<=36;i++){
                float phase=frac(randf(41*j+i)+sec*(1.6f+randf(i+j*6)));
                float x=w.x+r*(.78f*(randf(19*i+j)-.50f)*(1-phase)+.167f*phase*sinf(17*sec+j+phase*4));
                float y=w.y-r*phase*f*(.34f+.91f*randf(9*i+j));
                spot(x,y,r*(.22f-.13f*phase),r*.42f,.40f*(1-phase),.53f,.11f);
            }
        };
        ember(.838f,.632f,58,0);ember(.922f,.676f,26,1);ember(.948f,.692f,16,2);
        ember(.092f,.699f,10,3);ember(.19f,.705f,10,4);ember(.237f,.704f,10,5);ember(.267f,.71f,9,6);
        // Steam drifts from the warm globe across the surface of the water.
        for(int i=0;i<64;i++){
            float age=frac(randf(i+84)+sec*(.277f+.10f*randf(i+234)));
            float u=.262f+.3f*randf(i+61)+.046f*age;
            float v=.774f-.132f*age-.035f*randf(i+164);
            auto q=eye.project(u,v,photo.depth(u,v));
            spot(q.x,q.y,scale*(40+83*age),scale*(32+53*age),.063f*sq(sinf(age*pi)),.84f,.68f);
        }
        auto q=eye.project(.427f,.665f,photo.depth(.427f,.665f));
        spot(q.x,q.y,scale*153,scale*99,.204f+.062f*sinf(sec*2.1f),.33f,.076f);
    }
    if(k==1||k==8){
        int n=k==1?190:1040;
        for(int j=0;j<n;j++){
            float v=.044f+randf(j+315)*.622f;
            float w=(k==1?.014f:.012f)+v*.124f;
            float u=(k==1?.5f:.384f)+w*(2*randf(j+1200)-1);
            auto c=photo.image[int(v*sh)*sw+int(u*sw)].c;
            if(c[0]<125||c[0]<c[2])continue;
            float a=ramp(.88f,1,sinf(6.28f*randf(j+31)+sec*(3.3f+randf(j+512)*4.1f)));
            float intensity=(k==1?.55f:.9f)*a*randf(j+61);
            jewel(u,v,intensity,2+16*powf(randf(j+544),4));
        }
        if(k==1)jewel(.495f,.054f,.85f*ramp(.6f,1,sinf(sec*4)),26);
    }
    if(k==8){
        // Moving light shafts from behind the exhibition buildings.
        const float floorU[3]={.828f,.837f,.847f};
        for(int j=0;j<3;j++){
            float theta=-1.02f+j*.388f+sinf(sec*.62f+.42f*j)*.17f;
            float slope=tanf(theta);
            for(int n=0;n<413;n++){
                float h=(n+.2f)/694;
                float u=floorU[j]+slope*h/ratio, v=.61f-h;
                if(u<.497f||u>.987f||v<.012f)continue;
                if(v>.56f&&u<.815f)continue;
                auto o=eye.project(u,v,photo.depth(u,v));
                float spread=(5.f+93*h)*scale;
                float amp=(.18f+h*.05f)*ramp(.6f,.07f,h)*ramp(.47f,.55f,u);
                spot(o.x,o.y,spread,3.8f*scale,amp,j==2?.94f:.79f,j==2?1.f:.54f);
            }
        }
    }
    if(k==1||k==2||k==4){
        int count=k==1?2450:k==2?8400:5100;
        for(int i=0;i<count;i++){
            float n=randf(i*7+1),m=randf(i*7+2),h=randf(i*7+3);
            float age=frac(randf(i*7)+sec*(k==4?1.42f:.89f)*(.91f+.19f*h));
            float u,v,diam,len,brightness;
            if(k==1){
                float side=i%2?-1:1, f=.625f+.003f*m;
                u=f+side*(.026f+(.082f+.013f*h)*age+.003f*n);
                v=.739f-4*age*(1-age)*(.058f+.031f*h)+age*.011f;
                diam=1.2f;len=2;brightness=.52f;
            }else if(k==2){
                // Water jets crossing the very near plane at the right side of the viewer.
                u=1.058f+.086f*n-(.291f+.09f*h)*age;
                v=.093f+.21f*n+.835f*age*age+.032f*m;
                diam=.9f+2.95f*sq(m);len=diam*(1+3.3f*age);brightness=.78f;
                if(i<1030){
                    u=1.11f-.60f*age+.06f*n;v=.155f+.368f*h+.81f*age*age;
                    diam=.79f+m*2.45f;len=diam*(1+age*2);brightness=.45f;
                }
            }else{
                float a=n*2*pi;float streak=cosf(a);
                u=.188f+(.094f+age*(.013f+.012f*h))*streak;
                v=.544f+.012f*sinf(a)+.235f*age*age;
                diam=.84f+m;len=1.6f+age*5.6f;brightness=.51f;
                if(fabsf(streak)<.56f && sinf(a)<0)continue;
            }
            if(u<=0||u>=1||v<=0||v>=1)continue;
            auto o=eye.project(u,v,photo.depth(u,v));
            float glint=powf(max(0.f,cosf(sec*22+17*m)),6);
            spot(o.x,o.y,diam*scale,len*scale,brightness*(.32f+.64f*glint)*ramp(0,.085f,age)*ramp(1,.90f,age),1,1);
        }
    }
    if(k==2||k==4||k==5||k==6||k==7||k==9||k==16||k==18){
        for(int j=0;j<1490;j++){
            float u=randf(19*j+6),v=.72f+.278f*randf(19*j+7);
            if(k==2 && (u<.16f||u>.56f||v<.85f))continue;
            if(k==4 && (u<.53f||v<1.025f-.39f*u))continue;
            if(k==5 && (u<.259f||v<.719f))continue;
            if(k==6){u=.879f+.11f*(u-.5f);v=.62f+.09f*randf(19*j+7);}
            if(k==7){u=.047f+.122f*u;v=.224f+.175f*randf(19*j+7);}
            if(k==9 && (v<.86f||u<.27f+1.85f*(v-.849f)))continue;
            if(k==16 && (v<.73f||u>.816f))continue;
            if(k==18){
                if(v<.812f||u>.813f)continue;
                unsigned char r=photo.image[int(v*sh)*sw+int(u*sw)].c[0];
                if(r<132)continue;
            }
            float intensity=ramp(.82f,1,cosf(sec*(3+2*randf(19*j+8))+49*randf(19*j+9)));
            if(!intensity)continue;
            auto o=eye.project(u,v,photo.depth(u,v));
            float r=randf(j+10);
            spot(o.x,o.y,(1.6f+r*7.6f)*scale,(.8f+.95f*r)*scale,(k==18?.69f:k>8?.27f:k<6?.36f:.46f)*intensity,k==18?.62f:.93f,k==18?.16f:.76f);
        }
    }
    if(k==3||k==6||k==17||k==14||k==15){
        // Backlit airborne pollen: distant points stay in the shafts of light.
        for(int i=0;i<270;i++){
            float x=randf(i*4+71),y=randf(i*4+72),d=.16f+.81f*randf(i*4+73);
            x+=.021f*sec+.003f*sinf(sec*4+i);
            y+=.012f*sec+.005f*sinf(x*40+sec*2);
            Point o=eye.project(x,y,d);
            float a=(k==3?ramp(.56f,.15f,x):k==17?.7f:k>6?.41f*ramp(.74f,.94f,y):ramp(.26f,.85f,x));
            float r=(.93f+1.9f*d)*scale;
            spot(o.x,o.y,r,r,.33f*a*sq(sinf(i+sec*1.7f)));
        }
    }
    if(k==1){
        for(int i=0;i<3;i++){
            float x=.895f-.55f*t+i*.037f;
            gull(screen.data(),W,H,x*W,(.157f+.025f*i-.087f*sinf(2.9f*t+i*.23f))*H,
                  W*(.013f+i*.003f),.28f*sinf(4*t+i),8.1f*sec+11*i,.48f,-1);
        }
    }
    if(k==5 || k==7){
        for(int i=0;i<(k==5?3:2);i++){
            float u=t-.093f*i;
            float x=k==5 ? .67f-1.09f*u-.48f*u*u+.36f : .17f+.94f*u+.30f*u*u;
            float y=k==5 ? .618f+.031f*i-.21f*u+.112f*sinf(u*5+i*.41f) : .21f+.218f*u+.086f*i-.13f*sinf(u*5);
            float angle=.39f*cosf(5.2f*u+i*.6f);
            float size=(k==5?.071f:.039f)*(1+.36f*sinf(u*4.4f))*(1-i*.18f);
            gull(screen.data(),W,H,x*W,y*H,W*size,angle,sec*(9.8f+.41f*i)+11.f*i,k==5?.18f:.37f,k==5?-1:1);
        }
    }
    // Finite shutter and scattering from the sun just outside the lens.
    float flare=(k==6?.205f*ramp(.68f,.18f,t):k==3?.125f*ramp(.2f,.95f,t):k==5?.078f:k==7?.12f:k==17?.16f*sq(sinf(2*t+.56f)):k==16?.09f:k==14?.071f:0);
    if(flare>0){
        float fx=k==6?.85f+.39f*t:k==3?.31f:k==17?.6f-.34f*t:k==14?.64f+.164f*t:.04f-.14f*t;
        float fy=k==6?.434f:k==3?.24f:.02f;
        spot(fx*W,fy*H,.45f*W,.45f*W,flare,.70f,.42f);
        if(k==6||k==7)spot(fx*W,fy*H,.19f*W,.19f*W,flare*.76f,.8f,.57f);
    }
    // A soft falloff at the corners to match the wide lens.
    for(int y=0;y<H;y++){
        float dy=sq((float)y/H-.5f);
        for(int x=0;x<W;x++){
            auto p=&screen[3*(y*W+x)];
            float r=dy+sq((float)x/W-.5f);
            float falloff=1-.49f*r*r;
            for(int a=0;a<3;a++)p[a]=byte(p[a]*falloff+.5f);
        }
    }
}
