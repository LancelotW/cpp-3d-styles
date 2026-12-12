#pragma once
#include "strand.h"
#include "courtyard.h"
#include "slipstream.h"
inline void campania(Stage&g){
    capua::coastland(g);
    capua::shoreWorks(g);
    capua::dwellings(g);
    capua::publicGround(g);
    if(g.shot==TERRACE)capua::viewToSea(g);
    if(g.shot==TREE)capua::arbor(g);
    capua::slipstream(g);
}
