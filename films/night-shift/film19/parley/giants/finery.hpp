#pragma once
#include "animal.hpp"
#include "royal.hpp"
namespace giants {
inline void body(const Pose&g){
    Place local(g.shoulder,g.scale,0.,g.side<0);
    Inks m(g);
    animal(g,m);
    if(!g.calf){silk::housing(g,m);silk::neck(g,m);silk::reins(g,m);silk::cap(g,m);}
    ear(g,m);
}
inline void furniture(const Pose&g){
    if(g.calf||!visible(g.seat,368.*g.scale))return;
    P dx=g.vectorToWorld(vec(g.angle)),dy=g.vectorToWorld(vec(g.angle).perp());
    Inks m(g);
    {
        Place frame(g.seat,dx,dy);
        silk::pad(g,m);
    }
    {
        Place local(g.shoulder,g.scale,0.,g.side<0);
        if(bounds(-312.,-85.,24.,203.)){
            silk::Cover h{g,m};
            auto hem=moved(h.hem(143.),[&](P p){return g.back(p);});
            {
                Stroke high=hem;
                high.L({34.,-92.}).L({-338.,-91.});
                Clip trim(high);
                silk::girth(g,m,0);silk::girth(g,m,1);
            }
            pen(hem,0x49211b,2.019);
            pen(hem,silk::stemgold,1.23);
            Place back({0.,0.},1.,g.pitch);
            h.fringe();
        }
    }
    Place frame(g.seat,dx,dy);
    silk::upright(g,m);
    silk::platform(g,m);
}
inline void railings(const Pose&g){
    if(g.calf)return;
    P dx=vec(g.angle);
    Place b(g.seat,g.vectorToWorld(dx),g.vectorToWorld(dx.perp()));
    silk::guard(g,Inks(g));
}
}
