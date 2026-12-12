#pragma once
#include "mantle.hpp"
#include "drape.hpp"
#include "portrait.hpp"
#include "proboscis.hpp"
namespace giants {
inline void animal(const Pose&g,const Inks&m){
    if(!bounds(-468.,-156.,411.,363.))return;
    tail(g,m);
    leg(g,m,3);leg(g,m,1);
    farPinna(g,m);
    ivoryBlade(g,m,true);
    barrel(g,m);
    if(!g.calf&&bounds(-253.,102.,-25.,187.)){
        // A true undergirth. The thigh can swing in front of the
        // fastening without the end of the strap travelling over it.
        Clip low(Stroke({{-287.,90.},{-12.,90.},{-12.,194.},{-287.,194.}}));
        silk::girth(g,m,0);silk::girth(g,m,1);
    }
    leg(g,m,2);leg(g,m,0);
    Tube{g,m}.draw();
    skull(g,m);
    ivoryBlade(g,m,false);
}
}
