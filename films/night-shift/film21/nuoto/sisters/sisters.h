#pragma once
#include "terry.h"

namespace sisters {
inline void draw(const stage::Cue& c){
    if(c.shot!=stage::SENTINELS&&c.shot!=stage::MATCH&&c.shot!=stage::TUCK&&c.shot!=stage::FAMILY)return;
    for(int j=0;j<(c.shot==stage::TUCK?1:2);j++){
        Terry player(c,j);
        milo::Maker girl(c,player.p);
        bool close=c.shot==stage::TUCK;
        // Hold the mesh resolution through each exposure of a shot.
        // In the two-shot each pupil is at most a few pixels across.
        girl.face.quality=close?4:2;
        girl.hand.quality=close?4:2;
        girl.limb.quality=close?3:2;
        girl.feet.quality=close?0:1;
        if(close){
            // Nothing below the girl's waist enters the tight overarm shot.
            girl.torso();girl.arm(0);girl.arm(1);girl.head();
        }else girl.draw();
        player.drawSheet();
    }
}
} // namespace sisters
