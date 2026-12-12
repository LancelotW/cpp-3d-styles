#pragma once
#include "ensemble.h"

namespace crowd {

// Seat boundaries are integer, centres half-integer. The physical row and
// uncut film clock keep identity, eyelines and gestures across all cameras.
template<class Project>
inline void drawRow(CGContextRef context,const Project& project,const std::string& scene,
                    double seconds,int row,int minSeat,int maxSeat) {
    gallery::renderRow(context,project,gallery::shot(scene),seconds,row,minSeat,maxSeat);
}

} // namespace crowd
