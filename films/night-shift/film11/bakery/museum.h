#pragma once
#include "laminate.h"
namespace pompeii {
inline void glass(Image&b,const Lens&c,const Beat&a){
    if(a.shot==CASE||a.shot==RELIC){
        Atrium atr{float(a.t),a.shot==RELIC};
        if(a.shot==CASE){laminate(b,c,a,atr);return;}
        float s=.049f+.431f*a.cam.aperture;
        for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++){
            float stop=b.z[k]>0?1.f/b.z[k]:999.f;
            b.l[k]=atr.through(b.l[k],c.eye,c.ray(i,j),stop,s);
        }
    }else if(a.shot==COAL){
        float pulse=fall(a.t-90,.073f);
        if(pulse<.003f)return;
        V pt=c.project(c.view(a.cam.aim));
        for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++){
            float u=(i-pt.x)/b.w,v=(j-pt.y)/b.w;
            float stripe=fall(u+.37f*v-2.394f*(float(a.t)-90),.036f)*fall(v,.184f);
            b.l[k]+=V(.093f,.126f,.149f)*(pulse*stripe*.168f);
        }
    }
}
}
