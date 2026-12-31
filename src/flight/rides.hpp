// Moving the viewing platform past fixed scenery. The ceiling, rail, seats
// and passengers are attached to the vehicle. Cast a second set of rays
// through the open side to sample the model and its perspective backdrop.
static inline float opening(int k,float x,float y){
    // Silhouettes were measured on a 1000 x 562 view.
    if(k==11){
        if(x>552 || x<0 || y<0)return 0;
        float edge = y<202?545.f : y<230?539.f : y<268?534.f
                 : y<303?538.f-(y-268)*.53f : y<347?519.f-(y-303)*.29f
                 : y<485?505.f-(y-347)*.245f
                 : 439.f + .009f*sq(max(0.f,544-y));
        return ramp(1,5,edge-x)*ramp(1,5,y-.50f*(x-272));
    }
    if(x<181 || y<0)return 0;
    if(y<151) return ramp(1,4,min(x-189,y+.50f*(x-322)));
    float edge=y<221?185.f:y<239?185.f+1.6f*(y-220):
               y<274?248.f-.031f*sq(y-243):
               y<313?224.f-.295f*(y-274):
               y<345?213.f-.77f*(y-313):
               y<374?191.f+.79f*(y-345):
               y<420?229.f-.008f*sq(y-401):
               y<462?224.f-.3f*(y-420):185.f;
    float a=ramp(1,5,x-edge);
    float top=341.f+.333f*x;
    float aperture=ramp(1,4,top-y);
    if(y>406){
        // Light below the polished handrail, between its supports.
        float hole=ramp(3,6,y-366.f-.337f*x)*ramp(1,4,377.f+.44f*x-y);
        hole*=ramp(8,15,fabsf(x-241))*ramp(14,22,fabsf(x-408));
        aperture+=hole;
    }
    return a*clamp(aperture);
}
void Raster::platform(){
    const bool canyon=k==14;
    const float phase=1-t;
    for(int y=0;y<H;y++){
        for(int x=canyon?int(.02f*W):0;x<(canyon?W:int(.772f*W));x++){
            // Invert the film-plane transform at the depth of the carriage.
            float d=zbuf[y*W+x];
            float u=(x/float(W)-.5f-eye.shiftX),v=(y/float(H)-.5f-eye.shiftY);
            float factor=(1-eye.z*d)/eye.zoom;
            float a=.5f+eye.x*d+(u*eye.cs+v*eye.sn/ratio)*factor;
            float b=.5f+eye.y*d+(v*eye.cs-u*eye.sn*ratio)*factor;
            float open=opening(k,a*1000.f,b*562.f);
            if(open<=0)continue;
            // Two planes, a painted horizon and the near section of terrain.
            float speed=canyon?.133f+.046f*ramp(.794f,.989f,b)
                              :-.093f-.045f*b;
            a+=phase*speed;
            if(!canyon && b>.604f && a>.21f && a<.31f){
                b+=.00087f*sinf(197*b+51*a+sec*3.2f);
            }
            byte colour[3];
            photo.fetch(a*sw-.5f,b*sh-.5f,colour);
            byte* dest=&screen[3*(y*W+x)];
            for(int c=0;c<3;c++)dest[c]=byte(lerp(dest[c],colour[c],open)+.5f);
        }
    }
}
