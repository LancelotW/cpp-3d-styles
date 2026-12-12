#pragma once
#include "arc.h"
#include "ladder.h"
#include "home.h"
#include "duet.h"
namespace milo {
inline Pose performance(float t){
    if(t>=106.5f)return home(t);
    if(t>=75.5f)return held(t);
    if(t<13.25f||(t>=17.75f&&t<21.75f))return diver(t);
    if(t<28.25f)return embrace(t);
    Pose p=t<791.f/24.f?ladder(t,false):onBoard(t);
    // Once he releases the left rail the first step sweeps past it.
    carry(p,0,score(t*24,{{777.5f,0},{784,4.33f,1.21f},{787,5.49f},{792,2.57f},
             {795,2.62f},{800,0}}));
    return p;
}
inline Pose play(const stage::Cue&c){
    float t=c.t;
    if(c.shot==stage::ROSSO||c.shot==stage::ORO)return embrace(c.pose);
    if(c.shot==stage::LIDO)return diver(c.pose);
    if(t<28.25f||t>=31.59f)return performance(t);
    // Climb on twos until the foot crosses from the top rung to the platform.
    auto p=performance(c.pose);p.act=performance(t).act;
    return p;
}
} // namespace milo
