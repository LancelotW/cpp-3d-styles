#pragma once
// Only this part of the film uses these placements and this objective.
// The rest of the beach, the animals and all iridescent materials are the
// same ones used in the adjoining cuts.
#define SHORE_BLOCK
#define SHORE_HERMIT
#define SHORE_SPIRAL
#define SHORE_SURF
#include "../shore/stage.h"
#include "runup.h"
#define block shoreBlocking
#include "../shore/block.h"
#undef block
inline Blocking block(float s){
    Blocking b=shoreBlocking(s);
    if(s>=8.f&&s<14.f)b.shells[5].visible=false;
    if(s>=14.f&&s<=20.f){
        auto &q=b.shells[5];q=honey::at(s);
        auto &c=b.crabs[0];
        float awake=ss(14.6f,16.39f,s)*ss(20.f,19.58f,s);
        c.aim=mix(c.aim,q.at(honey::massCentre),awake);
        c.eyes=mix(c.eyes,1.f,awake);
    }
    return b;
}
#define surfWet shoreWet
#include "../shore/surf.h"
#undef surfWet
inline float surfWet(V p,float s){
    using namespace littoral;
    float base=wash::wet(p,20);
    if(s>=20.f||s<14||p.z>12.f||p.z<-14)return base;
    float a=water.wet.sample(Sheet::xOf(p.x),Sheet::zOf(p.z));
    float w=max(.072f+.31f*ss(-6.41f,7.1f,p.z),.928f*a);
    return mix(w,base,max(ss(19.23f,20.f,s),ss(9.f,12.f,p.z)));
}
#include "../shore/lens.h"
namespace coast {
struct Take:Shot{
    using Shot::Shot;
    Take(const Shot&other):Shot(other){}
    Camera lens(int w,int h,const Blocking&b)const{
        float s=seconds;
        if(id==1){
            auto cam=Shot::lens(w,h,b);
            if(s<=9.34f)return cam;
            float u=ss(9.34f,11.74f,s);
            float d=max(0.f,14.f-s);
            float depth=dot(V(-2,1.7f,12.664f+(7.31f+1.09f*d)*d)-cam.p,cam.f);
            cam.focus=1/mix(1/cam.focus,1/depth,u);
            cam.iris=mix(cam.iris,.254f,u);
            return cam;
        }
        float a=ss(13.68f,16.61f,s),r=ss(16.52f,20.61f,s);
        V eye=V(21.65f,2.28f,-10.7f)+V(-2.02f,3.43f,-1.44f)*a+V(-6.85f,-1.18f,-3.79f)*r;
        V point=mix(V(6.4f,1.65f,1.85f),V(7.32f,2.30f,2.07f),a);
        float settle=ss(16.55f,19.79f,s);
        float lower=1.42f;
        eye.y-=1.53f*settle*lower;
        point=mix(point,V(6.42f,2.11f,1.64f),r);
        point.x-=.51f*gaussian((s-18.63f)/.617f);
        point.y-=.127f*settle*lower;
        auto &crab=b.crabs[0];
        V pupil=crab.p+Y*(crab.D*.425f)+crab.f()*(crab.D*.181f);
        V shell=b.shells[5].at(honey::massCentre);
        float F=.863f-.119f*a+.243f*r;
        float tilt=-.023f+.037f*a-.016f*r;
        float wave=ss(14.18f,15.66f,s);
        float turn=ss(15.74f,16.72f,s);
        V sharp=mix(pupil,V(10.52f,.97f,1.68f),wave);
        sharp=mix(sharp,shell+un(eye-shell)*1.78f,turn);
        V f=un(point-eye),right=un(cross(Y,f)),up=cross(f,right);
        point+=right*(.041f*sinf(s*1.16f)+.0064f*sinf(3.84f*s));
        point+=up*(.026f*sinf(s*1.63f+.53f)+.009f*sinf(3.48f*s));
        Camera cam(w,h,eye,point,F,tilt);
        cam.focus=max(.2f,dot(sharp-eye,cam.f));
        cam.iris=.193f-.066f*wave+.037f*r;
        // The iris closes as he sees the empty mouth. The last look holds
        // both the nearer shell and the watcher's eyes for the cut.
        float together=ss(18.77f,19.94f,s);
        cam.focus=mix(cam.focus,dot(mix(pupil,shell,.625f)-eye,cam.f),together*.74f);
        cam.iris*=1-.417f*together;
        return cam;
    }
};
}
#define Shot Take
#include "../shore/exposure.h"
#undef Shot
#include "../shore/strand.h"
namespace coast{
inline float timeAtLens=14;
inline float contactBed(V eye,V ray){
    float d=seaBed(eye,ray);
    if(d<.015f||timeAtLens<16.01f)return d;
    V p=eye+ray*d;
    if(p.x<5.8f||p.x>21.7f||p.z<-2.13f||p.z>11.9f)return d;
    float g=honey::dent(p.x,p.z,timeAtLens);
    float slope=ray.y+(p.z>4.f?.022f*ray.z:0);
    if(abs(slope)<.014f||abs(g)<.0001f)return d;
    for(int i=0;i<5;i++){
        d+=clip((ground(p.x,p.z)+g-p.y)*.62f/slope,-.234f,.234f);
        p=eye+ray*d;g=honey::dent(p.x,p.z,timeAtLens);
    }
    return d;
}
inline void pressure(Pressure&field,float s){
    timeAtLens=s;
    field.history(s);
    if(s<=16.01f)return;
    constexpr float R=Pressure::R,step=1/R,X=Pressure::Ox,Z=Pressure::Oz;
    for(int j=int((Z-1.8f)*R);j<min(int((Z+9.1f)*R),Pressure::H);j++){
        float z=j*step-Z;
        for(int i=int((X+6.f)*R);i<(X+19.f)*R;i++){
            float x=i*step-X;float h=honey::dent(x,z,s);
            if(abs(h)<.00002f)continue;
            float dx=(honey::dent(x-step,z,s)-honey::dent(x+step,z,s))*R*.5f;
            float dz=(honey::dent(x,z-step,s)-honey::dent(x,z+step,s))*R*.5f;
            field.imprint(i,j)+=V(dx,dz,-h*3.8f);
        }
    }
}
}
#define seaBed contactBed
#include "../shore/camera.h"
#undef seaBed
