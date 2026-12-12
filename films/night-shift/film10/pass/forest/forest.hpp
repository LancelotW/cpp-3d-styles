#pragma once
#include "../pass.hpp"
#include "noise.hpp"
#include "needles.hpp"
#include "basin.hpp"
#include "relief.hpp"
#include "surface.hpp"
#include "safety.hpp"
#include "grove.hpp"

namespace forest {
inline void build(Scene& s){
    town(s);
    basin::build(s);
    furniture(s);
    land(s);
}
} // namespace forest
#define FOREST_READY 1
