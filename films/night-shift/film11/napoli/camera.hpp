#pragma once
#include "gallery.hpp"
#include "bake.h"
namespace salone {
constexpr float mountAngle=.107f;
constexpr float cardW=169,cardH=97;
constexpr V cardCentre(-116,57.75f,-28);
constexpr float front=-188,back=185,wallL=-250,wallR=248,lid=281;
inline Basis cardFace(){return {cardCentre,X,{0,cosf(mountAngle),sinf(mountAngle)},{0,-sinf(mountAngle),cosf(mountAngle)}};}
inline Basis loafPose(){return moveTo({93,25.5f,8})*yaw(-.108f)*pitch(-.218f);}
inline V convert(baker::V v){return {v.x,v.y,-v.z};}
inline V pointOf(baker::V p){return loafPose().point(convert(p)*10);}
inline baker::Request carbon(){return {baker::COAL,87,1,1,true,1};}
struct Lens : Camera {
    float shutter=.69f,exposure=1,field=480;
    V aim;
    float swing=0,axial=0;
    // The lens swings slightly about the seal. The focal plane
    // settles parallel to the paper as we approach its face.
    float inverseFocus(float tangent)const{
        return (1+swing*tangent)/(focus+swing*axial);
    }
};
// A single, continuous exposure plan shared by both sections of the reel.
// The case, daylight, mount and visitors stay fixed to the same floor.
inline Lens take(float t,int w,int h){
    Lens c;c.w=w;c.h=h;c.nearZ=.17f;
    auto seal=baker::mark(carbon());
    V stamp=pointOf(seal.p),pan=loafPose().r;
    V start=stamp+pan*mix(-17.6f,-2.1f,smooth(86.37f,90.1f,t))-10.55f*(1-smooth(87.04f,88.84f,t));
    start+=loafPose().f*mix(2.5f,-.91f,smooth(86.62f,90.78f,t))+2.35f*(1-smooth(87.13f,88.77f,t));
    float breathe=smooth(87.10f,91.84f,t);
    float spread=ease(87.08f,94.31f,t);
    float room=smooth(89.24f,94.73f,t);
    float settle=ease(93.50f,96.70f,t);
    float push=ease(95.75f,97.68f,t);
    float read=smooth(96.40f,102.28f,t);
    float leaveSeal=smooth(88.9f,92.49f,t);
    float close=smooth(95.91f,97.18f,t);
    V focus=mix(start,V(89,61,-34),leaveSeal);
    focus=mix(focus,cardCentre,close);
    V wideAim=mix(V(90,56,-40),V(-5,81,0),room);
    wideAim.y+=14.5f*room*(1-settle);
    c.aim=mix(start,wideAim,smooth(88.9f,92.91f,t));
    float distance=251+371*room+17*spread-48*settle;
    float field=13.81f+8.09f*smooth(87.24f,88.66f,t)+624*powf(spread,1.34f)+30.1f*breathe-22*settle;
    float azimuth=-.305f+.51f*smooth(86.84f,92.83f,t)-.205f*settle;
    float tilt=.85f-.833f*ease(87.90f,93.21f,t)+.090f*settle;
    float lift=1.16f*(.59f*ease(90.67f,94.30f,t)+.41f*ease(91.93f,94.95f,t))*(1-ease(95.03f,97.46f,t));
    field+=lift*152.f;
    distance+=lift*107.f;
    c.aim.y+=lift*21.5f;
    c.aim.x+=lift*7.6f;
    tilt+=lift*.056f*(1-ease(95.33f,96.664f,t));
    // The final move is along the normal of the printed face. Film plane,
    // baseline, register and mount edges are all parallel from here on.
    c.aim=mix(c.aim,cardCentre+X*(43.6f-3.3f*read)+cardFace().u*(5.4f-1.7f*read),push);
    distance=mix(distance,312-25*read,push);
    field=mix(field,313-48.2f*read,push);
    c.field=field;
    c.r={cosf(azimuth),0,-sinf(azimuth)};
    c.f={sinf(azimuth)*cosf(tilt),-sinf(tilt),cosf(azimuth)*cosf(tilt)};
    c.u=cross(c.f,c.r);
    c.p=c.aim-c.f*distance;
    c.focal=w*distance/field;
    c.iris=mix(1.13f,16.8f,ease(89.87f,92.49f,t))-.77f*settle-4.58f*push+1.3f*lift;
    c.focus=dot(focus-c.p,c.f)+1.38f*smooth(88.17f,86.67f,t);
    float separate=smooth(90.04f,92.29f,t)*(1-smooth(96.05f,97.18f,t));
    c.swing=.46f*separate;
    c.axial=dot(V(93,55,-33)-c.p,c.r);
    c.iris*=1.f-.117f*separate;
    // Let the visitor and the crumb share a little more depth as she
    // stoops. Keep the plane of sharpest focus on the object itself.
    c.iris*=1.f-.339f*ease(94.07f,95.41f,t)*(1-ease(95.94f,97.13f,t));
    c.shutter=mix(.48f,.71f,smooth(89,92.26f,t));
    c.exposure=mix(.85f,1.12f,smooth(87.00f,88.19f,t));
    return c;
}
}
