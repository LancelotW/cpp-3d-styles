#pragma once
#include "../camera.h"

namespace blue {
// In the side view the top of the sea is out of frame. Follow shafts
// through a broad break in the cloud deck. The footprint is in metres on
// the surface, with its field carried down the refracted solar direction.
struct Clearing {
    Mask incident;
    float sx=0,sz=0;
    void expose(const Stage& g,V sun){
        if(g.shot!=WEIGHT)return;
        incident=Mask(385,285);
        sx=sun.x/sun.y;sz=sun.z/sun.y;
        float t=g.s-begins[WEIGHT];
        for(int j=0;j<incident.h;j++)for(int i=0;i<incident.w;i++){
            float x=(i-192)*.171f+1.19f-.238f*t;
            float y=(j-142)*.171f+.077f*t;
            float cusp=fb(.139f*x,.095f*y,2379);
            float crosswind=fb(.417f*x,.142f*y+.0137f*x,3171);
            float u=x+.089f*y+.349f*sinf(.361f*y+.41f*x)+1.26f*(cusp-.5f);
            float broad=gaussian(u/6.73f);
            float opening=gaussian((u-.917f)/2.681f)+.647f*gaussian((u+4.761f)/1.574f);
            float slit=gaussian((u+.461f)/.573f)+.616f*gaussian((u-2.418f)/.913f);
            float broken=ss(.273f,.687f,crosswind);
            incident(i,j)=.447f+.313f*broad+.162f*cusp+
                           (.443f+.634f*broken)*opening+.711f*slit;
        }
    }
    float sunlight(V p)const{
        if(!incident.w)return 1;
        float x=p.x-sx*p.y+20.39f,z=p.z-sz*p.y+4.617f;
        return incident.sample(x*(1/.171f)+192.f,z*(1/.171f)+142.f);
    }
};
}
