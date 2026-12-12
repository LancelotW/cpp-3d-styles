#pragma once
#include "../api.hpp"

namespace shore {
using namespace ford;
// The tip of the spent flower stem. The little fly in the director's
// drawing keeps six feet against this same continuously moving line.
inline P perch(double t){
    double tremble=step(2.12,4.88,t)*sin(22.55*t)*.0094;
    double lift=std::max(0.,t-5.25);
    double spring=.117*sin(16.4*lift)*exp(-3.37*lift);
    return {.092*sin(1.73*t+.61)+.039*sin(3.27*t)+spring*.34,
            75.+.057*sin(2.01*t-.26)+.041*sin(.74*t+2.83)+tremble-spring};
}
inline double perchAngle(double t){
    double lift=std::max(0.,t-5.25);
    return -.28+.0096*sin(1.72*t+.42)+.0031*sin(3.37*t)-.0268*sin(16.4*lift)*exp(-3.37*lift);
}
}
