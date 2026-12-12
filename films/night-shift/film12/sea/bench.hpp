#pragma once
#include "../dog/dog.hpp"
#include "droplets.hpp"
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <vector>
#include <utility>
#include <cmath>
#include <limits>
#include <initializer_list>
// FETCH. The cutter's bench.
namespace tide {
using P=dog::P;
using C=unsigned;
using Mat=std::vector<uint8_t>;
using std::max;using std::min;using std::abs;
using std::sin;using std::cos;using std::sqrt;
constexpr double pi=3.14159265358979323846,tau=2*pi;
constexpr C paper=0xfff5d9,white=0xfffae9,sumi=0x102342,ink=0x0d2c51,
 night=0x0f2853,prussian=0x164878,blue=0x20618b,sea=0x2986a3,
 foam=0xfffae7,aqua=0x9bcfc7,peach=0xf6af79,amber=0xd8944c,gold=0xecc272;
inline double sq(double x){return x*x;}
inline double mix(double a,double b,double u){return a+(b-a)*u;}
inline P mix(P a,P b,double u){return a+(b-a)*u;}
inline double sat(double x){return std::clamp(x,0.,1.);}
inline double ramp(double a,double b,double x){return sat((x-a)/(b-a));}
inline double smooth(double a,double b,double x){double t=ramp(a,b,x);return t*t*(3.-2*t);}
inline double ease(double a,double b,double x){double t=ramp(a,b,x);return t*t*t*(10.+t*(-15.+6.*t));}
inline double bump(double c,double d,double t){return std::exp(-sq((t-c)/d));}
inline double fra(double q){return q-std::floor(q);}
inline double rise(double a,double b,double c,double d,double t){return smooth(a,b,t)-smooth(c,d,t);}
inline P polar(double a,double r=1){return {r*cos(a),r*sin(a)};}
inline double rad(P p){return std::atan2(p.y,p.x);}
inline double dot(P a,P b){return a.x*b.x+a.y*b.y;}
inline P bez(P a,P h,P j,P e,double t){
 double s=1.-t;return a*(s*s*s)+h*(3*s*s*t)+j*(3*s*t*t)+e*(t*t*t);
}
inline double herm(double a,double b,double v,double w,double t){
 return (1.-t)*(1.-t)*(a*(1+2*t)+v*t)+t*t*(b*(3-2*t)-w*(1-t));
}
struct Knot{double t,y,m=1.0e190;};
// Monotone interpolation between camera marks. Tangents are in units/second.
inline double key(double t,std::initializer_list<Knot> keys){
 auto a=keys.begin(),end=keys.end()-1;
 if(t<=a->t)return a->y;
 if(t>=end->t)return end->y;
 auto k=a;while(k[1].t<t)++k;
 auto slope=[&](const Knot* v){
  if(v->m<1.0e189)return v->m;
  if(v==a||v==end)return 0.;
  double u=(v->y-v[-1].y)/(v->t-v[-1].t),w=(v[1].y-v->y)/(v[1].t-v->t);
  return u*w>0?2*u*w/(u+w):0.;
 };
 double d=k[1].t-k->t;
 return herm(k[0].y,k[1].y,d*slope(k),d*slope(k+1),(t-k->t)/d);
}
inline unsigned avalanche(unsigned v){
 v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;v^=v>>16;return v;
}
struct Rand{
 unsigned seed;
 explicit Rand(unsigned n):seed(n){}
 double next(){return avalanche(seed+=0x9e3779b9u)*0x1.p-32;}
 double operator()(double lo,double hi){return mix(lo,hi,next());}
 int i(int n){return int(n*next());}
 C pick(std::initializer_list<C> a){return a.begin()[i((int)a.size())];}
};
inline C dye(C a,C b,double u){
 auto channel=[&](int n){return unsigned(std::clamp(int(.5+mix((a>>n)&255,(b>>n)&255,u)),0,255))<<n;};
 return channel(0)|channel(8)|channel(16);
}
inline CGContextRef plate=nullptr;
inline void save(){CGContextSaveGState(plate);}
inline void restore(){CGContextRestoreGState(plate);}
inline void move(double x,double y){CGContextTranslateCTM(plate,x,y);}
inline void move(P p){move(p.x,p.y);}
inline void scale(double x,double y){CGContextScaleCTM(plate,x,y);}
inline void scale(double z){scale(z,z);}
inline void turn(double a){CGContextRotateCTM(plate,a);}
inline void at(P p,double a=0.,double z=1.){save();move(p);turn(a);scale(z);}
inline void alpha(double a){CGContextSetAlpha(plate,sat(a));}
inline void set(C k,double a=1){CGContextSetRGBFillColor(plate,((k>>16)&255)/255.,((k>>8)&255)/255.,(k&255)/255.,sat(a));}
inline void fill(){CGContextFillPath(plate);}
inline void fill(C k,double a=1){set(k,a);fill();}
inline void pen(C k,double width,double a=1){
 CGContextSetRGBStrokeColor(plate,((k>>16)&255)/255.,((k>>8)&255)/255.,(k&255)/255.,sat(a));
 CGContextSetLineWidth(plate,width);
}
inline void stroke(){CGContextStrokePath(plate);}
inline void stroke(C k,double width,double a=1){pen(k,width,a);stroke();}
inline void M(double x,double y){CGContextMoveToPoint(plate,x,y);}
inline void L(double x,double y){CGContextAddLineToPoint(plate,x,y);}
inline void Q(double x,double y,double i,double j){CGContextAddQuadCurveToPoint(plate,x,y,i,j);}
inline void B(double x,double y,double i,double j,double u,double v){CGContextAddCurveToPoint(plate,x,y,i,j,u,v);}
inline void M(P p){M(p.x,p.y);}inline void L(P p){L(p.x,p.y);}
inline void Q(P a,P e){Q(a.x,a.y,e.x,e.y);}
inline void B(P a,P h,P e){B(a.x,a.y,h.x,h.y,e.x,e.y);}
inline void close(){CGContextClosePath(plate);}
inline void clip(){CGContextClip(plate);}
inline void clip(double x,double y,double w,double h){CGContextClipToRect(plate,CGRectMake(x,y,w,h));}
inline void box(double x,double y,double w,double h,C k,double op=1){set(k,op);CGContextFillRect(plate,CGRectMake(x,y,w,h));}
inline void oval(P p,double x,double y,C k,double op=1){
 if(x<=0||y<=0||op<=0)return;
 set(k,op);CGContextFillEllipseInRect(plate,CGRectMake(p.x-x,p.y-y,2*x,2*y));
}
inline void disk(P p,double r,C k,double op=1){oval(p,r,r,k,op);}
inline void poly(std::initializer_list<P> pts,C k,double op=1){
 auto p=pts.begin();M(*p++);while(p!=pts.end())L(*p++);fill(k,op);
}
inline void wash(P a,P b,C first,C last,double start=1,double end=1){
 CGFloat rgb[]={((first>>16)&255)/255.,((first>>8)&255)/255.,(first&255)/255.,start,
                ((last>>16)&255)/255.,((last>>8)&255)/255.,(last&255)/255.,end};
 auto cs=CGColorSpaceCreateDeviceRGB();
 auto gr=CGGradientCreateWithColorComponents(cs,rgb,nullptr,2);
 CGContextDrawLinearGradient(plate,gr,{a.x,a.y},{b.x,b.y},kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);
 CGGradientRelease(gr);CGColorSpaceRelease(cs);
}
inline void wash(double y,double v,C a,C b,double s=1.,double e=1.){wash({0,y},{0,v},a,b,s,e);}
inline void gouge(P p,P h,P j,P e,double width,double tail=0){
 P a=(h-p).unit().perp()*(width*.648),b=(e-j).unit().perp()*(width*.591);
 P f=(e-j).unit().perp()*(tail*.5);
 M(p);B(h+a,j+b,e+f);L(e-f);B(j-b,h-a,p);
}
inline void slash(P p,P q,double width,double bow=0.){
 P h=(p+q)*.5,side=(q-p).perp().unit();h=h+side*bow;
 M(p);Q(h+side*width,q);Q(h-side*width,p);
}
inline void nick(P p,P q,double width,C k,double op=1,double bow=0.){
 slash(p,q,width,bow);fill(k,op);
}
inline void sweep(P p,P h,P j,P q,double width,C k,double op=1.){
 gouge(p,h,j,q,width);fill(k,op);
}
inline void ray(P p,P e,double width,C k,double op=1){
 M(p);L(e);stroke(k,width,op);
}
template<class F> inline void follow(F point,int n,double a=0.,double b=1.,bool begin=true){
 if(begin)M(point(a));else L(point(a));
 for(int i=1;i<=n;i++)L(point(mix(a,b,i/double(n))));
}
template<class F> inline void knife(F point,int steps,double width,C k,double op=1,double power=.65){
 auto off=[&](double t){
  return (point(min(1.,t+.001))-point(max(0.,t-.001))).unit().perp()*(.5*width*std::pow(max(0.,sin(t*pi)),power));
 };
 M(point(0.));for(int i=1;i<=steps;i++){double t=i/double(steps);L(point(t)+off(t));}
 for(int i=steps-1;i>=0;i--){double t=i/double(steps);L(point(t)-off(t));}fill(k,op);
}
struct Sheet{
 int w,h;
 Mat px;
 CGContextRef context,prev;
 Sheet(int width,int height):w(width),h(height),px((size_t)w*h*4),prev(plate){
  auto cs=CGColorSpaceCreateDeviceRGB();
  context=CGBitmapContextCreate(px.data(),w,h,8,w*4,cs,unsigned(kCGBitmapByteOrder32Big)|unsigned(kCGImageAlphaPremultipliedLast));
  CGColorSpaceRelease(cs);plate=context;
  move(0,h);scale(w/1920.,-h/1080.);
  CGContextSetLineCap(plate,kCGLineCapRound);CGContextSetLineJoin(plate,kCGLineJoinRound);
 }
 ~Sheet(){CGContextRelease(context);plate=prev;}
 Sheet(const Sheet&)=delete;
 Sheet&operator=(const Sheet&)=delete;
 Mat plain()const{Mat out(w*h*3);for(int i=0;i<w*h;i++)std::memcpy(out.data()+i*3,px.data()+i*4,3);return out;}
};
} // tide
