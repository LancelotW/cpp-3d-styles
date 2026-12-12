#pragma once
#include "hardware.hpp"
#include "notices.hpp"
#include "utility.hpp"
namespace forest {
inline void furniture(Scene&s){
    float station=s.car[0].station;
    for(const Pole&post:bulbs)if(fabsf(station-post.station)<512.f)streetlight(s,post,station);
    for(int i=int(floorf(station/4))-91;i<=int(floorf(station/4))+93;i++){
        float start=4*i;
        for(int side:{-1,1}){
            if(!hasRail(start+2,side))continue;
            V clip=track(start+2,4.62f*side,.55f);
            if(!s.visible(clip,2.88f))continue;
            guardSpan(s,int(start),side,dist2(clip,s.cam.p)<sq(39));
        }
    }
    signs(s,station);
    utilities(s);
}
} // namespace forest
