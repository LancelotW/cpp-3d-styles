#pragma once
#include "sun.h"
#include "../milo/together.h"
#include "../milo/duet.h"
#include "../father/pose.h"
namespace water::pool {
// World anchors at emission time. The water keeps moving after the
// moving hand, the lips or the tip of a foot have changed direction.
struct Ports {
    V lips,forward,right,up,chin,ear[2];
    V shoulder[2],elbow[2],palm[2],fingers[2];
#ifdef BELLINI_RECOVERY
    V ankle[2],sole[2];
#endif
    inline void get(const Cue& current,float at,int dad){
        if(dad){
            Cue c=current;
            c.t=c.pose=at;c.shot=at<99.5f?TWO:at<101.5f?FOAM:AIR;
            auto a=father::pose(c);
            lips=a.space(a.mouth);forward=unit(a.space.orient(a.head.z));
            right=unit(a.space.orient(a.head.x));up=unit(a.space.orient(a.head.y));
            chin=a.space(a.chin);
            for(int k=0;k<2;k++){
                const auto& r=a.arms[k];
                shoulder[k]=a.space(r.shoulder);
                palm[k]=a.space(r.centre);elbow[k]=a.space(r.elbow);
                fingers[k]=a.space(r.centre+r.forth*.104f);
#ifdef BELLINI_RECOVERY
                ankle[k]=a.space(a.feet[k].ankle);
                sole[k]=a.space(a.feet[k].boot(0,.011f,.183f));
#endif
                ear[k]=a.space(a.head((k?1.f:-1.f)*.086f,-.034f,-.003f));
            }
        }else{
            auto p=milo::held(at);
            lips=p.head(.0001f,-.062f,.077f);
            forward=p.head.f;up=p.head.u;right=p.head.r;
            chin=p.head(.0001f,-.087f,.056f);
            for(int k=0;k<2;k++){
                shoulder[k]=p.arm[k].root;
                palm[k]=mix(p.arm[k].wrist,p.fingertips(k),.32f);
                elbow[k]=p.arm[k].elbow;fingers[k]=p.fingertips(k);
                ear[k]=p.head((k?1.f:-1.f)*.071f,-.031f,-.012f);
            }
        }
    }
};
} // namespace water::pool
