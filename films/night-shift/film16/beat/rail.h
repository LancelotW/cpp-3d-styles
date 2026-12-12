#pragma once
#include "study.h"
namespace gazette::beat {
// The sheet-metal cap projects fourteen millimetres out from the tower.
// The heel of the right hand lands well beyond the inner seam. Its four
// long fingers wrap over the edge, with the thumb flat on top.
inline constexpr double lip=span-.014;
inline const V planted{span+.0978,northRise+.0292,-.784};
inline const V handaxis=norm(-X-.091*Y+.107*Z);
inline const V handback=plane(Y+Z*.024,handaxis);
inline double seat(const Officer& o,const Page& p){
    if(p.shot==Hush)return smooth(roofcue::freeHand,roofcue::peel,p.time);
    return action(o.t,109.9,111.47,119.97,121.46);
}
inline double pressed(const Officer& o,const Page& p){
    return smooth(.071,.00135,len(o.hand[1].wrist-planted));
}
// Pressure rounds the edge between vertical and horizontal contact.
// Outside the last few millimetres the geometry is entirely free.
inline V cope(V p){
    if(p.x>span+.385||p.z>-.241||p.x<lip-.002||p.y>northRise+.006)return p;
    double f=smooth(span+.385,span+.369,p.x)*smooth(-.241,-.311,p.z);
    double dx=p.x-lip,dy=p.y-northRise;
    double bias=.000183;
    if(dx<0.&&dy>0.){
       double dd=dx*dx+dy*dy;
       if(dd<bias*bias){
           double k=bias/std::sqrt(max(dd,1.e-15))-1.;
           p.x+=f*dx*k;p.y+=f*dy*k;
       }
    }else if(dx+dy<0.){
        double d=dx+bias;
        p.x-=f*.5*(sqrt(d*d+.0000000016)+d);
    }else{
        double d=dy-bias;
        p.y+=f*.5*(sqrt(d*d+.0000000016)-d);
    }
    return p;
}
}
