#pragma once
#include "shark-hide.h"
namespace animals::cow {
inline void build(Scene&s,int who=0){
    Spine b(s.s,who,&s.pose);V near=b.put({.392f,0.f,0.f});
    int lod=0;
    if(s.visible(near,.646f*b.scale)){
        float density=detail(s,near)*b.scale;
        lod=density>755.f?3:density>351.f?2:density>111.f?1:0;
    }
    if(!who&&s.shot==dark::MOUTH&&s.s>73.24f)lod=max(2,lod);
    s.velocity=b.velocity;
    casing(s,b,lod);face(s,b,lod);fins(s,b,lod);
    if(lod>0)passengers(s,b,lod);
    if(!who&&s.s>78.274f){
        // The grains are released only once, then drift away from the area
        // where the jaw has brushed one of the whale's throat grooves.
        for(int j=0;j<3;j++){
            float at=78.274f+.141f*j;
            if(s.s<at)continue;
            Spine old(at,0,&s.pose);
            V q=old.put(rim(old,PI-.74f+.094f*j,true));
            s.puff(q+V(-.013f,-.011f,-.037f),V(-.098f,.107f,-.127f),s.s-at,.051f,.067f,9147+j);
        }
    }
    s.velocity=0;
}
}
