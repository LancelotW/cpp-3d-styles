#pragma once
#include "sixgill.h"
#include "hagfish.h"
#include "late.h"
namespace animals {
inline void build(Scene&s){
    if(s.shot==dark::SCENT||s.shot==dark::MOUTH){
        cow::build(s);
        if(s.shot==dark::MOUTH)cow::build(s,1);
    }else if(s.shot==dark::PULSE)sleeve::build(s);
    else if(s.shot>=dark::WINTER)trawl::build(s);
}
inline void surface(const Scene&,const Hit&h,Mat&m,V&n){
    if(m.tag>=cow::HIDE&&m.tag<=cow::VENTRAL)cow::shade(h,m,n);
    else if(m.tag>=sleeve::MANTLE&&m.tag<=sleeve::SAC)sleeve::shade(h,m,n);
    else if(m.tag>=trawl::ARMOUR&&m.tag<=trawl::THROAT)trawl::shade(h,m,n);
    else if(m.tag>=driftwood::SHIELD&&m.tag<=driftwood::INCISOR)driftwood::glassShade(h,m,n);
    else if(m.tag>=310&&m.tag<=319){
        m.tag-=10;driftwood::glassShade(h,m,n);m.tag+=10;
    }
    else if(m.tag>=amphipods::TERGUM&&m.tag<=amphipods::EYESPOT)amphipods::shade(h,m,n);
    else if(m.tag>=ophiura::DISC&&m.tag<=ophiura::GRANULE)ophiura::colour(h,m,n);
    else if(m.tag>=driftwood::CAP&&m.tag<=driftwood::SPOON)driftwood::glaze(h,m,n);
}
}
