#pragma once
#include "api.h"
namespace wire::rig {
// The transverse braces hang from the underside of the unbroken walking
// surface. Two guys return from each clamp to cleats on the nearest roof.
struct Guy {
    V hang,a,b;
    int sign;
    double t;
    static constexpr int steps=86;
    Guy(const Frame& f,bool north,int side):
       hang(cable(north?span-12.968:12.968,f)),
       a(hang+V{0,-.024,.011*side}),
       b(north?V{span+11.25,northRise-.062,side*11.98}:V{-11.25,-.062,side*11.98}),
       sign(side),t(f.t){}
    V at(double u)const{
        return mix(a,b,u)+V{0,-.324-.021*std::sin(2.73*t+1.4*u+sign),
            .026*std::sin(2.02*t+2*u+sign)}*(4*u*(1-u));
    }
};
}
