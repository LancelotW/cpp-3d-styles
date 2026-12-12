#pragma once
#include "../puppet.h"
#include "comb.h"
#include "sarto.h"
#include "touch.h"
#include "polish.h"
#include "terry.h"
#include "costume.h"

namespace father {
inline void Maker::all()const{
    if(f.swim){
        if(f.shot==RUNG||f.shot==KNOCK||f.shot==COMPANY){
            bareLeg(-1);bareLeg(1);return;
        }
        bool full=f.shot!=COURAGE&&f.shot!=AIR;
        if(full){bareLeg(-1);bareLeg(1);}
        torso();
        bareArm(-1);bareArm(1);
        if(f.shot!=FINGERS){visage();hair();}
        return;
    }
    if(f.shot==PATENT2){trousers();return;}
    if(f.shot!=ARITHMETIC)trousers();
    jacket();arm(-1);arm(1);towel();visage();hair();
}
inline void draw(const stage::Cue& c){
    if(bathing(c.shot)){Maker(c).all();return;}
    switch(c.shot){
        case LIDO: case ROSSO: case ORO: case READY: case ARITHMETIC:
        case RUN: case RULES: case GAIT: case BAND: case PATENT2: Maker(c).all();break;
        default:break;
    }
}
} // namespace father
