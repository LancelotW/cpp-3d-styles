#pragma once
#include "town_support.hpp"
namespace shore::roadArt {
using namespace ford;
inline double baseHeight(double d){
    double rise=track::climb(d);
    return (91.+.82*rise/std::max(.37,track::reduce(d)))*step(168.,1091.,d)
              +122.*step(7330.,9541.,d);
}
inline double foundation(double d){
    double h=baseHeight(d);
    double viaduct=step(3770.,5750.,d)*step(8960.,7510.,d);
    double stone=67.*step(171.,981.,d)+314.*step(8170.,10130.,d)*step(12660.,11810.,d)+76.*step(3000.,7160.,d);
    return max(stone,h*viaduct);
}
inline void shadeOnRoad(const View&v){
    if(v.right()<3170.||v.top()>522.||v.bottom()<v.waterY(9000.)-1100.)return;
    auto lineB=[&](double d,int s){
       auto p=post(v,d,s*(width(d)+37.));
       return p.foot+P{0.,p.scale*foundation(d)};
    };
    for(int side:{-1,1}){
       P a=lineB(149.,side);
       for(int j=1;j<389;j++){
           double d=149.+j*37.;
           P b=lineB(d,side);
           double k=post(v,d).scale;
           if(v.sees(a,600.*k)&&(b.x-a.x)*side<0.){
              double alpha=step(264.,1204.,d)*step(14200.,7935.,d);
              double h=k*foundation(d);
              P f={h*.511,h*.139};
              {Opacity o(.226*alpha);paint({a,b,b+f,a+f},0x4b3327);}
              {Opacity o(.264*alpha);line(a,b,0x663b23,min(15.1*k,h*.116));}
           }
           a=b;
       }
    }
}
inline void colonnade(const View&v){
    if(v.right()<3620.||v.top()>v.waterY(1390.)+153.||v.bottom()<v.waterY(5000.)-881.)return;
    // Under the higher stretch dark recesses of the city shops are just
    // visible between piers, with a warm stripe of light falling across.
    for(double d=5160.;d<7260.;d+=176.){
        auto a=post(v,d,width(d)+47.),b=post(v,d+151.,width(d+151.)+47.);
        double h=foundation(d)*a.scale,w=(b.foot-a.foot).len();
        if(h<38.||w<11.||!v.sees(a.foot,549.*a.scale))continue;
        auto ink=courtArt::fired(v,BLUE,a.z,.19);
        Place bay(a.foot,(b.foot-a.foot)/w,{0.,1.});
        C dark=tint(ink.deep,ink.base,.241);
        auto mouth=courtArt::arch({w*.5,h*.977},w*.402,h*.717,0);
        paint(mouth,dark,ink.light,4.2*a.scale);
        pen(courtArt::arch({w*.5,h*.971},w*.32,h*.64,0),ink.earth,5.*a.scale);
        line({w*.19,h*.66},{w*.19,h*.93},ink.wall,6.*a.scale);
        line({.02*w,.11*h},{w,.11*h},ink.light,h*.036);
        line({0.,.19*h},{w,.19*h},ink.earth,h*.048);
    }
}
}
