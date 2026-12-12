#pragma once
#include "audio.hpp"

inline void city(Mix&m){
    if(!m.use("city"))return;
    // Busy streets heard from very far above. Several distant swells,
    // each in its own direction, let the perspective change with height.
    auto avenue=[&](double at,double len,double pan,double end,double v,int seed){
        Random n(seed);Band road(84.+seed%48,.93),bus(167.+seed%71,1.09);
        Band traffic(342.+seed%133,1.09),stone(737.+seed%89,1.4);
        Low soften(1590.);
        double b=n.unit(),c=n.unit(),p=n.unit();
        m.moving(at,len,v,Bus::World,.094,[&](double t){
            double x=n.noise();
            double slow=(.088*norm(road,x)+.059*norm(bus,x))*(.81+.19*wave(.26*t+b));
            double fast=.048*norm(traffic,x)+.021*norm(stone,x);
            double curve=.62+.18*wave(.72*t+c)+.161*wave(.53*t+p)+.076*wave(1.49*t+b);
            return soften(slow+fast*curve)*window(t,len,min(1.16,.21*len),min(1.54,.25*len));
        },[&](double t){return pan+(end-pan)*rise(0.,len,t);});
    };
    avenue(6.585,5.931,-.62,-.17,.0043,711);
    avenue(7.37,9.898,.44,.73,.0046,1324);
    avenue(10.942,7.008,-.44,.28,.0087,264);
    avenue(11.16,6.77,.61,-.72,.0069,33);
    avenue(21.517,14.429,.63,.39,.0045,468);
    avenue(22.156,14.803,-.54,-.729,.0053,986);
    avenue(27.91,6.816,.42,-.53,.0034,43);
    // Decay into the sudden quiet. The close sleeve and the radio key
    // still have space. The held report and the bow have nothing under them.
    avenue(48.017,3.66,.39,.504,.00132,773);
    avenue(48.015,3.43,-.51,-.36,.00111,927);
    auto street=[&](double at,double length,double frequency,double level,double pan){
        double phase=0.;Random r(4900+samples(at));Low waver(5.),distance(1210.);
        double shift=r.between(-.11,.11);
        m.moving(at,length,level,Bus::World,.47,[&](double t){
            double slip=.986+.019*rise(.0,.031,t)-.015*rise(length-.125,length,t);
            phase+=frequency*(slip+.0019*waver(r.noise())*28)*dt;
            double y=.47*wave(phase)+.217*wave(phase*2+.1)+.093*wave(phase*3)+.052*wave(phase*4);
            return distance(y)*window(t,length,.045,.091);
        },[&](double t){return pan+shift*rise(0.,length,t);});
    };
    for(double k:{1.,1.203}){
        street(13.265+.017*(k-1.),.222,326*k,.00224/k,-.37);
        street(13.565,.367,326*k,.00211/k,-.32);
    }
    street(16.18,.875,143,.00237,.293);
}
