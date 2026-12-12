#pragma once
#include "regard.h"
#include "silver.h"
#include "gesture.h"
#include "tails.h"
namespace maestro {
inline void Maker::drawAll()const {
    trousers();coat();arm(1);arm(-1);wand();
    visage();mane();
}
inline void draw(float t){Maker(t).drawAll();}
}
