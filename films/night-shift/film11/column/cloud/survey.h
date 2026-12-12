#pragma once
#include "cloud.h"
#include <cstring>
// The camera head can report survey marks on stderr during a proof. No
// additional exposure is needed to check the optical depth or its timing.
namespace vesuvio {
inline bool finiteFloat(float x){
    U bits;std::memcpy(&bits,&x,sizeof bits);
    return (bits&0x7f800000u)!=0x7f800000u;
}
inline void survey(const Weather& w){
    if(!getenv("COLUMN_SURVEY")||!w.ash.w)return;
    size_t count=0,tests=0,bad=0;
    double mean=0;
    for(const auto& d:w.ash.plate){
        if(!finiteFloat(d.amount)||d.amount<0.f||d.amount>1.00001f)bad++;
        if(!d.amount)continue;
        mean+=d.amount;count++;
        if(!finiteFloat(d.light.x)||!finiteFloat(d.light.y)||!finiteFloat(d.light.z)||
           !finiteFloat(d.start)||!finiteFloat(d.quarter)||!finiteFloat(d.half)||!finiteFloat(d.end)||
           d.start<-.001f||d.quarter+.0001f<d.start||d.half+.0001f<d.quarter||d.end+.0001f<d.half)bad++;
        if(count%83!=0)continue;
        float last=0;
        for(int i=0;i<17;i++){
            auto x=d.at(mix(d.start,d.end,i/16.f));
            if(!finiteFloat(x.amount)||x.amount>1.00001f||x.amount+.00001f<last)bad++;
            last=x.amount;tests++;
        }
    }
    auto through=[&](V p){
        V q=w.cam.project(p);
        if(q.z<=0||q.x<0||q.x>=w.cam.w||q.y<0||q.y>=w.cam.h)return -1.f;
        float range=len(p-w.cam.p);
        return w.ash.over(q.x,q.y,range,1.f).y-w.ash.over(q.x,q.y,range,0.f).y;
    };
    fprintf(stderr,"optics %.4f occupied %zu paths %zu invalid %zu mean %.4f ",
            w.time,count,tests,bad,mean/w.ash.plate.size());
    if(w.shot==TREE){
        float t=through(w.cam.p+w.sun*24000.f);
        fprintf(stderr,"sun %.3f bolt %.3f %.3f %.3f ",t,
            through(V(112,4808,6017)),through(V(572,4375,5622)),through(V(882,4161,6090)));
        if(w.flash>.37f){
            for(V k:{V(112,4808,6017),V(378,4609,5647),V(572,4375,5622),
                     V(687,4314,5914),V(882,4161,6090),V(968,4024,6426)}){
                V q0=w.cam.project(k);
                int i=std::clamp(int(q0.x*w.ash.sx),0,w.ash.w-1);
                int j=std::clamp(int(q0.y*w.ash.sy),0,w.ash.h-1);
                const auto& d=w.ash.plate[j*w.ash.w+i];
                float r=1.f/len(k-w.cam.p);
                fprintf(stderr," [%.3f %.3f %.3f]",r*d.start,r*d.half,r*d.end);
            }
        }
    }else if(w.shot==SURGE){
        fprintf(stderr,"arcade %.3f %.3f %.3f gulf %.3f ",
            through(V(-51,5,12)),through(V(0,5,12)),through(V(51,5,12)),through(V(0,.4f,-43)));
    }
    if(bad)std::abort();
}
}
