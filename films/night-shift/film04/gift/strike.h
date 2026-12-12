#pragma once
#include "perform.h"
namespace gift {
// Reuse the two jaws, horn profiles and feather map. Unlike the previous
// encounter this is a single falling blow on the flat disc, no second grab.
inline V wound(const ShellPose& q){
    return q.at(V(.102f,-.082f,-.393f)*q.D);
}
inline V impact(){
    static V p=wound(capAt(knock));
    return p;
}
// A brief indentation in a thin resilient disc. The bill and both
// moulded surfaces share this displacement for the hard frame of contact.
inline float dent(float t){
    float d=t-knock;
    if(d<-.0022f||d>.16f)return 0.f;
    if(d<0)return .019f*ss(-.0022f,0.f,d);
    return .019f*expf(-32.f*d)*cosf(55.f*d)*ss(.16f,.104f,d);
}
inline void displace(Stage& g,const ShellPose&q,int from){
    const float stroke=dent(g.s);
    if(abs(stroke)<.00001f)return;
    V normal=-q.f();
    V contact=wound(q);
    auto flex=[&](PN& v){
        V disp=v.p-contact;
        float h=dot(disp,normal);if(h<-.204f)return;
        V axis=disp-normal*h;
        float rr=len2(axis);
        if(rr>.530f)return;
        float u=sat((rr-.014f)*1.938f);
        v.p-=normal*(stroke*(1-sm(u)));
        V grad=axis*(stroke*23.256f*u*(1-u));
        v.n=un(v.n-grad*dot(v.n,normal));
    };
    for(int i=from;i<int(g.faces.size());++i){
        auto& face=g.faces[i];
        flex(face.a);flex(face.b);flex(face.c);
    }
}
inline thief::Strike tern(float t){
    thief::Strike b(64.f);
    b.enter=t>75.061f&&t<76.232f;
    b.first=false;
    float d=t-knock;
    float air=clip(-d/.345f,0.f,1.f);
    float fall=(1.198f*air-.198f*air*air)*3.442f;
    float peel=ss(.019f,.21f,d);
    float retreat=ss(.218f,.702f,d);
    float bounce=sinf(43.f*max(d,0.f))*expf(-15.16f*max(d,0.f));
    float speed=ss(-.337f,.017f,d);
    float thrust=ss(-.112f,.006f,d);
    b.attack=.976f+.175f*speed-.133f*thrust+.048f*bounce-.124f*peel+.191f*retreat;
    b.roll=.021f-.132f*speed-.09f*peel+.27f*retreat;
    b.azimuth=.143f-.077f*speed+.184f*retreat;
    b.gap=.034f+.503f*pulse(d,-.363f,-.172f,-.116f,-.007f)+.316f*pulse(d,.079f,.212f,.324f,.49f);
    V n=un(-across*cosf(b.attack)+Y*sinf(b.attack)+away*b.azimuth);
    V u=turn(un(across*sinf(b.attack)+Y*cosf(b.attack)),n,b.roll);
    V v=un(cross(n,u));
    b.target=impact()+Y*(fall+.569f*peel+.121f*bounce+6.72f*sq(retreat))
             -across*(.604f*fall+.097f*peel+.062f*bounce+3.31f*retreat)
             +away*(.098f*fall-.211f*peel+.732f*retreat);
    b.skull={b.target,n,u,v};
    b.articulate();
    if(b.enter){
        // Find the lowest sweep of both articulated tips, then bring that
        // patch to the face of the disc at the instant of the clack.
        ShellPose cap=capAt(knock);
        V normal=-cap.f();
        float low=.5f;
        for(int j:{0,1})for(int k=0;k<19;k++)for(int ia=0;ia<16;ia++){
            V p=b.jaw[j].at(thief::horn(-.0298f+k*.0063f,TAU*ia/16.f,j));
            low=min(low,dot(p-b.target,normal));
        }
        b.target+=normal*(-.000088f-low-dent(t));
        b.skull.nose=b.target;b.articulate();
    }
    return b;
}
// Close enough now that the first wingtip passes through focus. A gust
// fans the long outer vanes as the bird brakes above the little crab.
inline void primaries(thief::FlyingShade& f,float s){
    float dt=s-69.333333f;
    if(abs(dt)>.598f)return;
    f.active=true;
    float open=ss(-.31f,.133f,dt);
    float tilt=-.635f+.259f*open;
    V sweep=turn(-across,Y,tilt),row=cross(sweep,Y);
    V wrist=mark(2.451f,-8.616f)+sweep*(20.53f*dt+2.251f*sq(dt))
             +row*(4.86f+5.721f*sq(dt));
    static constexpr float length[]={6.493f,7.434f,8.041f,8.416f,8.639f,
                                     8.528f,8.121f,7.882f,7.354f,6.851f};
    for(int i=0;i<10;i++){
        float a=i/9.f-.5f;
        float lag=.26f*sq(a+.5f)*sinf(5.37f*dt+.26f*i);
        V roots=wrist+sweep*(3.693f*a)+row*(1.147f*sq(a));
        V tip=wrist+sweep*((8.439f+2.27f*open)*a-.336f+lag)
                  -row*(length[i]+.281f*sinf(7.06f*dt+.443f*i));
        float bow=-.169f+.441f*a+.089f*sinf(3.74f*dt+.297f*i);
        float vane=(.647f-.139f*a)*(.915f+.089f*cosf(9.21f*dt+i*.617f));
        f.blade(roots,tip,vane,bow,.151f+.041f*a,.96f);
        V d=un(cross(tip-roots,Y));
        f.blade(roots-d*.104f,tip-d*.05f,vane*.834f,bow-.061f,.159f,.91f);
    }
    V base=wrist+row*1.75f;
    f.leaf(base.x,base.z,row.x,row.z,5.59f,3.82f,.976f,.321f);
}
inline void suncoat(float t){
    auto& f=thief::flight;f.active=false;
    if(t<68.73f||t>77.48f)return;
    f.reset();f.opacity=.986f;
    // The outer primaries arrive first, curved across the bright stone
    // of the shell. The last half-flap turns seaward towards the cap.
    primaries(f,t);
    f.sweep(t,69.815f,mark(-.537f,-3.154f),-across,1.266f,.061f,.831f);
    f.sweep(t,70.912f,mark(-1.841f,.382f),-across,1.204f,.578f,.817f);
    f.sweep(t,73.303f,mark(-1.77f,-.89f),across,1.36f,-.45f,.907f);
    f.cover(t,73.816f,75.142f,75.637f,76.897f,mark(-2.769f,-.781f),across);
    f.sweep(t,76.574f,mark(-3.011f,-.236f),-across,1.521f,.34f,.772f);
}
inline void strike(Stage& g,const thief::Strike&b,coast::Exposure&ex){
    if(!b.enter)return;
    for(int j:{0,1}){
        thief::bill(g,b,j);ex.registerPart(g.faces.size(),12+j);
    }
    if(g.visible(b.skull.at(4.71f,.19f,0),2.74f)){
        thief::plumage(g,b);thief::mouth(g,b);thief::eye(g,b);
        ex.registerPart(g.faces.size(),14);
    }
}
}
