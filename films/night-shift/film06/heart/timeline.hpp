#pragma once
#include <cmath>
struct Picture {
    double duration=96.;
    double at(double t)const{return t*duration/96.;}
    double hit(double t)const{return at(t);}
};
