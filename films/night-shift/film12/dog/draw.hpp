#pragma once
#include "media.hpp"
namespace dog {
inline std::vector<Plate> plates(const Pose&p,Style style){
    atelier::Painter brush(p,style);
    brush.ink();return std::move(brush.stack);
}
inline void lip(CGContextRef cg,const Pose&p,Style style){
    if(p.rig.carry<1e-5||style==Style::Shadow)return;
    atelier::Painter brush(p,style);brush.lips();paint(cg,brush.stack);
}
inline void paint(CGContextRef cg,const Pose&p,Style style){paint(cg,plates(p,style),style==Style::Shadow);}
}
