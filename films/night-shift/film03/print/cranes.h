#pragma once
#include "crane_cut.h"
#include "crane_reed.h"
#include "crane_wing.h"
#include "crane_mantle.h"
namespace cranes {
inline void paint(CGContextRef c,const char* s,double f,int b) {
    using namespace relief;
    if (is(s,"A")||(b&&(is(s,"B")||is(s,"alone")))) return;
    auto p=pose(s,f,b);
    push(c);shift(c,p.body.x,p.body.y);scale(c,p.size*p.dir,p.size);CGContextRotateCTM(c,p.angle);
    if(p.wingOpen>.06)Wing(p,1).paint(c);
    legs(c,p);rectrices(c,p);breast(c,p);flank(c,p);
    const bool nearTurn=p.look<0 && p.wingOpen>.16;
    if(!nearTurn)throat(c,p);
    if(p.wingOpen>.06)Wing(p,0).paint(c);
    if(nearTurn)throat(c,p);
    shoulder(c,p);folded(c,p);face(c,p);pop(c);
    if(!b&&is(s,"invitation"))reed(c,f);
    if(!b&&is(s,"dance")&&f<20)reed(c,192+f);
}
}
