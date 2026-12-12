#pragma once
#include "knuckles.h"
namespace gazette::beat {
// A long bakelite portable, kept against the same palm as he brings it
// down from his face. A row of raised vents survives even at two columns.
struct Radio:Palm{
    Radio(const Litho& l):Palm(l,0){}
    void receiver()const{
        auto p=[&](double y,double x,double z){return world(y,69.+z,-39.+x);};
        auto ring=[&](int i,double a){
            auto q=Casing::levels[i];
            V pt=p(q[0],q[1]*power(sin(a),.229),q[2]*power(cos(a),.229));
            double m=13.+31.*smooth(.35,.92,sin(a)-.07*cos(a));
            if(i==5||i==10)m+=38.;
            return Daub{pt,grey(m)};
        };
        turn(ring,24,11,far?.0:1.2,true);
        if(far)return;
        V a=p(108.,12.,-8.),b=p(142.,12.,-8.);
        V whip=p(289.,13.,-11.)-d*.023;
        ribbon(a,b,.0134,.0097,K);ribbon(b,whip,.0067,.00407,K);c.dot(whip,.0033,K);
        ribbon(p(113.,-9.,8.),p(126.,-9.,8.),.0161,.0168,K);
        ribbon(p(114.,-8.,9.),p(123.,-8.,9.),.00347,.0029,N);
        for(int k=0;k<6;k++){
            double y=49.+k*7.15;
            ribbon(p(y,-15.,24.5),p(y,15.,24.5),.00376,.00317,B,.62);
            ribbon(p(y,-13.,24.98),p(y,14.,24.98),.0014,.00073,T,.78);
        }
        ribbon(p(95.,-12.,24.1),p(95.,5.,24.1),.00336,.00316,W,.69);
        ribbon(p(-80.,-15.,22.89),p(-79.,16.,22.89),.00194,.00184,T,.43);
        ribbon(p(-87.,19.,21.),p(37.,19.,21.),.00242,.00161,B,.74);
    }
};
}
