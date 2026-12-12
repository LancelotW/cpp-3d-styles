#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <chrono>
#include "bake.h"
#include <memory>
#include <utility>

namespace pompeii {
using namespace baker;
using std::min;using std::max;using std::abs;using std::sqrt;using std::vector;
constexpr float pi=3.14159265359f,tau=2*pi,deg=pi/180;

inline float sq(float a){return a*a;}
inline float fourth(float a){return sq(sq(a));}
inline float sat(float x){return max(0.f,min(1.f,x));}
inline float lerp(float a,float b,float t){return a+t*(b-a);}
inline float smooth(float a,float b,float x){float t=sat((x-a)/(b-a));return t*t*(3.f-2.f*t);}
inline float ease(float x){x=sat(x);return sq(x)*x*(10+x*(-15+x*6));}
inline float fract(float x){return x-floorf(x);}
inline float line(float x,float p){return abs(fract(x/p+.5f)-.5f)*p;}
inline uint32_t hash(uint32_t a){a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;return a^(a>>16);}
inline float h2(int x,int y,uint32_t seed=0){return float(hash(uint32_t(x)*0x1f123bb5u+uint32_t(y)*0x54a3d27bu+seed)>>8)*5.96046448e-8f;}
struct Rand {
    unsigned a;
    float next(){a+=0x9e3779b9u;return float(hash(a)>>8)*5.96046448e-8f;}
    float operator()(float l=0,float h=1){return lerp(l,h,next());}
    int pick(int n){return int(next()*n);}
};
inline float noise(float x,float y){
    int i=int(floorf(x)),j=int(floorf(y));float u=x-i,v=y-j;
    u=u*u*(3-2*u);v=v*v*(3-2*v);
    return lerp(lerp(h2(i,j),h2(i+1,j),u),lerp(h2(i,j+1),h2(i+1,j+1),u),v);
}
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline V radial(float q){return {cosf(q),sinf(q),0};}
inline V polar(float q,float r,float z=0){return {cosf(q)*r,sinf(q)*r,z};}
inline V axis(V v){return norm(cross(v,abs(v.y)<.8f?Y:X));}
inline V refl(V eye,V n){return n*(2*dot(n,eye))-eye;}
struct T{
    V p,x,y,z;
    constexpr T(V o={},V a=X,V b=Y,V c=Z):p(o),x(a),y(b),z(c){}
    V vec(V v)const{return x*v.x+y*v.y+z*v.z;}
    V operator()(V v)const{return p+vec(v);}
    T operator*(const T&a)const{return {(*this)(a.p),vec(a.x),vec(a.y),vec(a.z)};}
    V localDir(V v)const{return {dot(v,x),dot(v,y),dot(v,z)};}
    V local(V v)const{return localDir(v-p);}
};
inline T at(V p){return T(p);}
inline T relative(const T&from,const T&to){
    return {from.local(to.p),from.localDir(to.x),from.localDir(to.y),from.localDir(to.z)};
}
inline T rx(float a){float c=cosf(a),s=sinf(a);return {{},X,{0,c,s},{0,-s,c}};}
inline T ry(float a){float c=cosf(a),s=sinf(a);return {{},{c,0,-s},Y,{s,0,c}};}
inline T rz(float a){float c=cosf(a),s=sinf(a);return {{},{c,s,0},{-s,c,0},Z};}
inline T along(V p,V dir){
    V z=norm(dir),x=axis(z),y=cross(z,x);return {p,x,y,z};
}

struct Camera {
    V eye, aim;
    float angle, focus, aperture, roll;
    float h=.5f, v=.5f;
};
struct Lens{
    int w,h;V eye,forward,side,up;
    float f,cx,cy;
    Lens(Camera c,int W,int H):w(W),h(H),eye(c.eye){
        forward=norm(c.aim-c.eye);side=norm(cross(forward,Y));up=cross(side,forward);
        side=norm(side*cosf(c.roll)+up*sinf(c.roll));up=cross(side,forward);
        f=.5f*w/tanf(c.angle*deg*.5f);cx=(w-1)*c.h;cy=(h-1)*c.v;
    }
    V view(V p)const{p-=eye;return {dot(p,side),dot(p,up),dot(p,forward)};}
    V project(V p)const{float a=1/p.z;return {cx+p.x*f*a,cy-p.y*f*a,a};}
    V ray(float x,float y)const{return forward+(side*(x-cx)+up*(cy-y))/f;}
};

inline float peak(float x,float radius){float a=x/radius;return 1.f/(1+a*a);}
inline float fall(float x,float radius){float a=x/radius;return 1.f/sq(1+a*a);}
inline V tone(V v,float a=0){return {max(a,v.x),max(a,v.y),max(a,v.z)};}
inline V limit(V v,float a=16){return {min(a,v.x),min(a,v.y),min(a,v.z)};}
inline constexpr V white{1,1,1};
inline float luma(V v){return dot(v,V(.2126,.7152,.0722));}
inline V bezier(V a,V b,V c,V d,float t){
    return (a*sq(1-t)+b*(3*t*(1-t)))*(1-t)+(c*(3*t*(1-t))+d*sq(t))*t;
}
inline V rgb(unsigned g){
    V a=V((g>>16)&255,(g>>8)&255,g&255)/255.f;return a*a;
}

inline V ground(float a){return {cosf(a),0,sinf(a)};}
inline V grey(float x){return {x,x,x};}
inline float ridge(float a){return 1-abs(a*2-1);}
inline float pow5(float a){return fourth(a)*a;}
inline float pulse(float t,float centre,float r){return fall(t-centre,r);}
inline float lerpAt(float a,float b,float t){return ease((t-a)/(b-a));}
inline float key(double t,float a,float b){return smooth(a,b,float(t));}
inline float fbm(float x,float y){
    float n=noise(x,y)*.55f;
    n+=noise(y*2.151f,-x*2.151f)*.25f;n+=noise(-x*4.375f,y*4.375f)*.135f;
    return n+noise(-y*9.13f,-x*9.13f)*.065f;
}
enum Texture {
    RAW, CRUST, BRONZE, OXIDE, SUNKEN, BLACKWOOD, OAK, PEEL, LEATHER, CLAY, GLAZED, KYLIX, WINE, POUR, WET,
    WICK, LUCERNA, BRASS, LINEN, CORD, WHITENED, STUCCO, FRESCO, TUFF, OVENBRICK, FLOOR,
    ASH, COALBED, LOG, CINDER, EMBER, CHARCOAL, CUTFIG, FIG, SEED, OLIVE, LEAF, STEM,
    BARE, PLINTH, COPING, WALL, SHADE, CASEBAR, MARBLE, FLOUR, DECOR, GRIT, WAX, VIOLET, CEILING
};
struct M{
    V base;float metal,rough,emit;
    Texture tex;
    constexpr M(V a={.16,.16,.16},double b=.05,double c=.58,Texture d=RAW,double e=0):
        base(a),metal(b),rough(c),emit(e),tex(d){}
    M finish(Texture d)const{M m=*this;m.tex=d;return m;}
    M dim(float k)const{M m=*this;m.base*=k;return m;}
    M glow(float k)const{M m=*this;m.emit=k;return m;}
};
inline constexpr M oxide({.095,.122,.083},.56,.61,OXIDE),bronze({.435,.213,.081},.867,.34,BRONZE),
    gold({.651,.379,.135},.932,.237,BRASS),brass({.275,.164,.052},.84,.36,BRASS),
    burnt({.029,.015,.006},.05,.872,BLACKWOOD),shadow({.003,.0028,.0026},0,.88,SUNKEN),
    clay({.427,.115,.046},.0,.645,CLAY),red({.279,.052,.027},.027,.33,GLAZED),
    grit({.457,.351,.242},0,.95,GRIT),oil({.09,.055,.023},.033,.156,WAX),
    plaster({.674,.546,.366},0,.842,STUCCO),oak({.247,.124,.048},.014,.55,OAK),
    linen({.283,.194,.122},.014,.71,LINEN),charred({.031,.014,.009},.063,.622,CHARCOAL),
    wheat({.822,.669,.466},0,.904,FLOUR),peel({.331,.146,.051},0,.67,PEEL),
    iron({.083,.079,.073},.70,.346,CASEBAR),slate({.045,.054,.054},.109,.522,PLINTH);
struct Face{V a,b,c,na,nb,nc;M m;int part;int dough=-1;};
struct Group{T f;int object=-1;};
struct Loaf{Request recipe;std::shared_ptr<Mesh> mesh;};
struct Scene{
    vector<Face> faces;vector<Group> groups;vector<Loaf> loaves;
    int add(T f,int loaf=-1){groups.push_back({f,loaf});return int(groups.size())-1;}
};
struct Pen{
    Scene&s;int g;T f;
    explicit Pen(Scene&S):s(S),g(S.add({})),f(){}
    Pen(Scene&S,int G,T F):s(S),g(G),f(F){}
    Pen shift(T a)const{return Pen(s,g,f*a);}
    Pen shift(V p)const{return shift(at(p));}
    Pen local(T a={})const{T b=f*a;return Pen(s,s.add(b),b);}
    void tri(V a,V b,V c,M m)const{
        a=f(a);b=f(b);c=f(c);V n=norm(cross(b-a,c-a));s.faces.push_back({a,b,c,n,n,n,m,g});
    }
    void tri(V a,V b,V c,V na,V nb,V nc,M m)const{
        s.faces.push_back({f(a),f(b),f(c),f.vec(na),f.vec(nb),f.vec(nc),m,g});
    }
    void quad(V a,V b,V c,V d,M m)const{tri(a,b,c,m);tri(a,c,d,m);}
    void smooth(V a,V b,V c,V d,V na,V nb,V nc,V nd,M m)const{
        tri(a,b,c,na,nb,nc,m);tri(a,c,d,na,nc,nd,m);
    }
    void box(V p,V size,M m)const;
    void bevel(V p,V size,float cut,float edge,M m,M trim)const;
    void revolve(float r0,float z0,float r1,float z1,M m,int n=128,float q=0,float sweep=tau)const;
    void ring(float r,float outer,float z,float depth,M m,int n=128,float edge=.006f)const;
    void rod(V a,V b,float r,M m,int n=24)const;
    void bulb(V center,V radii,M m,int n=24,int k=12)const;
    void torus(float radius,float z,float wire,M m,int n=112,int slices=8)const;
    void wire(const vector<V>& pts,float wire,M m,int sides=8)const;
    void profile(vector<V> path,M m,int sides=64,float wobble=0)const;
    void rope(V a,V b,V c,V d,float radius,M m,int sectors=25,int rings=8)const;
};
struct Strike {float x=0,z=0,t=0,gain=0;};
using Strikes=std::array<Strike,9>;
struct Beat {
    Shot shot;
    double t;
    float u;
    Request recipe;
    Mark mark;
    Camera cam;
    T loaf,press,paddle,desk,cup,lamp,tray,room;
    V light,keyColour,kicker,lampTip;
    Strikes wineMarks{};
    float gain=1,fire=1,order=1,crossing=0,jolt=0,cupShake=0;
};
inline bool gallery(Shot s){return s>=COAL;}
inline bool mantel(Shot s){return s==OVEN||s==HEARTH;}
inline bool meal(Shot s){return s==TABLE||s==TREMOR||s==BLAST;}
inline bool evening(Shot s){return s==TREMOR||s==BLAST;}
struct Segment{Shot shot;const char* name;int start,count;};
constexpr Segment cuts[]={
    {STAMP,"stamp",0,168},{OVEN,"oven",15,216},{HEARTH,"hearth",31,216},
    {TABLE,"table",40,168},{TREMOR,"tremor",65,144},{BLAST,"blast",80,120},
    {COAL,"coal",85,216},{CASE,"case",94,240},{RELIC,"relic",104,336},{NAME,"name",118,336}};
inline const Segment&info(Shot shot){return cuts[int(shot)];}
Beat cues(Shot shot,double t);
void assemble(Scene&,Beat&);
void bakery(const Pen&,const Beat&);
void triclinium(const Pen&,const Beat&);
void gallerySet(const Pen&,const Beat&);
}
