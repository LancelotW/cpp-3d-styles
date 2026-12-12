#pragma once
// Fetch. Salon unit. Physical presentation space.
// All distances in millimetres. X screen right, Y down, Z towards the lens.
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
 V(float a,float b,float c=0):x(a),y(b),z(c){}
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

inline float fract2(float a){return frac(a+.5f)-.5f;}
inline float arc(float u,float start,float end){return ss(start,end,u);}
inline V unitColour(int c){return {float((c>>16)&255)/255,float((c>>8)&255)/255,float(c&255)/255};}
inline V square(V c){return c*c;}
inline V srgb(V c){return V(sqrtf(max(c.x,.0f)),sqrtf(max(c.y,.0f)),sqrtf(max(c.z,.0f)));}
inline float luma(V c){return c.dot({.216f,.71f,.074f});}
inline V reflect(V D,V N){return D-N*(2.f*N.dot(D));}
inline V rotY(V q,float t){float a=cosf(t),b=sinf(t);return {q.x*a+q.z*b,q.y,q.z*a-q.x*b};}
inline V projectZ(V eye,V dir,float z){return eye+dir*((z-eye.z)/dir.z);}
inline float pulse(float t,float mid,float grow,float die){return t<mid?ss(mid-grow,mid,t):ss(mid+die,mid,t);}
inline float flash(float t,float mid,float width){return gauss((t-mid)/width);}
inline float smoother(float x){x=sat(x);return x*x*x*(x*(x*6.f-15.f)+10.f);}
inline float ease(float a,float b,float x){return smoother((x-a)/(b-a));}
inline V asPos(dog::P p){return V(p.x,p.y);}
inline V lerp4(V q0,V q1,V q2,V q3,float t){
 float r=1.f-t;
 return (q0*r+q1*(3*t))*(r*r)+(q2*(3*r)+q3*t)*(t*t);
}
inline float cubic(float a,float b,float c,float d,float t){float r=1.f-t;return (a*r+3*b*t)*r*r+(3*c*r+d*t)*t*t;}
constexpr float floorY=2295.f,backZ=-91.f;
struct Camera{
 int W,H;float w,h,f,zoom,scale,focus; V aim,origin,X,Y,Z;
 void set(int iw,int ih,V target,float field,float az=0,float el=0,float bank=0,float fl=1.65f){
  W=iw;H=ih;w=W;h=H;scale=w/field;zoom=field;
  Z=rotY(V(0,0,1).rotx(el*deg),az*deg);
  X=rotY({1,0,0},az*deg);Y=Z.cross(X);
  X=X*cosf(bank*deg)+Y*sinf(bank*deg); Y=Z.cross(X);
  f=fl*w;
  aim=target;focus=field*fl;origin=target+Z*focus;
 }
 V proj(V p)const{
  V r=p-origin;float d=-r.dot(Z);
  return {r.dot(X)*(f/d)+w*.5f-.5f,r.dot(Y)*(f/d)+h*.5f-.5f,d};
 }
 V ray(float i,float j)const{
  return X*((i+.5f-w*.5f)/f)+Y*((j+.5f-h*.5f)/f)-Z;
 }
 V plane(float i,float j,float z=0)const{return projectZ(origin,ray(i,j),z);}
 float dep(V p)const{return (origin-p).dot(Z);}
};
struct RGBA{uint8_t r,g,b,a;};
struct Bitmap {
 vector<RGBA> data;int w=0,h=0;
 float x=0,y=0,s=1;
 CGContextRef g=nullptr;
 void finish(){if(g){CGContextRelease(g);g=nullptr;}}
 ~Bitmap(){finish();}
 void setup(int W,int H,float px=0,float py=0,float scale=1){
  finish();data.assign(W*H,{0,0,0,0});w=W;h=H;x=px;y=py;s=scale;
  CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();
  g=CGBitmapContextCreate(data.data(),W,H,8,W*4,cs,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
  CGColorSpaceRelease(cs);if(!g){fprintf(stderr,"no bitmap context\n");abort();}
  CGContextTranslateCTM(g,-x*s,H+y*s);
  CGContextScaleCTM(g,s,-s);CGContextSetShouldAntialias(g,true);
 }
 V pix(int k)const{auto t=data[k];return {t.r/255.f,t.g/255.f,t.b/255.f};}
 V at(float u,float v)const{
   float xx=clamp((u-x)*s-.5f,.0f,w-1.001f),yy=clamp((v-y)*s-.5f,.0f,h-1.001f);
   int i=int(xx),j=int(yy),k=i+j*w;
   return mix(mix(pix(k),pix(k+1),xx-i),mix(pix(k+w),pix(k+1+w),xx-i),yy-j);
 }
};
void ink(CGContextRef cg,V c,float a=1.f){
 CGContextSetRGBFillColor(cg,c.x,c.y,c.z,a);
}
void ink(CGContextRef cg,int rgb,float a=1.f){ink(cg,unitColour(rgb),a);}
void oval(CGContextRef cg,V p,float rx,float ry){
 CGContextFillEllipseInRect(cg,{p.x-rx,p.y-ry,2*rx,2*ry});
}
void wash(CGContextRef cg,V p,float rx,float ry,int rgb,float alpha,float angle=0,float power=1){
 CGContextSaveGState(cg);CGContextTranslateCTM(cg,p.x,p.y);
 CGContextRotateCTM(cg,angle);CGContextScaleCTM(cg,rx,ry);
 CGColorSpaceRef s=CGColorSpaceCreateDeviceRGB();V c=unitColour(rgb);
 CGFloat vals[20];for(int i=0;i<5;++i){float x=i*.25f;vals[i*4]=c.x;vals[i*4+1]=c.y;vals[i*4+2]=c.z;vals[i*4+3]=alpha*powf(sq(1.f-x*x),power);}
 CGGradientRef grad=CGGradientCreateWithColorComponents(s,vals,nullptr,5);
 CGContextDrawRadialGradient(cg,grad,{0,0},0,{0,0},1,0);
 CGGradientRelease(grad);CGColorSpaceRelease(s);CGContextRestoreGState(cg);
}
struct Picture{
 int w,h;
 vector<V> rgb;vector<float> z;
 void fresh(int a,int b){w=a;h=b;rgb.assign(a*b,V(0));z.assign(a*b,1.e7f);}
 V sample(float x,float y)const{
   x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
   int i=int(x),j=int(y),k=i+j*w;
   return mix(mix(rgb[k],rgb[k+1],x-i),mix(rgb[k+w],rgb[k+1+w],x-i),y-j);
 }
 void write(float edge=.12f){
  vector<unsigned char> pixels(w*h*3);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int k=i+w*j;V c=rgb[k]*(1.f-edge*(sq(float(i)*2/w-1.f)+sq(float(j)*2/h-1.f)));
   float d=grainHash(i,j)-.5f;
   auto encode=[&](float x){x=max(x,0.f);
     if(x>.68f)x=.68f+.32f*(1-expf((.68f-x)*3.125f));
     return uint8_t(clamp(int(1.2f+254.f*sqrtf(x)+d),0,255));};
   pixels[3*k]=encode(c.x);pixels[3*k+1]=encode(c.y);pixels[3*k+2]=encode(c.z);
  }
  if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())exit(1);
 }
};
