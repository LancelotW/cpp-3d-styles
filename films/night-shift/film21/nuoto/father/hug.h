#pragma once
#include "../puppet.h"

// A common rehearsal space for the two puppets. Positions are in metres,
// relative to the deck under Signor Bellini. x is his right, z is forward.
// The near side in the profile shot is negative x, Milo's right.
namespace hug {
using stage::V;
struct Chart {
    int child;                        // 0 red, 1 gold, 2 blue
    float t, kiss, u;                 // absolute, contact, relative time
    float height, width;
    V kid, shoulder, cap, capCentre, capRadii;
    float headPitch;                  // radians, up positive
    float open, wrap, farWing, nearWing, press, look;
    float take, wet, lift;            // acquire corner, blot, height of hand
    V pinch, corner, brow, eyes;
};
inline float ease(float a,float b,float x) {
    x=std::clamp((x-a)/(b-a),0.f,1.f);return x*x*(3-2*x);
}
inline float hold(float a,float b,float c,float d,float x){
    return ease(a,b,x)*ease(d,c,x);
}
inline Chart chart(float t){
    Chart h{};
    h.t=t;h.child=t<19?0:t<40?1:2;
    const bool blue=h.child==2; const int j=h.child;
    h.kiss=j==0?16.125f:j==1?24.625f:84.375f;
    float s=h.u=t-h.kiss;
    constexpr float height[]={1.58f,1.48f,1.29f},shoulder[]={1.272f,1.188f,1.009f};
    constexpr V cap[]={{.083f,.110f,.101f},{.081f,.108f,.098f},{.077f,.102f,.094f}};
    constexpr float width[]={.382f,.359f,.319f};
    h.height=height[j];h.width=width[j];h.capRadii=cap[j];
    h.open=ease(-2.78f,-2.01f,s);
    h.farWing=ease(-1.28f,-.64f,s);
    h.nearWing=ease(-1.155f,-.39f,s);
    h.wrap=(h.farWing+h.nearWing)*.5f;
    h.press=hold(-.38f,-.06f,.22f,.63f,s);
    h.look=blue?ease(1.01f,2.21f,s):0.f;
    // Three transfers of weight. The pelvis passes smoothly over the first
    // two feet and comes nearly to rest as the trailing foot draws level.
    auto move=[](float a,float b,float u,float v,float k,float l,float x){
        x=std::clamp((x-a)/(b-a),0.f,1.f);
        return u+(v-u)*x*x*(3-2*x)+(b-a)*x*(1-x)*((1-x)*k-x*l);
    };
    float travel=s<-1.87f?move(-2.50f,-1.87f,0,.373f,0,.68f,s):
                 s<-1.28f?move(-1.87f,-1.28f,.373f,.803f,.68f,.56f,s):
                             move(-1.28f,-.78f,.803f,1,.56f,0,s);
    auto transfer=[&](float a,float b){return sinf(3.14159265f*std::clamp((s-a)/(b-a),0.f,1.f));};
    float a=transfer(-2.50f,-1.87f),b=transfer(-1.87f,-1.28f),c=transfer(-1.28f,-.78f);
    float x=.014f*(-a+b-.64f*c);
    h.kid={x,0,.87f-(blue?.515f:.495f)*travel};
    // A little flexion for the older children. Milo leans back into his
    // planted heels to discover his father's face in the last two-shot.
    float nest=hold(-1.21f,-.27f,.88f,1.90f,s);
    float rock=blue?hold(-1.05f,-.55f,-.38f,.33f,s):0;
    float inclination=.008f*(a+b+c)+.011f*nest;
    h.shoulder=h.kid+V{.23f*x+.014f*rock-.004f*nest,
                        shoulder[j]+.012f*(a+b+.67f*c)-(.011f+(j==0?.017f:0.f))*nest-.004f*h.press,
                        -inclination+.058f*h.look};
    h.headPitch=(.155f+.035f*j)*(1-ease(-1.55f,-.51f,s))-.117f*nest+
                     (.213f+.070f*hold(3.42f,4.54f,6.4f,7.35f,s))*h.look;
    float cp=cosf(h.headPitch),sp=sinf(h.headPitch);
    h.capCentre=h.shoulder+V{.004f*rock-.003f*nest,h.height-cap[j].y-shoulder[j]+.024f*sp-.049f*(1-cp),
                              -.023f+.054f*sp-.004f*nest};
    float ry=cap[j].y, rz=cap[j].z,yt=sqrtf(ry*ry*cp*cp+rz*rz*sp*sp);
    h.cap=h.capCentre+V{0,yt,(ry*ry-rz*rz)*cp*sp/yt};
    // The facing edge belongs to his right hand. One thumb's thickness
    // separates the fingertip pinch from the woolly face of the fold.
    h.take=blue?ease(88.12f,88.93f,t):0;
    h.wet=blue?hold(89.38f,89.60f,90.61f,91.0f,t):0;
    h.lift=blue?hold(88.93f,89.60f,90.61f,91.36f,t):0;
    float rub=ease(89.65f,90.17f,t)-.38f*ease(90.20f,90.54f,t);
    h.brow={-.061f-.024f*rub,1.302f-.008f*rub,.179f-.036f*rub};
    h.corner=h.shoulder+V{-.135f,-.037f,-.061f};
    h.pinch=stage::mix(h.corner,h.brow+V{-.010f,.002f,.014f},h.lift)
              +V{-.049f,.022f,-.031f}*(4*h.lift*(1-h.lift));
    // The visible eye on his father's left. The small vertical journey
    // follows the breath. It is measured at the surface of the iris.
    V mark{-.0548f,1.2399f,.1668f};
    mark+=V{.0041f,.0114f,-.0002f}*
            (hold(87.11f,87.39f,87.46f,87.97f,t)+.52f*hold(88.43f,88.71f,88.78f,89.29f,t));
    mark=stage::mix(mark,V{-.0478f,1.249f,.171f},hold(88.86f,89.62f,90.65f,91.12f,t));
    mark=stage::mix(mark,V{-.0516f,1.2484f,.1669f},ease(91.13f,91.68f,t));
    mark=stage::mix(mark,V{-.0536f,1.2205f,.1819f},ease(91.77f,92.63f,t));
    h.eyes=stage::mix(stage::mix(V{0,1.705f,.173f},h.cap+V{-.022f,.061f,.051f},ease(-1.35f,-.08f,s)),mark,h.look);
    return h;
}
} // namespace hug
