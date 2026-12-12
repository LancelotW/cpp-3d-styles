#pragma once
#include "materials.hpp"

// The step sheet is sampled from the C++ rigs by locate.sh. Pan and
// proximity are evaluated from the picture lens at each plant, including
// the reverse angles. A crossing of an antenna remains silent.
inline void walk(Mix &m){
    if(!m.use("animals"))return;
    struct Plant{int sample,id,x,weight;};
    static constexpr Plant plants[]={
        #include "steps.hpp"
    };
    constexpr double mass[]={.43,.70,.92,1.65,2.5,3.5};
    Materials f{m};Random side(0x746f657465727261ULL),beach(0x636f617374656467ULL);
    for(auto &p:plants){
        const double t=p.sample*dt,pan=p.x*.01,weight=p.weight*.01;
        if(t>=89.28&&t<90.43)continue;
        double v=weight*std::pow(mass[p.id+1],.15);
        if(t<16.)v*=.85;
        bool wide=t>=16.&&t<28.;
        if(wide)v*=.59;
        if(t>42.&&t<49.)v*=.74;
        if(t>49.&&t<66.)v*=.85;
        if(t>72.&&t<80.)v*=1.34;
        if(t>=87.&&t<91.4)v*=.47;
        if(t>=91.4&&t<96.)v*=1.34;
        if(p.id<0)v*=1.23;
        // The load is shared between two legs. Let the sand carry the
        // second crossing of a close pair instead of doubling the attack.
        if(weight<.45)v*=.75;
        f.point(t,v,pan,mass[p.id+1],wide?beach:side);
    }
}
