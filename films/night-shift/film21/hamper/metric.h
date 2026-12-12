#pragma once
// Lido Aurora. Insert camera.
// All distances in millimetres. X screen right, Y down the paper, Z height above the diving pool ledge.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <initializer_list>
#include <cassert>
#include <chrono>
using namespace std;
constexpr float pi=3.141592654f,deg=pi/180;
inline float sq(float a){return a*a;}
inline float sat(float f){return min(max(0.f,f),1.f);}
inline float smooth(float a){a=sat(a);return a*a*(3-2*a);}
inline float ss(float a,float b,float v){return smooth((v-a)/(b-a));}
inline float band(float a,float b,float e,float v){return ss(a-e,a+e,v)*ss(b+e,b-e,v);}
inline float frac(float v){return v-floorf(v);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
struct V {
 float x,y,z;
 V():x(0),y(0),z(0){}
 V(float f):x(f),y(f),z(f){}
 constexpr V(float a,float b,float c=0):x(a),y(b),z(c){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float f)const{return {x*f,y*f,z*f};}
 V operator/(float f)const{return *this*(1.f/f);}
 V &operator+=(V a){return *this=*this+a;}
 V &operator*=(float a){return *this=*this*a;}
 float dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 float len()const{return sqrtf(dot(*this));}
 V unit()const{return *this/sqrtf(dot(*this)+1e-15f);}
 V rot(float a)const{return {x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a),z};}
 V rotx(float a)const{return {x,y*cosf(a)-z*sinf(a),y*sinf(a)+z*cosf(a)};}
 V xy()const{return {x,y};}
 V cross(V a)const{return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
};
inline V operator*(float a,V b){return b*a;}
inline float len(float x,float y){return sqrtf(x*x+y*y);}
V rgb(int r,int g,int b){V v=V(r,g,b)/255;return v*v;}
V hex(int color){return rgb((color>>16)&255,(color>>8)&255,color&255);}
inline uint32_t hash32(uint32_t n){n^=n>>16;n*=0x7feb352d;n^=n>>15;n*=0x846ca68b;n^=n>>16;return n;}
inline float grainHash(int i,int j=0){return (hash32(uint32_t(i)*34789u+uint32_t(j)*239849u)>>8)*(1.f/16777216.f);}
struct Rng{
 uint32_t seed;
 Rng(uint32_t s):seed(s){}
 float operator()(){return (hash32(++seed)>>8)*(1.f/16777216.f);}
 float operator()(float a,float b){return mix(a,b,(*this)());}
};
inline float nse(float x,float y){
 int i=floorf(x),j=floorf(y); float u=smooth(x-i),v=smooth(y-j);
 return mix(mix(grainHash(i,j),grainHash(i+1,j),u),mix(grainHash(i,j+1),grainHash(i+1,j+1),u),v);
}
inline float noise(float x,float y){return nse(x,y)-.5f;}
inline float nm(float x,float y,float f){return noise(x*f,y*f);}
inline float fb(float x,float y){
 return noise(x,y)*.58f+noise(2.1f*x+9,2.1f*y)*.25f+noise(x*4.32f+5,y*4.32f)*.12f+noise(x*9.2f,y*9.2f-5)*.05f;
}
inline float rid(float x){return 1-fabsf(x*2-1);}
inline float sdrect(float x,float y,float width,float height,float rad){
 float a=fabsf(x)-width+rad,b=fabsf(y)-height+rad;
 return min(max(a,b),0.f)+len(max(a,0.f),max(b,0.f))-rad;
}
inline float lineDist(V p,V a,V b){V d=b-a;return (p-a-d*sat((p-a).dot(d)/(d.dot(d)+1e-10f))).len();}
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
#include <map>
inline float gauss(float x){return expf(-x*x);}
inline float pow5(float x){return x*x*x*x*x;}
V yaw(V p,float a){return V(p.x*cosf(a)+p.z*sinf(a),p.y,-p.x*sinf(a)+p.z*cosf(a));}
struct Pose{
 V a,shift; float x=0,y=0,z=0;
 V dir(V n)const{return yaw(n.rotx(x),y).rot(z);}
 V op(V p)const{return a+dir(p-a)+shift;}
};
