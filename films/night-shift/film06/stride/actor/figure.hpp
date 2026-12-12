#pragma once
#include "legs.hpp"
#include "singlet.hpp"
#include "muscle.hpp"
namespace actor { namespace stencil {
inline void arm(const Block&w,int i){
    C c=w.c;auto&p=w.p;
    align(c,p.hip,p.lean);Gesture r(w,i);
    if(!w.mono()&&!i){
        save(c);jerseyOutline(w);CGContextClip(c);
        move(c,{-6.2,10.7});
        // A single cast shadow includes the digits when they pass over
        // the folds of the number. Apply transparency to the pull as a whole.
        CGContextSetAlpha(c,.46);CGContextBeginTransparencyLayer(c,nullptr);
        Block flat(c,p,1);Gesture shadow(flat,i);
        ink(c,w.night);shadow.outline();fill(c);Hand(shadow).draw();
        CGContextEndTransparencyLayer(c);end(c);
    }
    r.outline();w.strike(r.skin);
    if(!w.mono()){
        save(c);r.outline();CGContextClip(c);
        r.reflected();r.biceps();r.shoulderPlate();r.radius();end(c);r.insertion();
    }
    Hand(r).draw();
    end(c);
}
} }
