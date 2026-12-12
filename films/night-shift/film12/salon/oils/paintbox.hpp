#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <memory>
#include <utility>
#include <vector>

namespace oils {
using std::min;
using std::max;
using std::abs;
constexpr double pi=3.14159265358979323846, tau=pi*2;
inline double sq(double v){return v*v;}
inline double sat(double a){return min(1.,max(0.,a));}
inline double ease(double x){x=sat(x);return x*x*(3-2*x);}
inline double step(double a,double b,double x){return ease((x-a)/(b-a));}
inline double pulse(double x,double at,double width){return exp(-sq((x-at)/width));}
inline double lerp(double a,double b,double t){return a+(b-a)*t;}
inline double radians(double angle){return angle*pi/180.;}
struct V{
    double x=0,y=0;
    constexpr V()=default;
    constexpr V(double x,double y):x(x),y(y){}
    V operator+(V r)const{return{x+r.x,y+r.y};}
    V operator-(V r)const{return{x-r.x,y-r.y};}
    V operator-()const{return{-x,-y};}
    V operator*(double f)const{return{x*f,y*f};}
    V operator/(double f)const{return *this*(1/f);}
    V& operator+=(V v){x+=v.x;y+=v.y;return *this;}
    V& operator-=(V v){x-=v.x;y-=v.y;return *this;}
    operator CGPoint()const{return{x,y};}
};
inline double dot(V a,V b){return a.x*b.x+a.y*b.y;}
inline double len(V a){return sqrt(dot(a,a));}
inline V unit(V a){return a/max(1e-12,len(a));}
inline V perp(V a){return {-a.y,a.x};}
inline V polar(double a){return {cos(a),sin(a)};}
inline V rotate(V a,double angle){return {cos(angle)*a.x-sin(angle)*a.y,sin(angle)*a.x+cos(angle)*a.y};}
inline V mix(V a,V b,double f){return a+(b-a)*f;}
inline V axis(V origin,V r,V u,double x,double y){return origin+r*x+u*y;}
struct Arc {
    V a,b,c,d;
    V at(double t)const{
        double h=1-t;return a*(h*h*h)+b*(3*h*h*t)+c*(3*h*t*t)+d*(t*t*t);
    }
    V dir(double t)const{
        return unit((b-a)*sq(1-t)+(c-b)*(2*t*(1-t))+(d-c)*sq(t));
    }
    V edge(double t,double d)const{return at(t)+perp(dir(t))*d;}
    Arc section(double x,double y)const{
        auto sl=[&](double t){return ((b-a)*sq(1-t)+(c-b)*(2*t*(1-t))+(d-c)*sq(t))*(y-x);};
        return{at(x),at(x)+sl(x),at(y)-sl(y),at(y)};
    }
    Arc operator+(V off)const{return {a+off,b+off,c+off,d+off};}
};
struct Rand{
    uint32_t s;
    explicit Rand(uint32_t seed):s(seed){}
    uint32_t bits(){
        uint32_t x=s+=0x9e3779b9U;
        x=(x^(x>>16))*0x7feb352dU;
        x=(x^(x>>15))*0x846ca68bU;
        return x^(x>>16);
    }
    double operator()(){return (bits()>>8)*0x1p-24;}
    double operator()(double lo,double hi){return lerp(lo,hi,(*this)());}
    int number(int n){return int((*this)()*n);}
    V scatter(double x,double y){return {(*this)(-x,x),(*this)(-y,y)};}
};
struct C{
    double r=0,g=0,b=0,a=1;
    constexpr C()=default;
    constexpr C(unsigned hex,double alpha=1):r((hex>>16)&255),g((hex>>8)&255),b(hex&255),a(alpha){}
    constexpr C(double red,double green,double blue,double alpha):r(red),g(green),b(blue),a(alpha){}
    C alpha(double f)const{return{r,g,b,f*a};}
    C operator*(double f)const{return{r*f,g*f,b*f,a};}
};
inline C mix(C a,C b,double f){
    return {lerp(a.r,b.r,f),lerp(a.g,b.g,f),lerp(a.b,b.b,f),lerp(a.a,b.a,f)};
}
struct Stop{double x;C ink;};
using Stops=std::initializer_list<Stop>;
inline CGColorSpaceRef space(){
    static CGColorSpaceRef cs=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    return cs;
}
struct Pigment {
    CGGradientRef gradient;
    explicit Pigment(Stops stops) {
        CGFloat colors[4*24]{},at[24]{};
        int n=0;
        for(const auto& c:stops){
            if(n==24)break;
            colors[4*n]=sat(c.ink.r/255.);
            colors[4*n+1]=sat(c.ink.g/255.);
            colors[4*n+2]=sat(c.ink.b/255.);
            colors[4*n+3]=sat(c.ink.a);at[n++]=c.x;
        }
        gradient=CGGradientCreateWithColorComponents(space(),colors,at,n);
    }
    ~Pigment(){CGGradientRelease(gradient);}
    operator CGGradientRef()const{return gradient;}
};
// A small vocabulary of absolute pen moves. Paths stay in world space so
// a fitted fold, a transparent glaze and its final dry brush can share a cut.
struct Path {
    CGMutablePathRef q=CGPathCreateMutable();
    Path()=default;
    Path(const Path& p):q(CGPathCreateMutableCopy(p.q)){}
    Path(Path&& p):q(std::exchange(p.q,nullptr)){}
    Path& operator=(const Path& p){
        if(this!=&p){if(q)CGPathRelease(q);q=CGPathCreateMutableCopy(p.q);}
        return *this;
    }
    ~Path(){if(q)CGPathRelease(q);}
    Path& M(V a){CGPathMoveToPoint(q,nullptr,a.x,a.y);return *this;}
    Path& L(V a){CGPathAddLineToPoint(q,nullptr,a.x,a.y);return *this;}
    Path& Q(V a,V b){CGPathAddQuadCurveToPoint(q,nullptr,a.x,a.y,b.x,b.y);return *this;}
    Path& B(V a,V b,V c){CGPathAddCurveToPoint(q,nullptr,a.x,a.y,b.x,b.y,c.x,c.y);return *this;}
    Path& arc(const Arc& a){return B(a.b,a.c,a.d);}
    Path& close(){CGPathCloseSubpath(q);return *this;}
    Path& ellipse(V p,double x,double y,double angle=0) {
        auto m=CGAffineTransformMakeTranslation(p.x,p.y);
        m=CGAffineTransformRotate(m,angle);
        CGPathAddEllipseInRect(q,&m,CGRectMake(-x,-y,2*x,2*y));return *this;
    }
    Path& rect(double x,double y,double w,double h){CGPathAddRect(q,nullptr,CGRectMake(x,y,w,h));return *this;}
    Path(std::initializer_list<V> points){
        bool first=true;for(auto a:points){if(first)M(a);else L(a);first=false;}close();
    }
    Path(const Arc& a){M(a.a);arc(a);}
    Path(const char* d){
        auto blanks=[&](){while(*d&&(*d<=32||*d==','))++d;};
        auto val=[&](){blanks();char* end=nullptr;double value=strtod(d,&end);d=end;return value;};
        auto pair=[&](){double x=val(),y=val();return V(x,y);};
        char cmd=0;
        while(*d){
            blanks();if(!*d)break;
            if(*d>='A'&&*d<='Z')cmd=*d++;
            else if(!((*d>='0'&&*d<='9')||*d=='-'||*d=='.'||*d=='+'))break;
            if(cmd=='M'){M(pair());cmd='L';}
            else if(cmd=='L')L(pair());
            else if(cmd=='Q'){V x=pair(),y=pair();Q(x,y);}
            else if(cmd=='C'){V x=pair(),y=pair(),z=pair();B(x,y,z);}
            else if(cmd=='Z'){close();cmd=0;}
            else break;
        }
    }
};
inline Path oval(V p,double w,double h,double angle=0){Path a;a.ellipse(p,w,h,angle);return a;}
inline Path rect(double x,double y,double w,double h){Path a;a.rect(x,y,w,h);return a;}
struct Box{
    double x,y,w,h;
    double right()const{return x+w;}
    double bottom()const{return y+h;}
    bool touches(double l,double r)const{return r>=x&&l<=right();}
    operator CGRect()const{return CGRectMake(x,y,w,h);}
};
struct Pen {
    CGContextRef c;Box clip;
    Pen(CGContextRef c,Box bounds):c(c),clip(bounds){
        CGContextSetLineCap(c,kCGLineCapRound);
        CGContextSetLineJoin(c,kCGLineJoinRound);
    }
    void push()const{CGContextSaveGState(c);}
    void pop()const{CGContextRestoreGState(c);}
    void move(V p)const{CGContextTranslateCTM(c,p.x,p.y);}
    void turn(double a)const{CGContextRotateCTM(c,a);}
    void scale(double x,double y)const{CGContextScaleCTM(c,x,y);}
    void opacity(double a)const{CGContextSetAlpha(c,a);}
    void begin(const Path& p)const{CGContextBeginPath(c);CGContextAddPath(c,p.q);}
    void cut(const Path& p)const{begin(p);CGContextClip(c);}
    void limit(Box b)const{CGContextClipToRect(c,b);}
    void tint(C ink)const{CGContextSetRGBFillColor(c,sat(ink.r/255.),sat(ink.g/255.),sat(ink.b/255.),sat(ink.a));}
    void fill(const Path& p,C ink)const{tint(ink);begin(p);CGContextFillPath(c);}
    void fillBox(Box b,C ink)const{tint(ink);CGContextFillRect(c,b);}
    void stroke(const Path& p,C ink,double w)const{
        if(w<=0||ink.a<=0)return;
        CGContextSetLineWidth(c,w);CGContextSetRGBStrokeColor(c,sat(ink.r/255.),sat(ink.g/255.),sat(ink.b/255.),sat(ink.a));
        begin(p);CGContextStrokePath(c);
    }
    void line(V a,V b,C ink,double w)const{Path f;f.M(a).L(b);stroke(f,ink,w);}
    void dot(V a,double r,C ink)const{tint(ink);CGContextFillEllipseInRect(c,CGRectMake(a.x-r,a.y-r,2*r,2*r));}
    void dab(V p,double r,double h,double angle,C ink)const{fill(oval(p,r,h,angle),ink);}
    void sweep(V a,V b,Stops color)const{
        Pigment g(color);
        CGContextDrawLinearGradient(c,g,a,b,kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);
    }
    void wash(const Path& p,V a,V b,Stops color)const{push();cut(p);sweep(a,b,color);pop();}
    void halo(V pt,double rx,double ry,double angle,Stops stops,bool outside=false)const{
        Pigment g(stops);
        push();move(pt);turn(angle);scale(rx,ry);
        CGContextDrawRadialGradient(c,g,CGPointZero,0,CGPointZero,1,outside?kCGGradientDrawsAfterEndLocation:0);
        pop();
    }
    void glow(V p,double rx,double ry,C ink,double theta=0)const{
        if(rx<.01||ry<.01||ink.a<=0)return;
        halo(p,rx,ry,theta,{{0,ink},{.37,ink.alpha(.72)},{.72,ink.alpha(.22)},{1,ink.alpha(0)}});
    }
    void glaze(const Path& p,V a,double rx,double ry,Stops color,double angle=0)const{
        push();cut(p);halo(a,rx,ry,angle,color,true);pop();
    }
    // A pressure stroke, cubic on both sides with separately cut ends.
    void lick(const Arc& a,double r0,double r1,double r2,double r3,C ink)const{
        V k0=perp(a.dir(0))*r0,k1=perp(a.dir(.32))*r1,k2=perp(a.dir(.68))*r2,k3=perp(a.dir(1))*r3;
        Path p;p.M(a.a-k0).B(a.b-k1,a.c-k2,a.d-k3).L(a.d+k3).B(a.c+k2,a.b+k1,a.a+k0).close();fill(p,ink);
    }
    void slash(const Arc& a,double w,C ink)const{lick(a,.06*w,.83*w,.56*w,.015*w,ink);}
    void dash(V a,V b,double w,C ink)const{
        V v=perp(unit(b-a))*w;Path p;p.M(a).Q(mix(a,b,.39)+v,b).Q(mix(a,b,.62)-v,a);fill(p,ink);
    }
    void load(const Arc& a,double w,C ink,int hairs,int seed)const{
        Rand rnd(seed);
        slash(a,w,ink.alpha(.83));
        for(int j=0;j<hairs;j++){
            double k=rnd(-.47,.47)*w,b=rnd(.00,.32),e=rnd(.71,1.);
            Arc q=a.section(b,e);
            q.a+=perp(a.dir(b))*(k*.54);
            q.b+=perp(a.dir(.28))*(k*1.24);
            q.c+=perp(a.dir(.72))*(k*1.18);
            q.d+=perp(a.dir(e))*(k*.31);
            C hue=ink*rnd(.81,1.23);
            lick(q,.12,rnd(.5,1.8)*.053*w,rnd(.5,1.8)*.037*w,.05,hue.alpha(rnd(.17,.64)));
        }
    }
};
} // namespace oils
