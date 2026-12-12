#pragma once
#include "../wire/press.h"
#include <string_view>
#include <cmath>
namespace gazette {
using namespace wire;
enum Shot {Shoes,Reveal,Beckon,Reach,Return,Pass2,Pass3,Pass4,Pass5,Pass6,Pass7,Hush,Bow,Air};
struct Clock {std::string_view name;double in,duration,start,end;};
inline constexpr Clock clocking[]={
    {"shoes",6.5,4.5,1.48,7.33}, {"reveal",11,7,17.55,25.67},
    {"beckon",21.5,4.5,106.7,111.2}, {"reach",26,7,111.2,118.2},
    {"return",33,4,118.2,124.4}, {"pass2",39,2,126.30,128.65},
    {"pass3",42,1.5,22.14,24.20}, {"pass4",44,1,143.40,145.45},
    {"pass5",45,1,27.72,29.69}, {"pass6",46,1,134.,136.50},
    {"pass7",47,1,23.4,26.}, {"hush",48,4.5,120.30,124.80},
    {"bow",55.5,12,62.6,75.8}, {"air",75,9,130.2,139.2}
};
struct Page {
    Shot shot;
    double u,time;
    Frame f;
    double cityClock;
    bool series()const{return shot>=Pass2&&shot<=Pass7;}
    bool roofDetail()const{return shot==Beckon||shot==Reach||shot==Return||shot==Hush;}
};
constexpr Layer Paper=Layer::Air, Town=Layer::Island, Towers=Layer::Steel, Wire=Layer::Line;
constexpr Layer Black=Layer::Figure, Red=Layer::Bird, River=static_cast<Layer>(6), Uniform=static_cast<Layer>(7);
constexpr C paper(0xfffae9), blue(0x075eb0), ink(0x101115), red(0xf3341d);
constexpr C deep(0x082445);
inline unsigned bits(unsigned i){
    i=(i^(i>>16))*0x7feb352dU;i=(i^(i>>15))*0x846ca68bU;
    return i^(i>>16);
}
inline double random(int i,int j){return (bits(unsigned(i)*412753u+unsigned(j)*513829u)>>8)*(1./16777216.);}
inline double bell(double t,double a,double b,double c,double d){return smooth(a,b,t)*smooth(d,c,t);}
Page expose(Shot shot,double u,int w,int h);
void harbour(Film&,Canvas&,const Page&);
void towers(Film&,Canvas&,const Page&);
void dancer(Film&,Canvas&,const Page&);
vector<U8> pull(const Film&,const Page&);
}
