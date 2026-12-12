#pragma once
#include "eyes.h"

namespace gift {
// One world texel pitch per take. At eye height the footprint of a shadow
// on the sand can be twenty times the effective size of the object itself.
// A fixed pitch stabilises that footprint through the turn and rack focus.
inline void fixtures(Illumination& light,const Stage& g) {
    auto& cam=g.cam;
    auto b=giftBlock(g.s);
    light.count=0;
    for(auto& sh:b.shells)if(sh.visible){
        float tucked=sh.owner<0?0.f:ss(.47f,.01f,b.crabs[sh.owner].emerge);
        light.entries[light.count++]={sh.p,sh.f(),1.f/sh.D,sq(sh.id?.311f:.519f),tucked};
    }
    int cut=cutAt(g.s);
    static constexpr float span[]={18.712f,16.461f,9.172f,13.861f,8.04f,10.66f,15.14f};
    V focus=cam.p+cam.f*cam.focus;
    float diameter=span[cut];
    if(cut==2)focus=point(.596f,1.079f,-.406f);
    if(cut==3)focus=point(-1.057f,1.073f,-.166f);
    if(cut==4)focus=point(-2.985f,.554f,-.789f);
    if(cut==5)focus=point(-1.366f,.779f,-.866f);
    int n=g.w<1000?1202:g.w<1400?1660:1952;
    int foot=g.w<900?492:g.w<1400?708:842;
    light.contact.build(g,focus,diameter,foot);
    light.key.init(focus,sunlight,diameter,n,g);
    light.full.init(focus,{.05f,1.f,.125f},diameter*1.14f,n/2,g);
    light.sk1.init(focus,{.81f,.81f,-.17f},diameter,n/3,g);
    light.sk2.init(focus,{-.31f,.58f,-.79f},diameter,n/3,g);
}
}
