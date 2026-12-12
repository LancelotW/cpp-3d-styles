#pragma once
#include "lobby.h"
#include <array>
#include <limits>
#include <utility>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <string>
#include <vector>
namespace solaire {
using std::min;using std::max;using std::abs;using std::vector;using std::string;
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1},white{1,1,1};
constexpr float pi=3.14159265359f,tau=pi*2;
inline float sq(float x){return x*x;}
inline float pow4(float x){return sq(sq(x));}
inline float pow5(float x){return x*pow4(x);}
inline float sat(float x){return max(0.f,min(1.f,x));}
inline float step(float a,float b,float x){float f=sat((x-a)/(b-a));return f*f*(3-2*f);}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline float fract(float a){return a-floorf(a);}
inline int floori(float a){return int(floorf(a));}
inline float rem(float a,float width){return a-floorf(a/width)*width;}
inline float distline(float x,float spacing){return abs(fract(x/spacing+.5f)-.5f)*spacing;}
inline float luma(V a){return .224f*a.x+.708f*a.y+.068f*a.z;}
inline V less(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
inline V more(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline unsigned hash32(unsigned z){
    z^=z>>16;z*=0x7feb352du;z^=z>>15;z*=0x846ca68bu;return z^(z>>16);
}
inline float frac32(unsigned x){return (x>>8)*5.96046448e-8f;}
inline float hash(int i,int j,unsigned s=0){return frac32(hash32(unsigned(i)*0x85ebca6bu+unsigned(j)*0xcc9e2d51u+s));}
struct Rand{
    unsigned v;
    Rand(unsigned seed):v(seed){}
    float operator()(){v+=0x9e3779b9u;return frac32(hash32(v));}
    float operator()(float a,float b){return lerp(a,b,(*this)());}
    int pick(int n){return min(n-1,int(n*(*this)()));}
};
inline float noise(float x,float y){
    int i=floori(x),j=floori(y);float p=x-i,q=y-j;p=p*p*(3-2*p);q=q*q*(3-2*q);
    return lerp(lerp(hash(i,j),hash(i+1,j),p),lerp(hash(i,j+1),hash(i+1,j+1),p),q);
}
inline float turbulent(float x,float y){
    return .53f*noise(x,y)+.29f*noise(1.91f*x+y,.9f*y-1.89f*x)+.18f*noise(4.07f*x-1.3f*y,1.6f*x+3.58f*y);
}
struct LinearRGB {
    float c[256];
    LinearRGB(){for(int i=0;i<256;i++){float k=i/255.f;c[i]=k<=.04045f?k/12.92f:powf((k+.055f)/1.055f,2.4f);}}
    V operator()(int h)const{return {c[(h>>16)&255],c[(h>>8)&255],c[h&255]};}
};
inline const LinearRGB paint;
inline const V sun=norm(V(-.445,.359,-.832));
struct Camera{
    V eye,look;float field,focus,blur,expose;
    float shift=0;
};
struct Frame{
    int w,h;
    vector<float> inv;vector<int> id;
    vector<V> rgb;
    Frame(int w,int h):w(w),h(h),inv(w*h,0),id(w*h,-1),rgb(w*h){}
    V pixel(float x,float y)const{
        x=max(0.f,min(w-1.002f,x));y=max(0.f,min(h-1.002f,y));
        int i=int(x),j=int(y);float a=x-i,b=y-j;
        const V*p=rgb.data()+j*w+i;
        return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);
    }
};
struct Lens{
    int w,h;V eye,front,right,up;float f,cx,cy;
    Lens(int w,int h,Camera c):w(w),h(h),eye(c.eye){
        front=norm(c.look-c.eye);right=norm(cross(front,Y));up=norm(cross(right,front));
        f=.5f*w/tanf(c.field*pi/360);cx=(w-1)*.5f;cy=(h-1)*.5f+c.shift*h;
    }
    V view(V p)const{p-=eye;return {dot(p,right),dot(p,up),dot(p,front)};}
    V screen(V q)const{float zi=1.f/q.z;return {cx+f*q.x*zi,cy-f*q.y*zi,zi};}
    V pixelRay(float x,float y)const{return front+(right*(x-cx)+up*(cy-y))/f;}
    Lens floorMirror()const{Lens c=*this;c.eye.y=-eye.y;c.front.y=-front.y;c.up.y=-up.y;c.right.y=-right.y;return c;}
    Lens doorMirror()const{Lens c=*this;c.eye.z=-eye.z;c.front.z=-front.z;c.up.z=-up.z;c.right.z=-right.z;return c;}
};
struct Stage{
    float t,door,lift;
    Camera cam;
    V machine,signal,signalAxis;
    float yaw,light;
    int shot;
    std::vector<std::array<V,2>> trail;
};
Stage blocking(const string&shot,float t);
void hall(Scene&s,const Stage&a);
void addActors(Scene&s,float t);
float startTime(const string&shot);
}
