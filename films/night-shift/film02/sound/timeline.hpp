#pragma once
#include <cmath>
struct Picture {
    double duration=78.;
    double at(double seconds)const{return seconds*duration/78.;}
    // Machine and leaf artists confirmed nearest-frame sampling at 24 fps.
    double hit(double seconds)const{return at(std::llround(seconds*24.)/24.);}
    double dot()const{return at(76.70);}
};
