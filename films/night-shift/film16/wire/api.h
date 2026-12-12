#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <initializer_list>

// THE TRESPASSER. Metres and continuous absolute film seconds.
// Right-handed. +X along the cable from South to North, +Y up, +Z to
// the plaza. An observer at +Z sees +X to screen RIGHT. See PLAN.md.
namespace wire {
constexpr double pi=3.14159265358979323846,tau=pi*2;
constexpr double span=41.20, northRise=1.83, cableRadius=.0105;
constexpr double southDeck=-1.05,northDeck=.78,concourse=-416.15,plaza=-411.28;
constexpr double side=63.2,cornerCut=1.5,diagonal=(side-cornerCut)*.7071067811865475244;
constexpr double designW=1998,designH=1080;
inline double sat(double x){return std::clamp(x,0.,1.);}
inline double smooth(double a,double b,double x){double q=sat((x-a)/(b-a));return q*q*(3-2*q);}
inline double mix(double a,double b,double t){return a+(b-a)*t;}
struct V {
    double x=0,y=0,z=0;
    constexpr V operator-()const{return {-x,-y,-z};}
    constexpr V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
    constexpr V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
    constexpr V operator*(double s)const{return {x*s,y*s,z*s};}
    constexpr V operator/(double s)const{return *this*(1./s);}
    V& operator+=(V a){return *this=*this+a;}
    V& operator-=(V a){return *this=*this-a;}
    V& operator*=(double k){return *this=*this*k;}
    V& operator/=(double k){return *this=*this/k;}
};
constexpr V operator*(double k,V a){return a*k;}
constexpr double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
constexpr V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
constexpr double len2(V a){return dot(a,a);}
inline double len(V a){return std::sqrt(len2(a));}
inline V norm(V a){double q=len2(a);return q>1.e-24?a/std::sqrt(q):V{};}
inline V mix(V a,V b,double u){return a+(b-a)*u;}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
constexpr V south{-diagonal,southDeck,0},north{span+diagonal,northDeck,0};
constexpr V gridE{-.70710678118654752,0,.70710678118654752};
constexpr V gridN{ .70710678118654752,0,.70710678118654752};
constexpr V east{-.46947156278589,0,.88294759285893};
constexpr V northward{.88294759285893,0,.46947156278589};

// Display-referred pigments. RGB 0..255, opacity 0..1. Implicit hex.
// Supply finished local colour including sun/shade. Renderer adds aerial
// perspective, engraved depth edges and the grain of watercolour paper.
struct C {
    float r=0,g=0,b=0,a=1;
    constexpr C()=default;
    constexpr C(unsigned hex,double a=1):r((hex>>16)&255),g((hex>>8)&255),b(hex&255),a(a){}
    constexpr C(double r,double g,double b,double a=1):r(r),g(g),b(b),a(a){}
    constexpr C operator*(double k)const{return {r*k,g*k,b*k,a};}
    constexpr C operator+(C q)const{return {r+q.r,g+q.g,b+q.b,a};}
    constexpr C alpha(double k)const{return {r,g,b,a*k};}
};
inline C mix(C a,C b,double t){return {mix(a.r,b.r,t),mix(a.g,b.g,t),mix(a.b,b.b,t),mix(a.a,b.a,t)};}
struct Projected {
    double x,y,z,k; // (x,y) in DESIGN pixels, z axial distance in m, k px/m
    bool inside(double margin=0) const {return z>.028&&x>=-margin&&x<=designW+margin&&y>=-margin&&y<=designH+margin;}
};
struct Camera {
    V eye,right,up,forward;
    double focal=1800,cx=999,cy=540,focus=4,aperture=0;
    double depth(V a)const{return dot(a-eye,forward);}
    Projected project(V a)const{
        V v=a-eye;double z=dot(v,forward),k=focal/std::max(1.e-8,z);
        return {cx+dot(v,right)*k,cy-dot(v,up)*k,z,k};
    }
    V ray(double px,double py)const{return norm(forward*focal+right*(px-cx)+up*(cy-py));}
    bool visible(V a,double radius=0)const{
        V v=a-eye;double z=dot(v,forward);
        if(z+radius<=.028)return false;
        double u=dot(v,right)*focal+z*(cx-999),q=dot(v,up)*focal-z*(cy-540);
        return std::abs(u)<=z*999+radius*(focal+1200)&&std::abs(q)<=z*540+radius*(focal+900);
    }
};
// The pressure point is the weighted mean of grounded slippers in metres
// along X. force is a multiple of static body weight. side is signed lateral
// displacement in metres (+Z). The performer supplies balance(t) without
// calling cable(t). All other fields in the camera are independent of it.
struct Load {double x=0,force=1,side=0;};
struct Frame {
    double t;
    int w,h;
    Camera cam;
    V sun;                  // normalised direction TOWARD the sun
    Load load;
};
double crossing(double t);  // nominal continuous progression, in metres
Load balance(double t);     // PERFORMER
V birdAt(double t);         // GULL, body centre
Camera cameraAt(double t);  // no dependence on actor or gull
inline Frame view(double t,int width=1998,int height=1080){
    V sun=norm(V{-.248-.00014*t,.235+.000066*t,.937});
    return {t,width,height,cameraAt(t),sun,balance(t)};
}
V cable(double x,double t,Load load); // centre. Slipper rests .0105 m above
inline V cable(double x,const Frame&f){return cable(x,f.t,f.load);}
inline V cable(double x,double t){return cable(x,t,balance(t));}

// Optional analytic shading for planar faces, e.g. a fluted wall or water.
// The pointer is never retained. 'footprint' is m per design pixel at
// normal incidence. The position is perspective-correct, before depth bias.
using Shader=C(*)(V world,double footprint,const void* context);
struct Film;
class Canvas {
    Film* film;
public:
    const Frame& f;
    Canvas(Film* d,const Frame&frame):film(d),f(frame){}
    Projected project(V a)const{return f.cam.project(a);}
    bool visible(V a,double radius=0)const{return f.cam.visible(a,radius);}
    // Immediate z-buffer. Both faces visible. Bias in DESIGN pixels, positive
    // toward the eye. Paint solids before adding translucent details.
    void tri(V a,V b,V c,C colour,double bias=0);
    void tri(V a,V b,V c,C ca,C cb,C cc,double bias=0);
    void quad(V a,V b,V c,V d,C colour,double bias=0);
    void quad(V a,V b,V c,V d,C ca,C cb,C cc,C cd,double bias=0);
    void poly(std::initializer_list<V> convex,C colour,double bias=0);
    void surface(V a,V b,V c,V d,Shader shader,const void* context,double bias=0);
    void facet(V a,V b,V c,Shader shader,const void* context,double bias=0);
    // Widths are full diameters. line and taper in METRES. pen and nib
    // in DESIGN pixels. Round ends. Very thin strokes are area attenuated.
    void line(V a,V b,double width,C colour,double bias=.24);
    void taper(V a,V b,double wa,double wb,C colour,double bias=.24);
    void pen(V a,V b,double pixels,C colour,double bias=.24);
    void nib(V a,V b,double pa,double pb,C colour,double bias=.24);
    // A continuous ruling has square joins and owns a half-open interval
    // of the long axis. Widths are in design pixels, as for nib.
    void ruling(V a,V b,double pa,double pb,C colour,double bias=.24);
    void dot(V p,double radius,C colour,double bias=.25);     // radius in m
    void speck(V p,double radius,C colour,double bias=.25);   // radius in px
    void path(std::initializer_list<V> pts,double width,C colour,double bias=.24);
    void hatch(std::initializer_list<V> pts,double pixels,C colour,double bias=.24);
    void box(V lo,V hi,C top,C xFaces,C zFaces,double bias=0); // axis aligned
};
void paintCity(Canvas&,const Frame&);      // city/city.cpp
void paintTwins(Canvas&,const Frame&);     // twins/twins.cpp
void paintPerformer(Canvas&,const Frame&); // performer/performer.cpp
void paintGull(Canvas&,const Frame&);      // gull/gull.cpp
}
