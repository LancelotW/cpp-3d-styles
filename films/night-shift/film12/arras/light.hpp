#pragma once
#include "field.hpp"
#include "linen.hpp"
namespace arras {
// A low light skims over the needlework. Only a strand carries a height.
// The shadows in the linen between strands are taken from that height,
// including the dark bevel where one length of wool covers another.
inline void light(Frame& f,const Movement& m){
    float s=m.lens.scale();
    int nw=max(1,int(s*.91f+.5f)),far=max(1,int(s*2.4f+.5f)),ray=max(2,int(s*4.43f+.5f));
    float inv=1/max(.37f,s);
    int W=f.W,H=f.H;
    for(int y=ray;y<H-ray;y++){
        auto p=f.pix.data()+size_t(y)*W+ray;
        for(int x=ray;x<W-ray;x++,p++){
            float h=p->w;
            float o=p[-W*nw].w+.65f*p[-nw].w,r=p[W*nw].w+.65f*p[nw].w;
            float u=p[-W*far-nw].w,z=p[-W*ray-far].w;
            if(h+u+z+o+r<.13f)continue;
            float shadow=max(0.f,(o/1.65f-h)*inv-.22f)*.024f+
                      max(0.f,(u-h)*inv-.78f)*.035f+max(0.f,(z-h)*inv-1.36f)*.021f;
            float relief=std::clamp((r-o)*inv*.024f,-.135f,.175f)*clamp(h*inv*.43f);
            C x0=*p;
            x0+=(x0+C{39,37,32,0})*relief-x0*min(.257f,shadow);
            x0.w=h;*p=x0;
        }
    }
}
}
