#pragma once
// All points in the confection's local millimetre coordinates. +Y down, +Z towards lens.
namespace foil {
struct Pose {
    V L=V(-18,0,0),R=V(18,0,0),sweetCentre=V(0);
    float twistL=0,twistR=0,openL=0,openR=0,crush=0,tick=0,unveil=0,roll=0;
    float gripL=1,gripR=1;
};
inline V pinchAxis(float radians){return V(0,.75f,.66f).unit().rotx(radians);}
inline V bagPoint(float u,float v,float crush,bool front=true);
inline void bag(World&,float crush);
inline void draw(World&,const Pose&);
inline V shade(const Fragment&f,V view,V keyDir,float key,float fill,float ao,float pixelsPerMM=5.f);
}
