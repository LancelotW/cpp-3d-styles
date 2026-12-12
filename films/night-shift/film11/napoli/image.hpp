#pragma once
#include "coverage.hpp"
namespace salone {
inline void expose(const Scene& s,const Lens& lens,const Plate& plate,const Electrics& rig,Negative& f,bool reflected){
    auto& cam=plate.c;int w=plate.w,h=plate.h;float inv=1.f/cam.focal;
    for(int y=0,k=0;y<h;y++){
        V left=cam.f+cam.u*((h*.5f-y-.5f)*inv);
        for(int x=0;x<w;x++,k++){
            V ray=left+cam.r*((x+.5f-w*.5f)*inv);
            auto& frag=plate.opaque[k];
            V p,velocity;int obj=0;
            if(frag.id<0){
                p=cam.p+ray*180000.f;
                f.image.a[k]=sky(s,norm(ray));f.depth[k]=180000;
            }else{
                const auto& t=s.tris[frag.id];
                Hit hit=plate.hit(t,frag,ray,x,y);hit.reflected=reflected;p=hit.p;
                f.image.a[k]=rig.develop(s,plate,hit,t.m);
                f.depth[k]=hit.depth;obj=t.object;velocity=t.velocity;
            }
            f.object[k]=std::clamp(obj,0,255);
            f.motion[k]=rate(lens,f,p,velocity,frag.iz,x,y);
        }
    }
}
}
