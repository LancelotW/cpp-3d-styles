#pragma once
#include "../shore/stage.h"
#define block originalBlock
#include "../shore/block.h"
#undef block
#include "../shore/spiral.h"
namespace tenants {
namespace cue=queuework;
using queuework::pulse;
using queuework::flat;
using queuework::angle;
using queuework::degree;
using queuework::size;
using queuework::body;
using queuework::join;
using queuework::release;
using queuework::grasp;
using queuework::thud;
using queuework::finish;
using queuework::start;
using queuework::reach;
using queuework::pull;
using queuework::sinearch;
using queuework::lipAt;
inline V across(float a){return {cosf(a),0,sinf(a)};}
inline V bed(V p){p.y=ground(p.x,p.z);return p;}
inline float bearing(V d){return atan2f(d.x,-d.z);}
inline float yawTo(V a,V b){return bearing(b-a);}
}
