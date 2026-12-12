#pragma once

#include <CoreGraphics/CoreGraphics.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <string>

namespace crowd {

struct P { double x, y, h; };

namespace gallery {

using Pigment = uint32_t;
using Seed = uint32_t;

static constexpr Pigment indigo = 0x151328, night = 0x211838, blackberry = 0x321943,
                         cava = 0x701e45, vermilion = 0xf35030, gold = 0xffc44d,
                         bone = 0xf7ecd1, pink = 0xe62372, lapis = 0x1842a1,
                         teal = 0x008e80;
static constexpr double turn = 6.283185307179586;
inline int quotient(int n, int d) { return n < 0 ? (n-d+1)/d : n/d; }
inline int mod(int n, int d) { int a=n%d; return a<0 ? a+d : a; }
inline Seed hash(Seed a) {
    a^=a>>16; a*=0x7feb352dU; a^=a>>15; a*=0x846ca68bU; return a^(a>>16);
}
inline Seed key(int i,int r) { return hash(0x319aefb9u+Seed(i)*0x19426d87u+Seed(r)*0x9e3779b9u); }
inline double rand(Seed a,int n=0) { return (hash(a+Seed(n)*0x6ac98519u)>>8)*(1./16777216.); }
inline double sat(double x) { return std::max(0.,std::min(1.,x)); }
inline double ease(double a,double b,double x) { double t=sat((x-a)/(b-a)); return t*t*(3.-2.*t); }
inline double lerp(double a,double b,double t) { return a+t*(b-a); }
inline Pigment mix(Pigment a,Pigment b,double t) {
    if(t<=0) return a; if(t>=1) return b;
    const int k=int(t*256.+.5), q=256-k;
    return (((q*(a&0xff00ff)+k*(b&0xff00ff))>>8)&0xff00ff) |
           (((q*(a&0x00ff00)+k*(b&0x00ff00))>>8)&0x00ff00);
}
struct V {
    double x,y;
    V operator+(V a) const { return {x+a.x,y+a.y}; }
    V operator-(V a) const { return {x-a.x,y-a.y}; }
    V operator*(double f) const { return {x*f,y*f}; }
};
inline V lerp(V a,V b,double t) { return a+(b-a)*t; }
inline V normal(V a) {
    double n=1./std::sqrt(a.x*a.x+a.y*a.y+1e-8);
    return {-a.y*n,a.x*n};
}

// Artwork is cut locally, in hundredths of a spectator's height, y up.
// Brush coordinates become film-space coordinates before entering Quartz.
struct Ink {
    CGContextRef c;
    double x,y,w,h;
    Pigment last=0xffffffffu;
    Ink(CGContextRef target, P mark, double size, double sign=1.)
        : c(target), x(mark.x), y(mark.y), w(mark.h*size*sign*.01), h(mark.h*size*.01) {}
    CGPoint at(V p) const { return {x+p.x*w,y-p.y*h}; }
    void set(Pigment a) {
        if (a==last) return;
        last=a;
#if defined(CROWD_INK_TEST)
        double v=(((a>>16)&255)*.24+((a>>8)&255)*.64+(a&255)*.12)/255.;
        v=v<.313?.079:(v<.56?.425:.917);
        CGContextSetRGBFillColor(c,v,v,v,1.);
#else
        CGContextSetRGBFillColor(c,((a>>16)&255)/255.,((a>>8)&255)/255.,(a&255)/255.,1.);
#endif
    }
    void cut(Pigment a,std::initializer_list<V> points) {
        CGPoint p[40]; int n=0;
        for (auto v : points) p[n++]=at(v);
        set(a); CGContextBeginPath(c); CGContextAddLines(c,p,n); CGContextFillPath(c);
    }
    void cut(Pigment a,V base,std::initializer_list<V> points) {
        CGPoint p[40]; int n=0;
        for(auto v:points) p[n++]=at(base+v);
        set(a); CGContextBeginPath(c); CGContextAddLines(c,p,n); CGContextFillPath(c);
    }
    void taper(Pigment a,V p,V q,double wa,double wb) {
        V d=normal(q-p);
        cut(a,{p+d*wa,q+d*wb,q-d*wb,p-d*wa});
    }
    void oval(Pigment a,V p,double rx,double ry) {
        // Slightly uneven polygon. Keeps lunettes and hands in the same cut style.
        cut(a,{{p.x-.83*rx,p.y+.51*ry},{p.x-.32*rx,p.y+ry},
               {p.x+.48*rx,p.y+.86*ry},{p.x+rx,p.y+.26*ry},
               {p.x+.92*rx,p.y-.61*ry},{p.x+.28*rx,p.y-ry},
               {p.x-.61*rx,p.y-.83*ry},{p.x-rx,p.y-.26*ry}});
    }
};

struct Dress {
    Pigment cloth, seam, pants, face, shade, hair, edge, accent, shadow;
};

// In daylight a few large areas run hot or cool. Garments on adjacent seats
// borrow their dominant ink from the same pool, as if pulled in one pass.
inline Dress wardrobe(Seed a,int i,int row,double dusk,double risen,bool small) {
    static constexpr Pigment day[] = {
        0xf43d27,0xe12160,0xfe722c,0xffbd38,0xffd55c,0xffecd0,0xf9e8bb,0xfff5d9,
        0x158d82,0x5cc6ac,0x1a589f,0x253d8d,0x282346,0xaf1949,0xf57172,0xfad79b};
    static constexpr Pigment low[] = {
        0xc4363b,0xd82962,0xe9633d,0xee9738,0xf7b851,0xebb789,0xdeb39b,0xecd1a4,
        0x147378,0x44a49b,0x374b91,0x3c397f,0x572143,0x9f204d,0xe16666,0xde8956};
    static constexpr Pigment skin[] = {
        0x8e3c39,0xe48a55,0xb5583f,0xe87745,0x9d4635,0xf29961,0xda663b,0x77323a,
        0xf8a976,0xf5b16a,0xe07b43,0xf6b879,0xd37246,0xc15b3e,0xf69850,0x9c4332};
    static constexpr Pigment slacks[]={0x221c3d,0x353269,0x086062,0x221836,0x672640,0x223067,0xe69c5a,0x34254a};
    static constexpr Pigment hair[]={0x171327,0x181325,0x25162e,0x4d1f35,0x251329,0x171328,0x37182c,0x301831};
    int wave=mod(quotient(i+row*2+int(4*std::sin(i*.044)),12)+quotient(row,7)*3,8);
    int col=(a>>7)&15;
    if((a&7)<3) {
        constexpr int families[]={1,2,4,6,9,10,12,14};
        col=mod(families[wave]+int((a>>11)&1),16);
    }
    bool leader=(i==20&&row==3);
    if(leader) col=7;
    if(i==21&&row==3) col=3;
    if(i==19&&row==2) col=1;
    Pigment cloth=mix(day[col],low[col],dusk), face=skin[(a>>24)&15];
    double dim=dusk*(.19+.21*sat(row/30.)+.16*(1.-risen));
    if(leader) dim*=.28;
    cloth=mix(cloth,night,dim);
    const auto shadow=mix(0x241a48,0x100e28,dusk);
    auto shade=mix(0x672038,0x431639,dusk);
    auto head=hair[(a>>19)&7];
    if ((a&127)==28) head=mix(0xd99a67,0xad775f,dusk);
    if ((a&255)==96 || (a&127)==3) head=mix(0xc2a899,0xb97b83,dusk);
    auto pants=mix(slacks[(a>>15)&7],night,.29*dusk);
    auto edge=mix((a&16)?0xffdf76:0xfff2c6,(a&16)?0xffa93c:0xffcc81,dusk);
    face=mix(face,0x991f46,dusk*.30);
    auto accent=mix(day[(col+3+(a&3))&15],cava,dusk*.26);
    return {cloth,small?shadow:mix(cloth,shadow,.50),pants,face,shade,head,edge,accent,shadow};
}

} // namespace gallery
} // namespace crowd
