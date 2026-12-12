#pragma once
#include "turn.h"
namespace honey {
inline V yawed(V x,float ang){float c=cosf(ang),s=sinf(ang);return {c*x.x+s*x.z,x.y,-s*x.x+c*x.z};}
struct Ride{
    Run launch;
    V centre;
    float theta;
    float onset=16.242607f,scale=4.869429f;
    Ride(Launch l){
        SurfaceMass model;
        launch.solve(l,model,1.f);
        auto&last=launch.tape.back();
        theta=last.pose().yaw-rest().yaw;
        centre=rest().at(massCentre)-yawed(last.p,theta);
    }
    Body drop(float seconds)const{
        float t=(seconds-onset)/scale;
        Body a=launch.state(max(t,-.03f));
        if(t<-.03f){
            // A free piece of shell rides the turbulent run in at the edge of frame.
            float q=t+.03f;
            a.p+=V(a.v.x,0,a.v.z)*q;
            a.q.turn(a.w*q);
        }
        a.q.turn(Y*theta);
        a.v=yawed(a.v,theta);a.w=yawed(a.w,theta);
        a.heel=yawed(a.heel,theta)+centre;a.lip=yawed(a.lip,theta)+centre;
        a.p=yawed(a.p,theta)+centre;
        // The turn is free to choose its yaw on a flat bed. Its last fractions
        // of a degree are resolved against the measured three-patch sand seat.
        float relax=ss(.385f,.697f,t);
        a.q.c=un(mix(a.q.c,rest().f(),relax));a.q.b=un(cross(mix(a.q.a,rest().r(),relax),a.q.c));
        a.q.a=cross(a.q.c,a.q.b);
        a.p=mix(a.p,rest().at(massCentre),relax);
        return a;
    }
    ShellPose sample(float seconds)const{
        if(seconds>=onset+scale*.711f)return rest();
        auto a=drop(seconds);auto s=a.pose();s.wet=1-.617f*ss(18.f,47.f,seconds);
        return s;
    }
};
inline Launch incoming(){
    return {0.414199442f,2.21192312f,-0.0711969733f,0.478694767f,0.f,58.9087982f,8.81071186f,3.63515091f,0.324116439f,45.7774544f,0.235055014f,1.15694046f,2.48242164f,0.825552702f,0.720682561f,1.34196675f};
}
inline const Ride& ride(){static const Ride r(incoming());return r;}
inline ShellPose at(float seconds){return ride().sample(seconds);}
}
