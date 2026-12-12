#pragma once
#include "filming.hpp"
#include "maple.hpp"
#include "spray.hpp"
#include "procession.hpp"
namespace pond {
inline void build(Scene& s){
    if(s.shot=="visitor"||s.shot=="jump"){
        s.object=3;
        Life& a=occupants[0];a=score(s.time);lastPose[0]=score(s.time-1.f/48.f);
        Life relaxed=score(58.4f);relaxed.breathe=.46f;relaxed.call=0;
        closePerformer(s,a,lastPose[0],relaxed,0);
        V ground(a.p.x,0,a.p.z);
        float air=pulse(.00f,.17f,a.p.y);
        s.contact(ground,.056f+.036f*air,.043f+.025f*air,.90f-.73f*air);
        maple::build(s);rainSteps(s);
        s.object=0;
    }else if(s.shot=="pilgrims"||s.shot=="goodnight"){
        s.object=3;procession::cast(s);s.object=0;
    }
}
}
