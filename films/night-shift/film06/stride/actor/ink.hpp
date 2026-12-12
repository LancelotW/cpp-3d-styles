#pragma once
#include "anatomy.hpp"
#include <CoreGraphics/CoreGraphics.h>
namespace actor { namespace stencil {
using namespace motion;
using C=CGContextRef;
using Colour=unsigned;
inline unsigned twist(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
struct Dice{
    unsigned state;
    explicit Dice(unsigned s):state(s){}
    double operator()(double a=0,double b=1){return mix(a,b,twist(state+=0x9e3779b9)*2.3283064365386963e-10);}
};
inline Colour tint(Colour a,Colour b,double x){
    int n=0;for(int bit=0;bit<=16;bit+=8)n|=int(.5+mix((a>>bit)&255,(b>>bit)&255,cap(x)))<<bit;
    return n;
}
inline void ink(C c,Colour v,double alpha=1){CGContextSetRGBFillColor(c,((v>>16)&255)/255.,((v>>8)&255)/255.,(v&255)/255.,alpha);}
inline void m(C c,double x,double y){CGContextMoveToPoint(c,x,y);}
inline void m(C c,Pt p){m(c,p.x,p.y);}
inline void l(C c,double x,double y){CGContextAddLineToPoint(c,x,y);}
inline void l(C c,Pt p){l(c,p.x,p.y);}
inline void q(C c,double x,double y,double a,double b){CGContextAddQuadCurveToPoint(c,x,y,a,b);}
inline void q(C c,Pt a,Pt b){q(c,a.x,a.y,b.x,b.y);}
inline void b(C c,double x,double y,double a,double h,double i,double j){CGContextAddCurveToPoint(c,x,y,a,h,i,j);}
inline void b(C c,Pt a,Pt d,Pt f){b(c,a.x,a.y,d.x,d.y,f.x,f.y);}
inline void fill(C c){CGContextFillPath(c);}
inline void dot(C c,double x,double y,double rx,double ry){CGContextFillEllipseInRect(c,CGRectMake(x-rx,y-ry,rx*2,ry*2));}
inline void save(C c){CGContextSaveGState(c);}
inline void end(C c){CGContextRestoreGState(c);}
inline void move(C c,Pt p){CGContextTranslateCTM(c,p.x,p.y);}
inline void turn(C c,double x){CGContextRotateCTM(c,x);}
inline void shape(C c,std::initializer_list<Pt> p){auto i=p.begin();m(c,*i++);while(i<p.end())l(c,*i++);fill(c);}
inline void cut(C c,Pt a,Pt bend,Pt d,double w){
    auto n=(d-a).unit().perp()*w;
    m(c,a);q(c,bend+n,d);q(c,bend-n,a);
}
inline void flick(C c,Pt a,Pt d,double w,double bend=0){auto n=(d-a).unit().perp();cut(c,a,mix(a,d,.49)+n*bend,d,w);}
inline void curve(C c,Pt a,Pt d,Pt h,Pt z,double w){
    Pt v=(d-a).unit().perp()*w,u=(z-h).unit().perp()*w;
    m(c,a);b(c,d+v,h+u,z);b(c,h-u*.56,d-v*.56,a);
}
inline void align(C c,Pt a,double angle=0.){save(c);move(c,a*1000.);turn(c,angle);}
inline void bone(C c,Pt a,Pt d,double span){
    Pt axis=(d-a).unit();save(c);move(c,a*1000.);
    double scale=(d-a).length()*1000./span;
    CGContextConcatCTM(c,CGAffineTransformMake(axis.y,-axis.x,axis.x*scale,axis.y*scale,0,0));
}
inline Pt relative(Pt p,Pt a,double b){return rot((p-a)*1000.,-b);}
struct Block {
    C c;const Pose& p;int style;
    // Indigo key, red and yellow (in the high lights), turquoise, deep
    // green and a pink second pull. Other colours are their overprints.
    Colour night=0x17152e, inkBlue=0x271b46,shade=0x3b1d38, flesh=0x6a2d2f,
        terra=0xa5432e,glow=0xdf5930,rim=0xffb74b,wine=0x7e2751,
        green=0x024d46,deep=0x072b36,pool=0x00816c,light=0x12aa88,
        yellow=0xffc54c,honey=0xdc7e23,paper=0xf8edd2,bone=0xdac9a2,
        chalk=0xfff6df,cold=0x8c8794,lapis=0x294688,red=0xf44b2f;
    bool mono()const{return style==1;}
    bool win()const{return p.victor||style==2;}
    void paint(Colour plate,double alpha=1)const{if(!mono())ink(c,plate,alpha);}
    void strike(Colour plate,double alpha=1)const{paint(plate,alpha);fill(c);}
    Block(C ctx,const Pose& pose,int s):c(ctx),p(pose),style(s){
        if(style==2||p.victor){
            shade=0x3c2236;flesh=0x763129;terra=0xaf4a25;glow=0xed6a2e;
            green=0x00714a;deep=0x034339;pool=0x00a96c;light=0x78bf80;
        }else if(style==3){
            double a=step(56.27,57.72,p.clock);
            night=0x101128;inkBlue=0x181435;shade=tint(0x271b3c,shade,a);
            flesh=tint(0x382244,flesh,a);terra=tint(0x54344e,terra,a);
            glow=tint(0x9f4552,glow,a);rim=tint(0x78dab8,rim,a);
            green=tint(0x073737,green,a);pool=tint(0x0c6059,pool,a);
            light=tint(0x28a28a,light,a);yellow=tint(0xa7a16a,yellow,a);honey=tint(0x71664e,honey,a);
            paper=tint(0xadbbb4,paper,a);bone=tint(0x7e8a94,bone,a);chalk=tint(0xd4e8c1,chalk,a);
        }else if(style==4){
            night=0x16132b;shade=0x3e1a3c;flesh=0x713039;terra=0xbd4736;
            glow=0xfc6435;rim=0xffb447;wine=0x9a2752;pool=0x068174;
        }else if(style==5){
            night=0x36143a;inkBlue=0x521033;shade=0x771839;flesh=0xa92839;terra=0xe74027;
            glow=0xff7529;rim=0xffdb62;green=0x951a32;deep=0x501338;pool=0xcf2a2b;light=0xf44e23;
            yellow=0xffcd4c;honey=0xe46b22;paper=0xffdf88;bone=0xeeb05c;chalk=0xffed99;cold=0xba543d;lapis=0x78143a;
        }
    }
};
} }
