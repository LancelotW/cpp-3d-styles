#pragma once
#include "../shore/stage.h"

// Keep the shore blocking intact. All the original rigs, footprints and
// light probes see one revised trajectory, including sub-frame shutter times.
#define block shoreBlocking
#include "../shore/block.h"
#undef block
#include "../shore/spiral.h"

namespace thief {
using queuework::pulse;
using queuework::flat;
using queuework::angle;
inline V turn(V v,V axis,float a) {
    float c=cosf(a),s=sinf(a);
    return v*c+cross(axis,v)*s+axis*(dot(axis,v)*(1-c));
}
inline void orient(Pose& p,V f,V r){
    f=un(f);
    p.yaw=atan2f(f.x,-f.z);p.pitch=atan2f(f.y,len(flat(f)));
    V side=un(cross(f,Y));
    p.roll=atan2f(dot(r,cross(side,f)),dot(r,side));
}
inline void apply(Pose& p,V axis,float a){
    orient(p,turn(p.f(),axis,a),turn(p.r(),axis,a));
}
inline V bed(V q,float plus=0){q.y=ground(q.x,q.z)+plus;return q;}
inline V pupil(const CrabPose&c){return c.p+Y*(c.D*.424f)+c.f()*(c.D*.181f);}
const V flank=un(V(.812f,0,.583f)),outsea=cross(flank,Y);
const V back=un(V(.714f,0,-.700f)),across=cross(back,Y);
constexpr float peck=151.f/24.f;
constexpr float tap=64.f+116.f/24.f;
constexpr float pinch=64.f+125.f/24.f;
constexpr float gone=64.f+148.f/24.f;

// A sidestep at a glancing angle to the lens, driven by the very same
// four-foot contact solver as the rest of the film. The cap drops on the
// checks, then leans towards the outside of the first sharp change of course.
inline void lunge(Blocking& b,float s){
    auto& c=b.crabs[0];auto& cap=b.shells[0];
    float recoil=pulse(s,5.191f,5.46f,5.874f,6.139f);
    float dash=ss(6.031f,6.398f,s);
    float run=ss(6.306f,6.797f,s);
    float check=ss(4.226f,5.71f,s);
    float pivot=.481f*ss(6.05f,6.41f,s)*ss(7.993f,7.018f,s)-.191f*recoil;
    float crouch=pulse(s,5.23f,5.599f,5.987f,6.182f);
    float jolt=pulse(s,6.087f,6.205f,6.232f,6.462f);
    float slip=pulse(s,6.12f,6.37f,6.474f,6.891f);
    V shift=flank*(-1.954f*check+.896f*dash+1.058f*run)
           +outsea*(.148f*recoil-.489f*pulse(s,6.112f,6.61f,6.86f,7.964f));
    V center=shellCenter(cap);
    center.y=0;
    V q=center+shift;
    V foot=c.p;
    float yaw0=cap.yaw;
    float pitch=cap.pitch-.089f*crouch+.036f*jolt;
    float roll=cap.roll-.124f*jolt+.22f*slip;
    float lift=cap.p.y-ground(center.x,center.z)-spiralRest(0,cap.pitch,cap.roll)*cap.D;
    cap.yaw+=pivot;cap.pitch=pitch;cap.roll=roll;
    cap.p=q-flat(cap.rot(spiralCenter(0)*cap.D));
    cap.p.y=ground(q.x,q.z)+spiralRest(0,pitch,roll)*cap.D+max(-.013f,lift-.051f*crouch+.088f*jolt);
    c.p=bed(q+turn(flat(foot-center),Y,-pivot)+flat(cap.f()-facing(yaw0)*cosf(pitch))*.011f);
    c.yaw+=pivot;
    c.aperture=cap;c.attachment=cap.p;c.axis=cap.f();
    c.feelers*=1-.75f*pulse(s,5.221f,5.408f,5.724f,6.077f);
    c.feelers*=1-.71f*pulse(s,6.014f,6.201f,6.397f,6.872f);
    c.emerge=c.extension=1-.221f*crouch-.102f*jolt;
    c.withdrawal=1-c.emerge;
    c.eyes*=1-.252f*crouch;
}
inline CrabPose walker(float s){
    auto b=queuework::core(s,true);
    lunge(b,s);
    return b.crabs[0];
}
inline void sprint(Blocking& b,float s){
    lunge(b,s);
    constexpr float rate=72.f,begin=4.f;
    static const auto steps=[](){
        std::array<float,292> p{};
        p[0]=shoreBlocking(begin).crabs[0].phase;
        CrabPose a=walker(begin);
        for(int i=1;i<int(p.size());i++){
            CrabPose d=walker(begin+i/rate);
            float y=abs(queuework::yawDelta(d.yaw,a.yaw));
            float advance=(len(flat(a.p-d.p))/d.D+.127f*y)/.26f;
            p[i]=p[i-1]+min(8.32f/rate,advance);
            a=d;
        }return p;
    }();
    float k=(s-begin)*rate;int j=max(0,int(k));auto& c=b.crabs[0];
    c.phase=mix(steps[j],steps[j+1],fr(k));
    auto a=walker(s-.01f),d=walker(s+.01f);
    c.velocity=flat(d.p-a.p)*50.f;
    float angular=abs(queuework::yawDelta(d.yaw,a.yaw))*50.f;
    c.gait=c.walk=ss(.042f,.711f,len(c.velocity)/c.D+.17f*angular)*c.legs;
}
inline V miss(){
    static const V p=[](){
        auto b=shoreBlocking(peck);
        lunge(b,peck);
        return bed(b.crabs[0].p-flank*.991f-outsea*.566f);
    }();
    return p;
}
inline const ShellPose& originalCap(){
    static const auto cap=shoreBlocking(tap).shells[0];
    return cap;
}
// The angular coordinate is attached to the moulding. Both jaws and the
// swinging lid refer to this exact patch of the folded tamper band.
inline float biteAngle(){
    static const float theta=[](){
        auto cap=originalCap();V radial=un(-back-across*.045f);
        return atan2f(dot(radial,cap.u()),dot(radial,cap.r()));
    }();
    return theta;
}
inline V bitePoint(const ShellPose&cap){
    float a=biteAngle();
    return cap.at(shellwork::capPoint(a,{.4812f,.044f,0},4)*cap.D);
}
inline V biteDirection(const ShellPose&cap){
    return cap.r()*cosf(biteAngle())+cap.u()*sinf(biteAngle());
}
inline ShellPose stole(float s) {
    ShellPose q=originalCap();
    V n=un(flat(biteDirection(q))),k=cross(n,Y);
    float dt=max(0.f,s-tap);
    float strike=ss(-.03f,.076f,s-tap);
    float bump=expf(-9.22f*dt)*sinf(42.f*dt);
    float scrape=ss(tap-.026f,tap+.248f,s);
    float t=s-pinch;
    float torsion=.061f*bump+.086f*strike-.044f*scrape;
    float lever=ss(-.012f,.337f,t),heave=ss(.115f,.683f,t);
    float swing=.139f*lever+.661f*heave+.128f*sinf((t-.3f)*12.3f)*ss(.312f,.58f,t);
    float angle=.057f*bump+.019f*scrape+swing;
    V axis=turn(k,Y,torsion);
    V lip=bitePoint(q);
    V pivot=q.p-q.f()*(.39f*q.D)-n*(.448f*q.D);
    V shift=back*(.047f*strike+.042f*scrape-.034f*bump)+across*(.045f*bump+.082f*scrape);
    // A light first lever about the opposite bottom edge breaks the seal
    // in the sand. A fraction of a second later it hangs free and overshoots.
    V lift=-back*(.138f*lever+1.497f*ss(.27f,1.12f,t))
           +Y*(.11f*lever+5.79f*sq(max(0.f,t-.167f))+.114f*ss(.19f,.41f,t))
           +across*(.107f*lever+.717f*ss(.18f,1.15f,t));
    V center=shellCenter(q);
    V spun=turn(lip-center,Y,torsion)+center;
    V contact=turn(spun-pivot,axis,angle)+pivot+shift+lift;
    apply(q,Y,torsion);
    apply(q,axis,angle);
    q.p+=contact-bitePoint(q);
    if(s>gone+.23f)q.visible=false;
    return q;
}
// Preserve the early scuttle and the defensive reflex. After the recoil the
// new shell finds its natural resting face in a single, slightly bouncing tip.
inline void fold(Blocking& b,float s){
    // The animal has already put its left foot down before the shell falls.
    // Let that last planted foot begin the turn. The underside takes the
    // weight just before the last of the knees clears the aperture.
    if(s>=68.019f&&s<68.42f){
        auto& sh=b.shells[1];auto& c=b.crabs[0];
        float bank=.557f*ss(68.032f,68.42f,s);
        V ctr=shellCenter(sh);
        V off=c.p-flat(ctr);
        sh.yaw-=bank;
        sh.p=ctr-sh.rot(spiralCenter(1)*sh.D);
        float floor=ground(ctr.x,ctr.z)+spiralRest(1,sh.pitch,sh.roll)*sh.D-.022f;
        sh.p.y=mix(sh.p.y,floor,ss(68.284f,68.369f,s));
        c.aperture=sh;c.attachment=sh.p;c.axis=sh.f();
        c.yaw-=bank;c.p=bed(ctr+turn(flat(off),Y,bank));
    }
    if(s>=68.42f&&s<70.24f){
        float u=s-68.42f;
        float phase=ss(.014f,.438f,u);
        float settle=ss(.018f,.574f,u);
        float rebound=max(0.f,u-.506f);
        float tr=sin(37.f*rebound)*expf(-10.6f*rebound);
        auto a=queuework::worn(0,1,68.42f,true);
        auto d=queuework::worn(0,1,70.24f,true);
        a.yaw-=.557f;
        auto q=queuework::blend(a,d,settle);
        q.yaw=angle(a.yaw,d.yaw,phase)+.032f*tr;
        q.pitch-=.09f*tr;q.roll+=.074f*tr;
        q.hop+=.066f*max(0.f,tr);
        auto home=queuework::object(1,q,s,false);
        b.shells[1]=home;
        auto& c=b.crabs[0];
        c.aperture=home;c.attachment=home.p;c.axis=home.f();
        c.yaw=home.yaw;c.p=bed(home.p+facing(c.yaw)*(.10f*c.D));
    }
    if(s>=68.26f){
        auto&sh=b.shells[1];sh.wet=.217f+(sh.wet-.217f)*.491f;
    }
    if(s>=tap-.031f&&s<=gone+.25f)b.shells[0]=stole(s);
    if(s>gone+.22f)b.shells[0].visible=false;
}
}
inline Blocking block(float s){
    auto b=shoreBlocking(s);
    if(s>=4.f&&s<8.f)thief::sprint(b,s);
    if(s>=68.f)thief::fold(b,s);
    return b;
}
