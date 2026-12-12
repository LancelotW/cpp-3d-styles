#pragma once
#include <cmath>
struct Picture {
    double duration=112.;
    double at(double t)const{return t*duration/112.;}
    double hit(double t)const{return at(std::round(t*24.)/24.);}
    double local(double shot,int frame)const{return at(shot+frame/24.);}
};
