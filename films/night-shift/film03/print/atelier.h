#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>
#include <array>
#include <string>
#include <utility>

namespace edition {
namespace wood {
using Byte=unsigned char;
using Pixels=std::vector<Byte>;
using Ctx=CGContextRef;
inline constexpr double pi=3.141592653589793238462643383;
inline double sq(double x){return x*x;}
inline double lim(double x,double l=0,double h=1){return std::max(l,std::min(h,x));}
inline double mix(double a,double b,double f){return a+(b-a)*f;}
inline double sm(double a,double b,double x){double t=lim((x-a)/(b-a));return t*t*(3-2*t);}
inline double H(double t){return sm(0,1,t);}
inline bool is(const char*s,const char*p){return std::strcmp(s,p)==0;}
inline uint32_t stir(uint32_t n){n^=n>>16;n*=0x7feb352d;n^=n>>15;n*=0x846ca68b;n^=n>>16;return n;}
struct Dice{
 uint32_t state;
 explicit Dice(uint32_t s):state(s){}
 double u(){return stir(state+=0x9e3779b9)*2.3283064365386963e-10;}
 double operator()(double l,double h){return l+(h-l)*u();}
 int range(int n){return int(n*u());}
};
struct Pt{
 double x=0,y=0;
 Pt operator+(Pt b)const{return {x+b.x,y+b.y};}
 Pt operator-(Pt b)const{return {x-b.x,y-b.y};}
 Pt operator*(double b)const{return {x*b,y*b};}
 Pt perp()const{return {-y,x};}
 double length()const{return std::hypot(x,y);}
 Pt unit()const{return *this*(1./std::max(.00001,length()));}
};
inline Pt lerp(Pt a,Pt b,double t){return a+(b-a)*t;}
struct Ink{
 double r,g,b;
 constexpr Ink(int hex=0):r((hex>>16)&255),g((hex>>8)&255),b(hex&255){}
 constexpr Ink(double x,double y,double z):r(x),g(y),b(z){}
 Ink operator*(double a)const{return {r*a,g*a,b*a};}
 Ink operator+(Ink c)const{return {r+c.r,g+c.g,b+c.b};}
};
inline Ink blend(Ink a,Ink b,double f){return a*(1-f)+b*f;}
inline void fill(Ctx c,Ink k,double alpha=1){CGContextSetRGBFillColor(c,k.r/255.,k.g/255.,k.b/255.,alpha);}
inline void pen(Ctx c,Ink k,double w=1,double alpha=1){CGContextSetRGBStrokeColor(c,k.r/255.,k.g/255.,k.b/255.,alpha);CGContextSetLineWidth(c,w);}
inline void dot(Ctx c,double x,double y,double rx,double ry){CGContextFillEllipseInRect(c,CGRectMake(x-rx,y-ry,2*rx,2*ry));}
inline void rect(Ctx c,double x,double y,double w,double h){CGContextFillRect(c,CGRectMake(x,y,w,h));}
inline void M(Ctx c,double x,double y){CGContextMoveToPoint(c,x,y);}
inline void M(Ctx c,Pt a){M(c,a.x,a.y);}
inline void L(Ctx c,double x,double y){CGContextAddLineToPoint(c,x,y);}
inline void L(Ctx c,Pt a){L(c,a.x,a.y);}
inline void Q(Ctx c,double a,double b,double x,double y){CGContextAddQuadCurveToPoint(c,a,b,x,y);}
inline void Q(Ctx c,Pt a,Pt b){Q(c,a.x,a.y,b.x,b.y);}
inline void C(Ctx c,double a,double b,double d,double e,double x,double y){CGContextAddCurveToPoint(c,a,b,d,e,x,y);}
inline void C(Ctx c,Pt a,Pt b,Pt d){C(c,a.x,a.y,b.x,b.y,d.x,d.y);}
inline void close(Ctx c){CGContextClosePath(c);}
inline void solid(Ctx c){CGContextFillPath(c);}
inline void line(Ctx c){CGContextStrokePath(c);}
inline void push(Ctx c){CGContextSaveGState(c);}
inline void pop(Ctx c){CGContextRestoreGState(c);}
inline void clip(Ctx c,double x,double y,double w,double h){CGContextClipToRect(c,CGRectMake(x,y,w,h));}
inline void shift(Ctx c,double x,double y){CGContextTranslateCTM(c,x,y);}
inline void scale(Ctx c,double x,double y){CGContextScaleCTM(c,x,y);}
inline void wash(Ctx c,Ink a,Ink b,double top,double bot,double strength=1){
 CGFloat stops[]={a.r/255.,a.g/255.,a.b/255.,strength,b.r/255.,b.g/255.,b.b/255.,strength};
 CGColorSpaceRef s=CGColorSpaceCreateDeviceRGB();
 CGGradientRef g=CGGradientCreateWithColorComponents(s,stops,nullptr,2);
 CGContextDrawLinearGradient(c,g,CGPointMake(0,top),CGPointMake(0,bot),kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);
 CGGradientRelease(g); CGColorSpaceRelease(s);
}
struct Layer{
 int w,h;
 Pixels px;
 Ctx cg=nullptr;
 Layer(int x,int y):w(x),h(y),px((size_t)x*y*4,0){
  CGColorSpaceRef s=CGColorSpaceCreateDeviceRGB();
  cg=CGBitmapContextCreate(px.data(),w,h,8,w*4,s,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
  CGColorSpaceRelease(s);
  shift(cg,0,h);scale(cg,w/1800.,-h/1200.);
 }
 ~Layer(){CGContextRelease(cg);}
 Layer(const Layer&)=delete;
 Layer& operator=(const Layer&)=delete;
 Pixels rgb()const{Pixels v(w*h*3);for(int i=0;i<w*h;++i){v[i*3]=px[4*i];v[i*3+1]=px[4*i+1];v[i*3+2]=px[4*i+2];}return v;}
};
} // wood
} // edition
