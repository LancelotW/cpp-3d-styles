#pragma once
#include "../api.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

// A map drawn in the directions of the two faces of the original towers.
// The survey begins at the middle of the wire, down at the kerb. Every
// coordinate from here on is in the same continuous sheet of Lower Manhattan.
namespace wire::town {
using std::array;
using std::min;
using std::max;
using std::clamp;
using std::vector;
using U=unsigned;
struct P{
    double x=0,y=0;
    constexpr P operator+(P p)const{return {x+p.x,y+p.y};}
    constexpr P operator-(P p)const{return {x-p.x,y-p.y};}
    constexpr P operator-()const{return {-x,-y};}
    constexpr P operator*(double k)const{return {x*k,y*k};}
    constexpr P operator/(double k)const{return {x/k,y/k};}
    constexpr P turn()const{return {-y,x};}
    P& operator+=(P p){x+=p.x;y+=p.y;return *this;}
};
inline P mixP(P a,P b,double t){return a+(b-a)*t;}
constexpr double dot2(P a,P b){return a.x*b.x+a.y*b.y;}
constexpr double cross2(P a,P b){return a.x*b.y-a.y*b.x;}
inline double norm2(P a){return dot2(a,a);}
inline double size(P a){return std::sqrt(norm2(a));}
inline P unit(P a){return a/max(.000001,size(a));}
inline P bearing(double a){return {std::cos(a),std::sin(a)};}
constexpr P E{1,0},N{0,1};
constexpr double water=-4.48;
constexpr double root2=.707106781186547524;
constexpr V W(P p,double h=0){return {20.6+(p.y-p.x)*root2,concourse+h,(p.x+p.y)*root2};}
constexpr V axis(P a){return {(a.y-a.x)*root2,0,(a.x+a.y)*root2};}
constexpr P G(V p){return {(p.z-p.x+20.6)*root2,(p.x+p.z-20.6)*root2};}
constexpr P en(double e,double n){return {.9563047559630354*e-.2923717047227368*n,.2923717047227368*e+.9563047559630354*n};}
constexpr P geo(double lat,double lon){return en((lon+74.01301)*84490.,(lat-40.71157)*111060.);}
constexpr double sq(double v){return v*v;}
inline double fract(double x){return x-std::floor(x);}
inline double trig(double x){return 1.-std::abs(fract(x)*2.-1.);}
inline double b(double t){return 1/(1.+t*t*(1.+.45*t*t));}
inline U avalanche(U a){
    a^=a>>16;a*=0x21f0aaadu;a^=a>>15;a*=0x735a2d97u;a^=a>>15;return a;
}
inline U hash(U a,U b=0,U c=0){return avalanche(0x46a7ccu+a*0x657c4acdu+b*0x83af405au+c*0x4c864b5du);}
inline double nrand(U a,U b=0,U c=0){return hash(a,b,c)*(1./4294967296.);}
struct Dice{
    U seed;
    explicit Dice(U a,U b=0):seed(hash(a,b,714)){}
    U next(){seed+=0x9e3779b9u;return avalanche(seed);}
    int pick(int n){return int(next()%U(n));}
    double operator()(){return next()*(1./4294967296.);}
    double operator()(double a,double b){return mix(a,b,(*this)());}
    bool chance(double p){return (*this)()<p;}
    double sign(){return pick(2)?1:-1;}
};
inline double noise(double x,double y,U k){
    int i=(int)std::floor(x),j=(int)std::floor(y);
    double a=x-i,b=y-j;
    a=a*a*(3-2*a);b=b*b*(3-2*b);
    return mix(mix(nrand(i,j,k),nrand(i+1,j,k),a),mix(nrand(i,j+1,k),nrand(i+1,j+1,k),a),b)-.5;
}
inline double rough(double x,double y,U k){
    return noise(x,y,k)+.47*noise(x*2.11+.74,y*2.14,k+13)+.21*noise(x*4.17,y*4.31+.77,k+71);
}
constexpr C ink{0x2f3341}, deep{0x223445},foil{0xfbe4b5},warm{0xedbe7c},lilac{0x756572},chalk{0xf9eacb};
inline C tint(C c,double x){return {c.r+x,c.g+x,c.b+x,c.a};}
inline C pigment(C a,C b,double t){return mix(a,b,sat(t));}
inline C rinse(C c,double l){return {c.r*l,c.g*l,c.b*l,c.a};}
struct Rect {
    P p;
    double w,h;
    P u=E;
    constexpr P v()const{return u.turn();}
    constexpr P a(double x,double y)const{return p+u*x+v()*y;}
    constexpr P r(double x,double y)const{return a(x*w*.5,y*h*.5);}
    constexpr P l()const{return r(-1,-1);}
    constexpr P d()const{return r( 1,-1);}
    constexpr P q()const{return r( 1, 1);}
    constexpr P j()const{return r(-1, 1);}
    constexpr Rect grow(double delta)const{return {p,w+delta,h+delta,u};}
};
struct Patch {
    P p,u=E,v=N; double h=0;
    V a(double s,double r,double z=0)const{return W(p+u*s+v*r,h+z);}
    P b(double s,double r)const{return p+u*s+v*r;}
    Patch move(double x,double y,double z=0)const{return {b(x,y),u,v,h+z};}
    Rect rect(double s,double r,double width,double depth)const{return {b(s,r),width,depth,u};}
};
enum class Type : U {Brick,Stone,Limestone,Rooflight,Steel,Glass,Office,Warehouse,Terminal,Copper,Telephone,Stock,Flats,Federal};
struct Mass{
    Rect lot; double foot,high;
    U key;
    Type type=Type::Brick;
    C colour{};
    int mark=0,family=0;
};
struct Building{
    P p;double r,h;
    int first,count;
    int exposed=0;
};
struct Route {
    P a,b;double width;
    U key;
    int lanes;
    int style;
};
struct Block {Rect lot;U key;};
struct Map {
    vector<Mass> mass;
    vector<Building> lots;
    vector<Route> ways;
    vector<Block> blocks;
    Map();
    void structure(Rect lot,double h,Type kind,int step,U key,int mark=0);
    void street(P a,P b,double width,int lanes,int style=0);
    void row(Rect lot,double grain,double height,U key,int zone);
};
const Map& plan();
struct Timing{
    double then;
    bool active;
    Timing():then(std::clock()/double(CLOCKS_PER_SEC)),active(std::getenv("CITY_TIME")){}
    void check(const char* word){
        if(!active)return;
        double t=std::clock()/double(CLOCKS_PER_SEC);
        std::fprintf(stderr,"  %s %.3f",word,t-then);then=t;
    }
};
}
