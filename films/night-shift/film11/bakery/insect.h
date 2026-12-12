#pragma once
#include "loaf.h"
namespace pompeii {
// Alight on the raised terra sigillata lip. The last fraction of a
// centimetre is taken on the six legs, clear of the moving water.
inline T visitor(const Beat&a){
    float t=a.t;
    V launch{-32.16f,17.365f,5.3f};
    float angle=2.487f;
    V alight=a.cup(ground(angle)*4.937f+Y*4.598f);
    V spot;
    if(t<44.939f)spot=bezier(launch,{-14.269f,6.574f,21.34f},{-2.353f,10.37f,12.18f},alight,smooth(44.29f,44.938f,t));
    else spot=bezier(alight,{-22.63f,4.925f,10.281f},{-12.211f,14.31f,14.373f},{27.17f,19.17f,14.496f},smooth(45.217f,46.883f,t));
    float flying=1-smooth(44.81f,44.949f,t)+smooth(45.216f,45.342f,t);
    spot+=V(.29f*sinf(t*35.988f),.136f+.19f*cosf(t*44.7f),.3f*cosf(t*27.941f))*flying;
    float turn=.179f*smooth(44.933f,45.16f,t);
    return at(spot)*ry(.683f+turn+1.297f*sinf(12.3f*t)*flying)*rz(.243f*sinf(17.2f*t)*flying);
}
}
