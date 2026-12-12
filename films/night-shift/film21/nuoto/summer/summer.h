#pragma once
#include "terrazzo.h"
#include "bagno.h"
#include "limonata.h"
#include "boardwalk.h"
#include "gardens.h"
#include "riviera.h"
#include "marina.h"
namespace summer {
inline void Workshop::drawSet()const{
    tiles();tower();stairs();gallery();bath();lemonade();boardwalk();gardens();porto();coast();
}
inline void draw(const stage::Cue& c){Workshop(c).drawSet();}
}
