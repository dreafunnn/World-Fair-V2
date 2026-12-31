// In the Zone D view, white numerals on narrow, dark plaques keyed
// physical features of the model to a passage on the Edison cylinder.
template<class Project>
static void fieldMarker(Frame& screen, int num, float u, float v, float h,
                        float angle, Project project) {
    auto o=project(u,v),b=project(u,v+h);
    float height=b.y-o.y, width=height*.54f;
    float cs=cosf(angle),sn=sinf(angle);
    int x0=max(0,int(o.x-height)),x1=min(W-1,int(o.x+height+1));
    int y0=max(0,int(o.y-height)),y1=min(H-1,int(o.y+height+1));
    auto stroke=[](float x,float y,float ax,float ay,float bx,float by){
        float s=clamp(((x-ax)*(bx-ax)+(y-ay)*(by-ay))/(sq(ax-bx)+sq(ay-by)));
        return sq(x-lerp(ax,bx,s))+sq(y-lerp(ay,by,s))<.0049f;
    };
    for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
        float a=0,l=0;
        for(int i=0;i<4;i++)for(int j=0;j<4;j++){
            float dx=x-o.x+(i-1.5f)*.25f,dy=y-o.y+(j-1.5f)*.25f;
            float p=.5f+(cs*dx+sn*dy)/width,q=.5f+(-sn*dx+cs*dy)/height;
            if(p<=0||p>=1||q<=0||q>=1) continue;
            bool light=num==4 ? ((q>.095f && q<.92f && p>.541f && p<.73f)||
                     (q>.578f && q<.68f && p>.11f && p<.884f)||
                     stroke(p,q,.202f,.595f,.594f,.166f))
                     : ((q>.099f && q<.198f && p>.205f && p<.823f)||
                     (p>.202f && p<.378f && q>.17f && q<.5f)||
                     (fabsf(sqrtf(sq((p-.495f)/.275f)+sq((q-.654f)/.218f))-1)<.294f && (q<.57f||p>.399f||q>.718f)));
            a+=1.f/16;
            if(light)l+=1.f/16;
        }
        auto d=&screen[(y*W+x)*3];
        for(int c=0;c<3;c++)d[c]=byte(lerp(d[c],d[c]*(1-a)+a*(28-3*c)+l*(204-11*c),.94f)+.5f);
    }
}
