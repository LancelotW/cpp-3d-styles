#pragma once
#include "../pass.hpp"
#include "dressing.hpp"
#include "spray.hpp"
#define WATER_READY 1
namespace water {
inline void build(Scene &s){paving.prepare(s); roadMesh(s);}
inline V shade(const Scene &s,const Hit &h){return finish(s,h);}
inline void weather(Scene &s){atmosphere(s);}
}
