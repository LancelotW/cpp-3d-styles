#pragma once
#include "take.h"
namespace lowtide {
// A compliant limit for the moving joints. On a plain cylinder a small arm
// could grip at any azimuth. On this cap it must work round the two ends
// of the torn seal, which have sprung away from the skirt. Solve once for
// a single clearance of the whole hand. The fingers keep their sections.
struct Rim {
    const Pose& cap;
    float d;
    Rim(const Pose& p,float diam):cap(p),d(diam){}
    float excess(V p,V dir,float allowance)const{
        V v=cap.to(p)/d;
        float r=sqrtf(sq(v.x)+sq(v.y)),y=-v.z;
        if(r<.385f||r>.582f||y<-.061f||y>.178f)return 0;
        float theta=atan2f(v.y,v.x);if(theta<0)theta+=TAU;
        if((theta>1.354f&&theta<1.575f)||(theta>4.714f&&theta<4.858f))return 0;
        V lip=shellwork::capPoint(theta,{.499f,0,0},4);
        float s=sqrtf(sq(lip.x)+sq(lip.y));
        float out=(s-r)*d+allowance,under=(y+lip.z)*d+allowance;
        if(out<=0||under<=0)return 0;
        float along=dot(dir,cap.f());
        float radial=dot(dir,cap.r()*(v.x/r)+cap.u()*(v.y/r));
        if(along<.001f&&radial<.001f)return 0;
        return min(out/max(radial,.001f),under/max(along,.001f));
    }
    // The limb starts at its socket. Pressure is taken at the elbow and
    // passes undiminished to the hard nail, which cannot go through the rim.
    void brace(Stage&g,size_t first,V root,V dir,float arch,float limit,float allowance)const{
        float force=0;
        auto test=[&](V p){
            float reach=ss(.012f,arch,len(p-root));
            if(reach>.114f)force=max(force,excess(p,dir,allowance)/reach);
        };
        for(size_t i=first;i<g.faces.size();++i){
            auto& t=g.faces[i];
            if(t.m.k==CHITIN||t.m.k==EYE){
                test(t.a.p);test(t.b.p);test(t.c.p);
            }
        }
        if(force<.0002f)return;
        dir*=min(force,limit);
        auto scatter=[&](PN& q){q.p+=dir*ss(.012f,arch,len(q.p-root));};
        for(size_t i=first;i<g.faces.size();++i){
            auto &t=g.faces[i];scatter(t.a);scatter(t.b);scatter(t.c);
        }
    }
};
inline void hold(coenobita::Animal&a,CrabPose&rig,int side,float k){
    size_t first=a.g.faces.size();
    auto oldTip=rig.tipBig;
    float weight=rig.bigWeight,ext=a.out;
    float seek=side==1?pulse(k,350.2f,357,358.23f,365.34f):0;
    if(seek>0){
        // The violet claw goes flat outside the lip. It takes his weight
        // for an instant and stays planted as the first leg follows.
        auto station=pose(357);
        V there=station.p+facing(station.a)*.974f+across(station.a)*.241f;
        rig.tipBig=bed(there,.0771f+.061f*ss(358,361,k));
        rig.bigWeight=seek;
        a.out=mix(ext,.955f,seek);
    }
    a.chela(side);
    a.out=ext;rig.tipBig=oldTip;rig.bigWeight=weight;
    if(k>281&&k<310.25f){
        auto& cap=rig.aperture;
        V tip=(side>0?rig.tipBig:rig.tipSmall);
        V normal=un(tip-cap.p-cap.f()*dot(tip-cap.p,cap.f()));
        V shoulder=a.world(a.face(.089f*side,-.041f,-.029f));
        float take=ss(295.8f,300.6f,k);
        float margin=side>0?.031f*ss(290,287.1f,k):.023f*ss(292.5f,289.1f,k);
        V dir=un(mix(normal,cap.f(),.207f+.706f*take));
        Rim(cap,capD).brace(a.g,first,shoulder,dir,.237f,.122f,.0027f+margin);
    }
}
}
