#pragma once
#include "glaze.hpp"
namespace pond {
inline void rainSteps(Scene& s){
#ifdef WATER_READY
    if(s.shot=="visitor"&&s.time>glaze::looseAt-.18f&&s.time<glaze::looseAt+1.f){
        V d=glaze::dropPoint();d.y=0;
        water::impact(d,glaze::splashtime(),.31f);
    }
    if(s.shot!="jump")return;
    auto splash=[&](V p,float t,float gain){
        if(s.time>t-.25f && s.time<t+.7f)water::impact(p,t,gain);
    };
    V start(.9f,0,2.46f);
    // Two small widening rings, from the near hand and then the heel as
    // the toad pivots into the first crouch.
    if(s.time>=64.667f && s.time<65.217f)
        water::impact(start+V(.042f,0,.047f),64.667f,.18f);
    if(s.time>=64.990f && s.time<65.540f)
        water::impact(start+V(-.042f,0,.053f),64.990f,.18f);
    for(auto& j:leaps) {
        V end=start+V(j.dist,0,j.drift);
        for(int i:{-1,1}){
            splash(start+V(-.041f,0,i*.047f),j.a+.004f*i,.82f);
            splash(end+V(.046f,0,i*.049f),j.b-.010f*i,1.07f);
            splash(end+V(-.046f,0,i*.046f),j.b+.033f-.008f*i,.75f);
        }
        start=end;
    }
#else
    (void)s;
#endif
}
}
