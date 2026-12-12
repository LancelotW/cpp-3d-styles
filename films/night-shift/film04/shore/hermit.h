#pragma once
#include "hermit_abdomen.h"
#include "hermit_face.h"
#include "hermit_legs.h"
#include "hermit_claw.h"

namespace coenobita {
inline void Animal::draw(){
    if(cap && out<.0002f&&eyes<.0002f&&feel<.0002f&&legs<.0002f)return;
    trunk();
    for(int j:{-1,1}){
        walkLeg(j,1);
        walkLeg(j,0);
        chela(j);
        ocular(j);
        antenna(j);
    }
    eat();
}
}
inline void hermit(Stage&g,const CrabPose&c) {
    if(!c.visible||!g.visible(c.p+(Y*.24f+c.f()*.117f)*c.D,.866f*c.D))return;
    coenobita::Animal(g,c).draw();
}
