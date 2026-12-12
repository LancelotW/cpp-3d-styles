#pragma once
struct Picture {double duration; double at(double t)const{return t*duration/114.;} double span(double t)const{return t*duration/114.;}};
