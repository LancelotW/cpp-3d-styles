#pragma once
#include "bristle.hpp"
#include "hand.hpp"
#include "lands.hpp"
#include "shutter.hpp"
#include "sitter.hpp"
#include "near.hpp"
namespace oils {
struct ActionPlate {
    Panel pt;
    double key=-1,settle=-100,bounce=-1,offer=-1,guard=-1;
    template<typename Draw>void project(CGContextRef cg,Box b,const Hand& h,double scale,double strength,Draw draw){
        CGRect view=CGContextGetClipBoundingBox(cg);
        if(!CGRectIntersectsRect(view,b))return;
        if(!pt.image||key!=h.open||settle!=h.spring||bounce!=h.weight||offer!=h.offer||guard!=h.guard){
            pt.clear();Board pic(b,scale);
            Pen p(pic.cg,b);h.turn(p);draw(p,h);
            pic.scumble(.36,strength,3);
            pt.adopt(pic);key=h.open;settle=h.spring;bounce=h.weight;offer=h.offer;guard=h.guard;
        }
        pt.draw(cg);
    }
};
inline void paint(CGContextRef cg,double open,double globalTime,double centreX=1000){
    CGContextSaveGState(cg);
    static Passage lands;
    lands.show(cg,globalTime,centreX);
    if(globalTime>14.5&&globalTime<=18.)
        travel(cg,11.8*step(14.51,15.03,globalTime));
    static Sitter sitter;
    sitter.seated(cg);
    sitter.resting(cg,globalTime);
    sitter.look(cg,globalTime);
    static ActionPlate hand;
    hand.project(cg,{572,668,489,370},Hand(open,globalTime),3.5,.99,[](const Pen& p,const Hand& h){h.palm(p);bracelet(p);});
    sitter.lace(cg);
    CGContextRestoreGState(cg);
}
inline void fingers(CGContextRef cg,double open,double globalTime){
    static ActionPlate grip;
    grip.project(cg,{804,757,242,285},Hand(open,globalTime),3.5,.85,[](const Pen& p,const Hand& h){h.front(p);});
}
} // namespace oils
