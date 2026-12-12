#pragma once
#include <cmath>
struct Picture {
    double duration=72.;
    double at(double t)const{return t*duration/72.;}
    double hit(double t)const{return at(t);}
};
