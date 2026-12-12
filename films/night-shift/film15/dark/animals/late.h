#pragma once
#include "shedding.h"
#include "chamber.h"
#include "swarms.h"
#include "lees.h"
#include "grotto.h"
#include "rafts.h"
#include "procession.h"
#include "ophiura.h"
namespace animals::trawl {
inline void build(Scene&s){
    Cast cast(s);
    routes(cast);
    if(s.shot==dark::WINTER){
        auto eels=shedding(s,cast);
        amphipods::feast(s,cast,eels);
    }
    cast.show();
    driftwood::livingGlass(s);
    driftwood::young(s);
    driftwood::parade(s);
    ophiura::bottom(s);
    amphipods::pick(s);
}
}
