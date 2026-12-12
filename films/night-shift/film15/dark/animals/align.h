#pragma once
#include "../choreography.h"

// All dimensions are in metres. The head frame runs aft from the rostrum.
// Its third vector points to the shark's right. Side -1 is next to the camera.
namespace animals {
using dark::Scene;using dark::Mat;using dark::Hit;using dark::Vertex;
struct Axes {
    V p,a,b,c;
    V at(float x=0,float y=0,float z=0)const{return p+a*x+b*y+c*z;}
    V dir(float x,float y,float z)const{return a*x+b*y+c*z;}
};
inline Axes frame(V p,V a,float roll=0.f){
    a=un(a);
    V r=un(cross(a,Y));if(len2(r)<.1f)r=Z;
    V u=un(cross(r,a));
    float c=cosf(roll),s=sinf(roll);
    return {p,a,u*c+r*s,r*c-u*s};
}
inline float bank(float s){
    return -.034f-.081f*ss(67.8f,71.44f,s)*ss(74.f,71.977f,s)+.147f*ss(74.77f,76.55f,s)*ss(78.78f,77.3f,s)
        +.015f*sinf(2.12f*s+.1f)+.008f*sinf(3.84f*s-.5f)
        -.389f*ss(77.39f,78.36f,s)-.409f*ss(78.568f,79.021f,s);
}
// At contact the head turns across the path. The nose checks its forward
// movement as the corner of the lower jaw, rather than the cheek, takes hold.
inline V point(float s){
    V p=dark::snout(s);
    if(s<77.48f)return p;
    static constexpr dark::Mark deviations[]={
        {77.41f,{0,0,0}},{77.68f,{0,0,-.002f}},{77.91f,{0,-.001f,-.019f}},
        {78.129f,{0,.001f,-.055f}},{78.321f,{0,.014f,-.099f}},
        {78.568f,{0,.028f,-.144f}},{78.719f,{0,.026f,-.153f}},
        {78.899f,{0,.009f,-.148f}},{79.064f,{0,-.007f,-.145f}}};
    return p+dark::track(deviations,s)*ss(77.48f,77.72f,s);
}
inline V aft(float s){
    V a=-dark::swimDir(s);
    if(s<77.42f)return a;
    float yaw=1.098f+.021f*sinf(5.73f*(s-78.32f));
    float tilt=.326f+.01f*cosf((s-78.61f)*7.72f);
    V target=V(sinf(yaw)*cosf(tilt),sinf(tilt),-cosf(yaw)*cosf(tilt));
    return un(mix(a,target,ss(77.42f,78.427f,s)));
}
inline Axes head(float s){
    return frame(point(s),aft(s),bank(s));
}
constexpr float branchial[]={.478f,.533f,.585f,.635f,.682f,.726f};
inline V eye(double seconds,int side=-1){return head(seconds).at(.216f,.040f,side*.209f);}
inline V jaw(double seconds,int side=-1){return head(seconds).at(.307f,-.079f,side*.199f);}
inline V slits(double seconds,int index,int side=-1){
    index=std::clamp(index,0,5);
    return head(seconds).at(branchial[index],.004f-.002f*index,side*(.259f+.0058f*index));
}
}
