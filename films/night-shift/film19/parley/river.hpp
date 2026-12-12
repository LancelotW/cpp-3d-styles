#pragma once
#include "glass.hpp"
namespace current {
inline void river(const View&v,const Pair&pair){
    wash(v);auto wakes=records(v,pair);
    reflect(v,pair,wakes);
    whispers(v);
}
}
