#pragma once
#include "cap.h"
#include "soles.h"

namespace milo {
inline void Maker::draw()const{
    if(c.shot==stage::COMPANY||c.shot==stage::KNOCK){leg(0);leg(1);return;}
    torso();arm(0);arm(1);
    if(c.shot!=stage::MILO&&c.shot!=stage::SALT&&c.shot!=stage::WITHDRAW&&c.shot!=stage::GIGGLES){leg(0);leg(1);}
    head();
}
// Accept a fully posed sister from the last embrace.
inline void draw(const stage::Cue&c,const Pose&p){Maker(c,p).draw();}
inline void draw(const stage::Cue&c){
    using namespace stage;
    switch(c.shot){
        case LIDO: case SWAN: case DEEP: case ROSSO: case PIKE: case ORO:
        case CLIMB: case WALK: case TOES: case MILO: case REVERSE: case WITHDRAW:
        case SALT: case COMPANY: case COSTUME: case GIGGLES: case COURAGE: case KNOCK:
        case EXCHANGE: case FINGERS: case COUNT: case TANDEM: case TWO: case FOAM:
        case AIR: case MATCH: case TUCK: case FAMILY:
            Maker(c).draw();break;
        default: break;
    }
}
} // namespace milo
