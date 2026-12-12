#pragma once
#include "audio.hpp"

// First reflections precede the room's diffuse field. The floor reaches
// both ears nearly together. The side walls arrive at different times,
// taking a little of the edge off the bow and the free air at the flute.
inline void stage(Track& direct,const Track& send){
    struct Wall {int left,right;double fromLeft,fromRight,dull;};
    constexpr Wall surfaces[]{
        {241,274,.146,.155,5060.},{399,691,.259,.128,3790.},
        {794,507,.128,.266,4210.},{991,1084,.148,.139,4910.},
        {1424,1187,.142,.174,3110.},{1744,2071,.118,.107,2990.}
    };
    for(auto s:surfaces){
        Low left(s.dull),right(.958*s.dull);
        for(size_t i=0;i<send.size();i++){
            const auto& v=send[i];
            double a=left(.69*v.l+.31*v.r),b=right(.32*v.l+.68*v.r);
            if(i+s.left<direct.size())direct[i+s.left].l+=float(s.fromLeft*a);
            if(i+s.right<direct.size())direct[i+s.right].r+=float(s.fromRight*b);
        }
    }
}
