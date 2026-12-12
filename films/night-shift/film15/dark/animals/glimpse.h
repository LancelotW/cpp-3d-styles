#pragma once
#include "../choreography.h"
#include "terraces.h"
namespace animals {
// The first eye repeats the location of the last macro eye at the edit.
// From then on the animal is independent of the approaching camera.
inline V shrimpEye(float sec){
    float t=clip(sec-141.f,-.251f,3.81f);
    static constexpr dark::Mark hold[]={
        {-.281f,{-1.279f,.173f,-.613f}},
        {0.f,{-1.241f,.177f,-.572f}},
        {.282f,{-1.22f,.176f,-.542f}},
        {.624f,{-1.211f,.163f,-.515f}},
        {.828f,{-1.204f,.151f,-.489f}},
        {1.069f,{-1.195f,.159f,-.478f}},
        {1.274f,{-1.166f,.181f,-.526f}},
        {1.424f,{-1.135f,.204f,-.565f}},
        {1.683f,{-1.09f,.224f,-.589f}},
        {1.923f,{-1.067f,.23f,-.624f}},
        {2.386f,{-1.037f,.239f,-.642f}},
        {2.747f,{-1.015f,.253f,-.668f}},
        {3.83f,{-.867f,.332f,-.692f}}};
    V p=dark::track(hold,t);
    float first=ss(1.067f,1.281f,t),second=ss(1.451f,1.691f,t),away=ss(2.137f,2.477f,t);
    p+=V(.004f,.044f,-.097f)*first+V(.018f,.044f,-.038f)*second+V(-.111f,.059f,-.096f)*away;
    return p;
}
// The pin is on the shoulder of the first scavenger between the orbits.
// Ground reaction and changing shell contact stay registered with the lens.
inline V carapace(float sec){
    sec=clip(sec,140.98f,151.f);
    const Camera empty{};
    dark::Scene survey(empty,sec,dark::PARISH,(sec-141.f)*24.f/239.f);
    driftwood::Walker animal(driftwood::scout,survey);
    return animal.m.at(-.282f,.142f,0.f);
}
}
