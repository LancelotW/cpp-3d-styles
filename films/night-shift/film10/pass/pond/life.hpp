#pragma once
#include "../pass.hpp"

// SI in the landscape, millimetres at the modelling table.
namespace pond {
inline float clamp01(float a) { return a<=0?0:(a>=1?1:a); }
inline float pulse(float a,float b,float x) {
    float y = clamp01((x-a)/(b-a)); return y*y*(3.f-2.f*y);
}
inline float bell(float a,float b,float c,float d,float t) {
    return pulse(a,b,t)*pulse(d,c,t);
}
inline float sine01(float a){return .5f+.5f*std::sin(a);}
inline float puff(float dt) {return std::exp(-dt*dt);}

struct Leap { float a,b,dist,drift; };
inline constexpr Leap leaps[]={{65.10f,65.48f,.56f,.018f},{67.20f,67.56f,.61f,-.034f}};
struct Life {
    V p{};
    float t=0, yaw=0, pitch=0, bank=0, size=1;
    float squat=0, drive=0, flight=0, stretch=0, thump=0, breathe=0, call=0;
    float leftBlink=0,rightBlink=0, turn=0, lift=0;
    // Optional close-up performance. The optical axis and the lids can
    // move independently. A leap has one clock for all four limbs.
    float eyeLift=0, bound=0;
    int solo=0;
    V landingOffset{};
    float walk=0, step=0, sway=0, kick=0, brace=0, air=0, gather=0;
    float hue=0, value=1, mottling=1;
    int identity=0;
    V X{},Y{},Z{};
    V proportions=V(1),dye=V(1);
    float stride=56.f;
    V takeoff{};
    // Tangent plane under the feet, including the bank below the road.
    float terrain=0,dx=0,dz=0;
    float floorAt(V q)const{return terrain+dx*(q.x-p.x)+dz*(q.z-p.z);}
    float airborne()const{return p.y-terrain;}
    float push=-1.f, duration=0, landing=-1.f;
    void basis() {
        float sy=std::sin(yaw),cy=std::cos(yaw), sp=std::sin(pitch),cp=std::cos(pitch), sb=std::sin(bank),cb=std::cos(bank);
        V f(cy,0,sy),r(-sy,0,cy),u(0,1,0);
        X=f*cp+u*sp; V y=u*cp-f*sp;
        Y=y*cb+r*sb; Z=r*cb-y*sb;
    }
    V rotate(V v) const { return X*v.x+Y*v.y+Z*v.z; }
    V world(V v) const { return p+(rotate((v-V(0,29,0))*proportions)+V(0,29*proportions.y+lift,0))*(size*.001f); }
    V local(V q) const {
        V v=(q-p)*(1000.f/size)-V(0,29*proportions.y+lift,0);
        return V(dot(v,X),dot(v,Y),dot(v,Z))/proportions+V(0,29,0);
    }
};
inline float blink(float t,float speed=1.f) {
    t*=speed;
    return bell(-.188f,-.021f,.058f,.307f,t);
}
inline void leapState(Life& a,float t,float duration,float scale=1.f) {
    float u=t/duration;
    float dt=t-duration;
    if(dt>-.11f&&dt<.15f)a.landing=dt;
    a.squat+=scale*(.23f*bell(-.56f,-.40f,-.36f,-.22f,t)+bell(-.32f,-.085f,-.057f,.04f,t));
    a.drive+=scale*bell(-.08f,.019f,.044f,.185f,t);
    a.flight+=scale*pulse(-.12f,.019f,t)*pulse(duration+.10f,duration-.015f,t);
    a.stretch+=scale*bell(.14f,.89f,1.f,1.25f,u);
    a.thump+=scale*bell(-.04f,.046f,.08f,.285f,t-duration);
    a.kick+=scale*bell(-.055f,.178f,.336f,.88f,u)*(.39f+.61f*pulse(.125f,.277f,duration));
    a.brace+=scale*bell(.52f,.92f,1.01f,1.23f,u);
    a.air+=scale*bell(.0f,.115f,.84f,1.f,u);
    a.gather+=scale*bell(.55f,.81f,1.02f,1.36f,u);
    a.pitch+=scale*(.10f*bell(-.4f,-.22f,-.17f,-.072f,t)+.27f*bell(-.066f,.038f,.072f,.24f,t)
              -.23f*bell(.36f,.95f,1.02f,1.33f,u)+.037f*bell(.065f,.17f,.23f,.44f,t-duration));
    a.bank+=scale*(.073f*bell(-.23f,.088f,.129f,.27f,t)-.045f*bell(.29f,.36f,.42f,.65f,t));
}
inline float hopCoord(float u) {
    // A few centimetres of acceleration under load, and an asymmetric skid on landing.
    constexpr float a=.07f,b=.055f;
    if (u<-a) return 0;
    if (u<a) return sq(u+a)/(4*a);
    if (u>1+b) return 1;
    if (u>1-b) return 1-sq(1+b-u)/(4*b);
    return u;
}
inline V eyeSocket(int side) { return V(41.5f,51.86f,side*21.25f); }
inline Life score(float t) {
    Life a; a.t=t; a.p=V(.90f,0,2.46f);
    a.yaw=.541f-.065f*pulse(60.3f,60.84f,t)-.43f*pulse(64.40f,65.18f,t)-.090f*pulse(66.69f,67.28f,t);
    a.turn=.035f*bell(59.81f,60.3f,61.9f,62.44f,t);
    a.breathe=.14f+.69f*sine01(6.68f*t+.32f*std::sin(4.28f*t))+.11f*sine01(13.37f*t+.5f);
    a.call=.43f*bell(61.12f,61.41f,61.48f,61.75f,t)+.72f*bell(61.34f,61.53f,61.62f,61.94f,t);
    a.leftBlink=blink(t-59.18f,.91f)+blink(t-62.31f,.84f);
    a.rightBlink=blink(t-59.21f,.95f)+blink(t-62.278f,.86f);
    a.pitch=.021f*bell(60.45f,60.85f,61.65f,62.3f,t)+.018f*a.call+.004f*std::sin(4.1f*t);
    a.bank=.011f*std::sin(t*2.2f)+.025f*bell(59.7f,60.1f,62.37f,62.93f,t);
    for (auto& j:leaps) {
        float dur=j.b-j.a,dt=t-j.a,u=dt/dur, k=hopCoord(u);
        if(dt>=-.040f&&dt<.127f) {a.takeoff=a.p;a.push=dt;a.duration=dur;}
        a.p+=V(j.dist*k,.5f*9.45f*std::max(0.f,dt*(dur-dt)),j.drift*k);
        leapState(a,dt,dur);
        a.leftBlink+=.6f*blink(t-j.b-.04f,2.23f);
        a.rightBlink+=.52f*blink(t-j.b-.047f,2.29f);
    }
    a.lift=.50f*(a.breathe-.50f)+3.4f*a.drive-8.5f*a.squat-6.2f*a.thump;
    a.p.x+=.006f*a.thump-.008f*a.squat;
    a.basis(); return a;
}
inline V hero(float t) { return score(t).p; }
inline V focus(float t) { Life a=score(t);return a.world(eyeSocket(1)+V(4.f,1.1f,6.7f)); }
inline V second(float t) { return V(-1.34f+.25f*hopCoord((t-75.13f)/.29f)+.38f*hopCoord((t-77.18f)/.36f)+.13f*hopCoord((t-80.38f)/.28f),0,6.25f); }
}
