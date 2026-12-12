#pragma once
#include "face.h"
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
inline void caller(Officer& o,double t,bool addressing){
    double hold=smooth(50.51,49.19,t);
    for(int j:{-1,1}){
        auto& h=o.hand[j>0];
        auto v=o.head;
        auto call=norm(v.v*.77-v.w*.47-v.u*.2*j);
        auto wrist=addressing?v.p(.086*j,-.174,.193):v.p(.098*j,-.143,.197);
        V back=norm(v.u*j+v.w*.362);
        V point=mix(h.wrist,wrist,hold);
        double travel=std::sin(pi*hold);
        V dir=norm(mix(norm(h.tip-h.wrist),call,hold)+v.w*(.908*travel));
        V up=norm(mix(h.up,back,hold)+v.v*(.912*travel));
        h.wrist=point;
        h.elbow=hinge(h.anchor,h.wrist,-o.B+o.S*(.909*j),.311*o.scale,.293*o.scale);
        h.up=norm(up-dir*dot(dir,up));
        h.palm=point+dir*(.067*o.scale);
        h.tip=point+dir*(.166*o.scale);
        h.fold=mix(h.fold,.103,hold);
        h.spread=mix(h.spread,.237,hold);
    }
}
}
