#pragma once
#include "location.h"
namespace littoral {
// Aim the living stalks and the cephalic shield as one. Both tripods stay
// planted when the shell strikes. The first jolt checks the approach. After
// the second he reaches a little way out from under the blue rim to look.
inline void watcher(Stage& g,const CrabPose& c){
    if(g.s<14.f||g.s>=20.f||c.id!=0){hermit(g,c);return;}
    coenobita::Animal a(g,c);
    float s=g.s;
    float shore=ss(14.23f,15.19f,s);
    float sight=ss(15.69f,16.27f,s);
    float freeze=ss(16.14f,16.51f,s)*ss(17.82f,17.26f,s);
    float enter=shore*ss(19.963f,19.48f,s);
    float startle=.93f*gaussian((s-16.531f)/.114f)+.61f*gaussian((s-18.228f)/.0943f);
    float lean=ss(16.61f,17.46f,s)*ss(19.84f,19.37f,s);
    V target=mix(V(9.713f,1.14f,6.18f),c.aim,sight);
    V direction=un(a.to(target)-a.H);
    float yaw=clip(direction.x,-.36f,.36f);
    float pitch=clip(direction.y,-.12f,.263f);
    a.headF=un(a.headF+enter*(a.headX*(yaw*.592f)+a.headY*(.78f*pitch+.066f*lean-.146f*startle)));
    a.headX=coenobita::perp(a.headX,a.headF);
    a.headY=un(cross(a.headF,a.headX));
    a.H+=a.headF*(.018f*lean-.021f*startle)+a.headY*(.008f*freeze-.017f*startle);
    a.eyes*=1-.118f*startle;
    a.feel*=1-.114f*startle;
    a.lod=max(1,a.lod);
    a.draw();
}
}
