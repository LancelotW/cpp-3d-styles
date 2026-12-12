#pragma once
#include "../api.h"
namespace wire::gull {
    // Port eye (−1) towards our lens, starboard (+1) towards the wire
    // at the close meeting. The origin of birdAt is between the wings.
    V eyeAt(double t, int side = +1);
}
