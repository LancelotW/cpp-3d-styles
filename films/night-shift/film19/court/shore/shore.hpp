#pragma once
#include "country.hpp"
#include "lily.hpp"
#include "ghat.hpp"
#include "gates.hpp"
#include "separation.hpp"
#include "swifts.hpp"
#include "eddy.hpp"
#include "shallows.hpp"

namespace shore {
inline void back(const View&v){
    if(v.calf)wild::basin(v);
    else country(v);
}
inline void edge(const View&v){
    if(v.calf){
        wild::Bank{v}.draw();
        wild::leafGlass(v);
        lotus::nursery(v,false);
        return;
    }
    // The projection can be entirely over the water and still see the
    // tips of an overhanging branch. Cull those by their full silhouettes.
    banks::shores(v);
    ghat::terraces(v);
    courtArt::gates(v,false);
    silverAir(v);
    lotus::waterGarden(v);
    swifts::pass(v);
}
inline void front(const View&v){
    if(v.shot==Shot::tremor)lily(v);
    else if(v.calf)lotus::nursery(v,true);
    else {courtArt::gates(v,true);meadow::edgeGarden(v);}
}
}
