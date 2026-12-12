// Read the actual collision-checked crossing. Only road contacts are
// audible. Project the lightest animals through the same microphone model
// as the two leads, without instantiating a renderer or a second rig.
#include "footfalls.hpp"
#include <cmath>
#include <string>
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <utility>
#include <cstring>
#include <limits>
#include <cassert>
#include <memory>
namespace wetsteps {
#include "../pass/pond/procession.hpp"
#include "../intercept/crossing.hpp"
Cast crossing(){
    using namespace pond::procession;
    Cast result;
    result.inFocus=choice::lastTraveller;
    const auto& all=flock().all;
    Part first=choice::departure(),second=choice::approach();
    for(int id=0;id<=int(all.size());id++){
        const Part& p=id==0?first:id==1?second:all[id-1];
        if(id>1&&!choice::inCohort(p,id))continue;
        if(id==choice::lastTraveller){
            auto q=pathPosition(p,90.18f);
            result.finalX=q.x;result.finalZ=q.z;
        }
        for(int j=0;j<p.count;j++){
            auto beat=p.action[j];
            if(beat.steps)continue;
            for(int lift:{0,1}){
                if(lift&&id>1&&id!=choice::lastTraveller)continue;
                float t=beat.start+(lift?0.f:beat.duration);
                if(t<69||t>91.996f||(t<74&&id>1))continue;
                auto q=pathPosition(p,t);
                if(fabsf(q.x)>4.45f||q.z>20)continue;
                // Thin the background by distance, retaining actual
                // forefoot contacts and both phases for the two leads.
                float near=(q.z<12.8f&&q.z>6.3f&&q.x>1.86f&&t>82)?1.f:.11f;
                if(id>1&&id!=choice::lastTraveller&&rnd(p.seed+4231u*j+1142)>near)continue;
                float weight=id<2?1.f:id==choice::lastTraveller?.97f:.46f;
                result.contacts.push_back({t+4,q.x,q.z,p.scale*weight,id,j,lift!=0});
            }
        }
    }
    return result;
}
}
