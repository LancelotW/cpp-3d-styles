#pragma once
#include <array>
#include <utility>
#include "../blackout/flight/performance.h"

// Picture-locked absolute 24 fps cues. Duration may be proportionally retimed;
// instrument pitch, resonant decays and impact speeds remain unscaled.
struct Picture {
    double duration=91.;
    double at(double seconds) const {return seconds*duration/91.;}
    double edit(double seconds) const {return seconds*91./duration;}
    double frame(int f) const {return at(f/24.);}
    double local(double shot,int f) const {return at(shot+f/24.);}
    double blackout() const{return at(10.75);}
    double switchDown() const{return local(12,21);}
    double switchUp() const{return local(12,41);}
    double engineCatch() const{return local(21,50);}
    double truckLights() const{return local(21,70);}
    double micGrip() const{return local(49,32);}
    double micFree() const{return local(49,48);}
    double keyDown() const{return local(49,80);}
    double keyUp() const{return local(49,106);}
    double lampsOff() const{return local(49,86);}
    double firstLamp() const{return local(54,26);}
    double lastLamp() const{return local(54,116);}
    double touchdown() const{return local(68,Rescue::mains);}
    double noseDown() const{return local(68,Rescue::nose);}
    double planeFlash(int i)const{return local(76,Rescue::thanks(i));}
    double truckFlash(int i)const{return local(82,i?61:36);}
};
