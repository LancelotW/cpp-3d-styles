#pragma once
#include "figure.hpp"
namespace actor {
// sample(shot, seconds) takes local time. Pose::x is the distance travelled
// within that shot, in metres. All point fields are relative to that x and
// to ground level. The right leg, nearest the lens, has index zero.
//
// The camera supplies a y-down context in metres, translated to (x, ground).
// Style 0 is late sun. Style 1 preserves the current fill for the shadow and
// the six running impressions. Styles 2 to 5 are noon, passage, dusk and climb.
// The uninjured runner in the opening shot has his own stride and gestures.
// See footfalls.csv for first contact and release in absolute film seconds.
inline void paint(CGContextRef c,const Pose&p,int style=0){
    using namespace stencil;
    save(c);CGContextScaleCTM(c,.001,.001);
    Block w(c,p,style);
    arm(w,1);leg(w,1);trunks(w,1);seat(w);
    leg(w,0);trunks(w,0);body(w);arm(w,0);
    end(c);
}
}
