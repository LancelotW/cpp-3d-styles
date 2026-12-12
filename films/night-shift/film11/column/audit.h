#pragma once
#include "api.h"
namespace inspection {
inline bool good(V p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
inline bool good(PN p){return good(p.p)&&good(p.n)&&std::isfinite(p.u)&&std::isfinite(p.v);}
inline void model(const Stage&g){
    for(auto&t:g.faces){
        if(!good(t.a)||!good(t.b)||!good(t.c)||!good(t.m.c)||!std::isfinite(t.m.a)||!std::isfinite(t.m.b)){
            fprintf(stderr,"Nonfinite model at time %.5f, material %d seed %d\n",g.s,t.m.k,t.m.seed);
            std::abort();
        }
    }
    for(auto&a:g.lights)if(!good(a.p)||!good(a.c)||!good(a.d))std::abort();
    for(auto&a:g.contacts)if(!good(a.p)||!std::isfinite(a.invHeight))std::abort();
}
inline void frame(const Frame&f,float time){
    for(int i=0;i<f.w*f.h;i++){
        if(!std::isfinite(f.z[i])||!good(f.color[i])||f.z[i]<=0){
            fprintf(stderr,"Bad pixel at %.5f, %d by %d\n",time,i%f.w,i/f.w);
            std::abort();
        }
    }
}
}
