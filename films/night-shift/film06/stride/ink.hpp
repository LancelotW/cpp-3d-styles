#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>
#include <utility>
#include <numeric>
#include <functional>
#include <iostream>
#include <chrono>

namespace plate {
using std::clamp;
using std::max;
using std::min;
using std::sin;
using std::cos;
using std::string;
using std::vector;
using Ink=uint32_t;
constexpr Ink paper=0xf7ecd1, corn=0xffc44d, fire=0xf35030, track=0xe43a25, red=0xe62372, blue=0x1842a1,
  bruise=0x241a48, night=0x151328, lagoon=0x008e80, pine=0x024d46, umber=0x572033;
constexpr double PI=3.14159265358979323846;
struct V{
 double x=0,y=0;
 V operator+(V p)const{return {x+p.x,y+p.y};}
 V operator-(V p)const{return {x-p.x,y-p.y};}
 V operator*(double s)const{return {x*s,y*s};}
 V operator/(double s)const{return {x/s,y/s};}
 V norm()const{double l=std::hypot(x,y);return *this/(l>1e-9?l:1);}
 V perp()const{return {-y,x};}
 double len()const{return std::hypot(x,y);}
};
inline double sat(double a){return clamp(a,0.,1.);}
inline double sq(double a){return a*a;}
inline double ease(double a){a=sat(a);return a*a*(3-2*a);}
inline double E(double a,double b,double x){return ease((x-a)/(b-a));}
inline double ramp(double a,double b,double x){return sat((x-a)/(b-a));}
inline double lerp(double a,double b,double p){return a+p*(b-a);}
inline V mid(V a,V b,double p=.5){return a+(b-a)*p;}
inline V polar(double a,double r=1){return {r*cos(a),r*sin(a)};}
inline double fract(double a){return a-floor(a);}
inline uint32_t mix32(uint32_t x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);}
inline double u(uint32_t s,int i=0){return (mix32(s^((uint32_t)i*0x9e3779b9U))>>8)*(1./16777216.);}
inline double sym(uint32_t s,int i=0){return u(s,i)*2-1;}
inline double nois(double a,int seed=0){int f=(int)floor(a);return lerp(sym(seed,f),sym(seed,f+1),ease(a-f));}
inline double jitter(double x,int seed){return .58*nois(x,seed)+.27*nois(x*3.13,seed+73)+.15*nois(x*8.7,seed+113);}
inline Ink dye(Ink a,Ink b,double f){f=sat(f);uint32_t l=0;for(int shift=0;shift<24;shift+=8)l|=uint32_t(lerp((a>>shift)&255,(b>>shift)&255,f)+.5)<<shift;return l;}
inline Ink pick(std::initializer_list<Ink> palette,int id){return *(palette.begin()+size_t(u(id,73)*palette.size()));}
inline CGContextRef g=nullptr;
inline int width=0,height=0;
inline double sec=0,film=0;
inline string scene;
inline bool study=false;
inline void ink(Ink col,double a=1){CGContextSetRGBFillColor(g,((col>>16)&255)/255.,((col>>8)&255)/255.,(col&255)/255.,a);}
inline void pen(Ink col,double w,double a=1){CGContextSetRGBStrokeColor(g,((col>>16)&255)/255.,((col>>8)&255)/255.,(col&255)/255.,a);CGContextSetLineWidth(g,w);}
inline void save(){CGContextSaveGState(g);}
inline void restore(){CGContextRestoreGState(g);}
inline void translate(double x,double y){CGContextTranslateCTM(g,x,y);}
inline void scale(double x,double y){CGContextScaleCTM(g,x,y);}
inline void turn(double a){CGContextRotateCTM(g,a);}
inline void skew(double sx,double sy,double sh,double sv,double x,double y){CGContextConcatCTM(g,CGAffineTransformMake(sx,sy,sh,sv,x,y));}
inline void opacity(double a){CGContextSetAlpha(g,a);}
inline void move(V v){CGContextMoveToPoint(g,v.x,v.y);}
inline void to(V v){CGContextAddLineToPoint(g,v.x,v.y);}
inline void thru(V a,V b,V p){CGContextAddCurveToPoint(g,a.x,a.y,b.x,b.y,p.x,p.y);}
inline void thru(V a,V p){CGContextAddQuadCurveToPoint(g,a.x,a.y,p.x,p.y);}
inline void close(){CGContextClosePath(g);}
inline void begin(){CGContextBeginPath(g);}
inline void fill(Ink c,double a=1){ink(c,a);CGContextFillPath(g);}
inline void stroke(Ink c,double w,double a=1){if(w<=0){begin();return;}pen(c,w,a);CGContextStrokePath(g);}
inline void clip(){CGContextClip(g);}
inline void clip(double x,double y,double w,double h){CGContextClipToRect(g,CGRectMake(x,y,w,h));}
inline void rect(double x,double y,double w,double h,Ink c,double a=1){ink(c,a);CGContextFillRect(g,CGRectMake(x,y,w,h));}
inline void flood(Ink c){rect(-2,-2,2004,1004,c);}
inline void oval(V p,double rx,double ry,Ink c,double a=1){
 if(rx<.000001||ry<.000001)return;
 ink(c,a);CGContextFillEllipseInRect(g,CGRectMake(p.x-rx,p.y-ry,2*rx,2*ry));
}
inline void disc(V p,double r,Ink c,double a=1){oval(p,r,r,c,a);}
inline void ring(V p,double r,double w,Ink c,double a=1){if(r<=0||w<=0)return;pen(c,w,a);CGContextStrokeEllipseInRect(g,CGRectMake(p.x-r,p.y-r,2*r,2*r));}
inline void path(std::initializer_list<V> ps){begin();bool first=true;for(auto p:ps){if(first)move(p);else to(p);first=false;}}
inline void path(const vector<V>&ps){begin();if(ps.empty())return;move(ps.front());for(size_t i=1;i<ps.size();++i)to(ps[i]);}
inline void poly(std::initializer_list<V> ps,Ink c,double a=1){path(ps);close();fill(c,a);}
inline void poly(const vector<V>&ps,Ink c,double a=1){path(ps);close();fill(c,a);}
inline void seg(V a,V b,double w,Ink c,double alpha=1){begin();move(a);to(b);stroke(c,w,alpha);}
inline void line(std::initializer_list<V> ps,double w,Ink c,double a=1){path(ps);stroke(c,w,a);}
inline void line(const vector<V>&ps,double w,Ink c,double a=1){path(ps);stroke(c,w,a);}
inline void cap(bool round=true){CGContextSetLineCap(g,round?kCGLineCapRound:kCGLineCapButt);}
inline void join(bool round=true){CGContextSetLineJoin(g,round?kCGLineJoinRound:kCGLineJoinMiter);}
inline void rough(V a,V b,double w,double amp,int id,Ink c,double alpha=1){
 V d=b-a,n=d.norm().perp(); int k=clamp((int)(d.len()/4),4,320);
 begin();move(a);for(int i=1;i<k;++i)to(a+d*(double(i)/k)+n*(amp*jitter(i*.41,id)));to(b);stroke(c,w,alpha);
}
// Individual broken dry-brush strokes. These occupy selected forms on the plate.
// The optical tooth of the whole print is applied once, at the edit.
inline void brush(V a,V b,double w,int id,Ink c,double alpha=1){
 V d=b-a,n=d.norm().perp();int k=clamp(int(d.len()/5),5,120);
 for(int j=0;j<4;j++){
   double start=j==0?0:.25*u(id,321+j),end=j==0?1:1-.22*u(id,243+j);
   double off=j==0?0:(j%2?1:-1)*w*(.4+.24*u(id,j+4));
   double z=j==0?.38:.031+.059*u(id,63+j);
   begin();move(a+d*start+n*off);
   for(int i=1;i<=k;++i){double q=double(i)/k,t=lerp(start,end,q);to(a+d*t+n*(off+w*(z*(.4+.58*sin(t*PI))+.1*jitter(t*9,id+97*j))));}
   for(int i=k;i>=0;--i){double q=double(i)/k,t=lerp(start,end,q);to(a+d*t+n*(off-w*(z*(.4+.58*sin(t*PI))+.1*jitter(t*9,id+71*j+301))));}
   close();fill(c,alpha);
 }
}
inline void spark(V p,double r,int id,Ink c,double a=1){
 double angle=sym(id,1)*.36;
 begin();for(int i=0;i<16;i++){double f=i%2?.10:((i%4==0)?1:.46);V pt=p+polar(i*PI/8+angle,f*r);if(i==0)move(pt);else to(pt);}close();fill(c,a);
}
inline void curved(V a,V b,V c,V d,Ink color,double w,double alpha=1){begin();move(a);thru(b,c,d);stroke(color,w,alpha);}
inline void foundation(CGContextRef ctx,int w,int h){
 g=ctx;width=w;height=h;
 CGContextSetAllowsAntialiasing(g,true);
 CGContextSetShouldAntialias(g,true);
 cap();join();
 translate(0,h);scale(w/2000.,-h/1000.);
}
}
