#pragma once
#include "choreography.h"
namespace lamplight {
// A separate shutter transform for each moving part. The lamp is capable
// of turning quite briskly against the slow moment of the chassis. Its
// glass, hood, two telescopic arms and trailing cord should drag differently.
struct Socket{
    V origin,right,up,front;
    V at(V local)const{return origin+right*local.x+up*local.y+front*local.z;}
    V local(V p)const{V d=p-origin;return {dot(d,right),dot(d,up),dot(d,front)};}
};
struct Attitude{
    Socket chassis,collar,lamphouse;
    float rise,advance;
    explicit Attitude(const Gesture& g){
        rise=g.rise();advance=g.advance();
        V o=g.local({});chassis={o,norm(g.local(X)-o),norm(g.local(Y)-o),norm(g.local(Z)-o)};
        float a=g.p.turret;
        V v=chassis.front*cosf(a)+chassis.right*sinf(a);
        V x=chassis.right*cosf(a)-chassis.front*sinf(a);
        V u=chassis.up;
        collar={chassis.at({-.045,.3567,.035}),x,u,v};
        V pivot=collar.at({0,rise,advance});
        lamphouse={pivot,x,u*cosf(g.tilt)+v*sinf(g.tilt),v*cosf(g.tilt)-u*sinf(g.tilt)};
    }
    V transport(int k,const Parts& m,const Attitude& next,V p)const{
        if(k<m.socket)return next.chassis.at(chassis.local(p));
        if(k>=m.optics){
            V to=next.lamphouse.at(lamphouse.local(p));
            if(k<m.wire||k>=m.visor)return to;
            // The cord travels with the lamp at the plug, and with the
            // chassis at its fixed gland. Blend along its hanging bow.
            V cable=chassis.local(p)-V(.081,.3568,-.004);
            float w=step(.019f,.106f,length(cable));
            return mix(next.chassis.at(chassis.local(p)),to,w);
        }
        V q=collar.local(p);
        float slide=sat((q.y-.021f)/(rise-.021f));
        if(k>=m.arm){
            q.y+=(next.rise-rise)*slide;
            q.z+=(next.advance-advance)*slide;
        }else q.y+=(next.rise-rise)*.292f*step(.031f,.049f,q.y);
        return next.collar.at(q);
    }
};
}
