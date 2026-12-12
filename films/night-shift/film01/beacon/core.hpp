#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using std::abs;
using std::min;
using std::max;
using std::vector;
using std::array;
using u32 = uint32_t;
using u8 = uint8_t;
using Clock = std::chrono::steady_clock;
constexpr float pi=3.14159265358979f, tau=pi*2.f;
inline float sq(float t){return t*t;}
inline float sq4(float t){return sq(sq(t));}
inline float sat(float t){return min(1.f,max(0.f,t));}
inline float ramp(float a,float b,float x){return sat((x-a)/(b-a));}
inline float soften(float f){return f*f*(3-2*f);}
inline float ss(float a,float b,float x){return soften(ramp(a,b,x));}
inline float frac(float x){return x-floorf(x);}
inline float hill(float x){return 1.f/(1.f+sq(x));}
inline float spot(float x){return sq(hill(x));}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float line(float width,float blur,float d){return ss(width+blur,width-blur,abs(d));}

struct V {
 float x=0,y=0,z=0;
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
 V operator/(V a)const{return {x/a.x,y/a.y,z/a.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator/(float a)const{return *this*(1.f/a);}
 V& operator+=(V a){return *this=*this+a;}
 V& operator-=(V a){return *this=*this-a;}
 V& operator*=(V a){return *this=*this*a;}
 V& operator*=(float a){return *this=*this*a;}
 float l2()const{return x*x+y*y+z*z;}
 float len()const{return sqrtf(l2());}
 float lum()const{return x*.24f+y*.668f+z*.092f;}
};
inline V operator*(float f,V p){return p*f;}
inline V gray(float f){return {f,f,f};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V unit(V p){return p*(1.f/sqrtf(max(p.l2(),1.e-19f)));}
inline V reflect(V v,V n){return v-2.f*dot(v,n)*n;}
inline float radial(V p){return sqrtf(p.x*p.x+p.z*p.z);}
inline V turn(float angle){return {sinf(angle),0,-cosf(angle)};}
inline V roundY(V p,float angle){float c=cosf(angle),s=sinf(angle);return {c*p.x-s*p.z,p.y,s*p.x+c*p.z};}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
// The camera accumulates linear light. Colours are specified in the square
// root scale used by the adjoining exterior cameras, before the shoulder.
constexpr V rgb(float r,float g,float b){return {r*r,g*g,b*b};}
inline u32 avalanche(u32 k){
 k^=k>>17;k*=0xed5ad4bbU;k^=k>>11;k*=0xac4c1b51U;k^=k>>15;
 return k;
}
inline u32 cell(int i,int j){return u32(i)*0x847f456dU+u32(j)*0x91e10da5U;}
inline float random01(u32 key){return (avalanche(key)>>8)*(1.f/16777216.f);}
inline float noise(float x,float y){
 float a=floorf(x),b=floorf(y),u=soften(x-a),v=soften(y-b);
 u32 t=cell(int(a),int(b));
 return 2.f*mix(mix(random01(t),random01(t+0x847f456dU),u),
             mix(random01(t+0x91e10da5U),random01(t+0x91e10da5U+0x847f456dU),u),v)-1.f;
}
inline float fractal(float x,float y,int octaves=4){
 float result=0,weight=.64f;
 for(int i=0;i<octaves;i++){
  result+=weight*noise(x,y);
  float u=x*1.869f+y*.901f;
  y=7.156f+y*1.869f-x*.901f;x=u+8.523f;weight*=.51f;
 }
 return result;
}
struct Dice {
 u32 seed;
 float operator()(){return random01(seed+=0x9e3779b9u);}
 float operator()(float lo,float hi){return mix(lo,hi,(*this)());}
};
struct Camera {
 int w,h;
 float f,s,frame,lensStop,focusPower,focusPlane,heat,elapsed;
 V eye,right,up,forward;
 Camera(int width,int height,float n):w(width),h(height),frame(n) {
  float t=n/71.f, drive=ss(-.27f,.764f,t), swing=ss(.536f,1.04f,t);
  float late=ss(.565f,1.015f,t);
  focusPower=ss(45.3f,63.85f,n);
  s=w/1920.f;
  f=s*(7740.f+35.f*drive-113.f*focusPower);
  lensStop=13.1f+2.9f*late;
  V hero{0.f,274.f+20.f*drive-32.f*late,0.f};
  eye={0.f,403.f-67.f*drive-59.f*late,-3310.f+914.f*drive-896.f*late};
  float seat=.431f-.063f*drive-.319f*swing;
  float vanishing=.314f+.386f*ss(-.212f,.807f,t)-.069f*late;
  float yaw=-atanf((vanishing-.5f)*w/f);
  eye.x=eye.z*tanf(yaw+atanf((seat-.5f)*w/f));
  float pitch=atan2f(hero.y-eye.y,radial(eye));
  V horiz{sin(yaw),0.f,cos(yaw)};
  forward=horiz*cosf(pitch)+Y*sinf(pitch);
  right={horiz.z,0,-horiz.x};up=cross(forward,right);
  V r=right;
  float roll=-.0036f+.0032f*drive+.0037f*late;
  right=unit(r+up*roll);
  up=unit(up-r*roll);
  float nearPlane=dot(Y*345.f-eye,forward)-mix(87.f,67.f,ss(6,19,n));
  focusPlane=mix(1.f/nearPlane,1.f/33900.f,focusPower);
  elapsed=n/24.f;
  heat=0.f;
  constexpr float levels[]={1.f,.594f,.260f,.108f,.029f};
  constexpr float snap[]={.72f,.327f,.067f};
  int index=(int)floorf(n+.5f);
  if(index>=21&&index<26)heat=levels[index-21];
  if(index>=41&&index<44)heat=snap[index-41];
 }
 inline V project(V p)const{
  V r=p-eye;
  float distance=dot(r,forward),inv=1.f/distance;
  return {w*.5f+dot(r,right)*(inv*f),h*.5f-dot(r,up)*(inv*f),inv};
 }
 inline V ray(float x,float y)const{return forward+right*((x-.5f*w)/f)+up*((.5f*h-y)/f);}
 inline float coc(float inverseDepth)const{return abs(inverseDepth-focusPlane)*f*lensStop;}
};
