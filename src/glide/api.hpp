#pragma once
#include <cmath>
#include <algorithm>
#include <array>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <string>
using std::min;using std::max;using std::sin;using std::cos;
constexpr float PI=3.14159265359f;
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float mix(float a,float b,float x){return a+(b-a)*x;}
inline float smooth(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
inline float hash1(int n){unsigned k=unsigned(n)*747796405U+2891336453U;k=((k>>((k>>28u)+4u))^k)*277803737u;return float((k>>22)^k)*(1.f/4294967296.f);}
struct V {
    float x,y,z;
    constexpr V(double X=0,double Y=0,double Z=0):x(X),y(Y),z(Z){}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(float t)const{return {x*t,y*t,z*t};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator/(float t)const{return *this*(1/t);}
};
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a/max(1e-9f,len(a));}
inline V mix(V a,V b,float f){return a+(b-a)*f;}
// Projected texture coordinates u,v are normalized, (0,0) top left. tint is RGB multiplier.
struct P {
    V p;float u,v;V tint;
    P(V p={},double u=0,double v=0,V tint={1,1,1}):p(p),u(u),v(v),tint(tint){}
};
struct Film {
    int w,h; std::vector<unsigned char> rgb; std::vector<float> depth;
    V origin,right,up,front; float focal;
    Film(int W,int H);
    // x right, y UP, z FORWARD. Angle in degrees horizontal. No roll.
    void camera(V eye,V aim,float hfov);
    V project(V world) const; // pixel x, pixel y, positive depth
    void tri(int tex,P a,P b,P c);
    void quad(int tex,P a,P b,P c,P d); // cyclic order. double sided. clipped against near plane 0.045
    void rect(int tex,V a,V b,V c,V d,float u0=0,float v0=0,float u1=1,float v1=1,V tint={1,1,1}); // TL TR BR BL
    // Texture = plate number 1..18, clamped UV, mipmapping, perspective correct. 0 is pure white, tint colours 0..1.
    void glow(float x,float y,float rx,float ry,V color,float opacity); // screen space pixel center and radii, color 0..1
};
