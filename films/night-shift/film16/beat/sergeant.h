#pragma once
#include "study.h"
namespace gazette::watch {
using namespace wire::twins;
// The two men behind the radio move independently. A pair of hands
// amplifies a call, slowly drops, and stays down for the bow.
inline void place(Officer& o,V root,double yaw,double size){
    V base=o.foot;
    auto tilt=[&](V& d){d=rotate(d,Y,yaw);};
    auto move=[&](V& v){v=root+rotate(v-base,Y,yaw)*size;};
    for(V* v:{&o.foot,&o.hip,&o.neck,&o.chin,&o.face,&o.top,&o.head.o})move(*v);
    for(V* v:{&o.F,&o.Rt,&o.A,&o.S,&o.B})tilt(*v);
    for(V* v:{&o.head.u,&o.head.v,&o.head.w}){tilt(*v);*v*=size;}
    for(auto& l:o.leg){
        for(V* v:{&l.step.print,&l.hip,&l.knee,&l.ankle,&l.heel,&l.toe})move(*v);
        for(V* v:{&l.axis,&l.step.dir,&l.across,&l.up})tilt(*v);
    }
    for(auto& h:o.hand){
        for(V* v:{&h.anchor,&h.elbow,&h.wrist,&h.palm,&h.tip})move(*v);
        tilt(h.up);
    }
    o.scale*=size;
}
}
