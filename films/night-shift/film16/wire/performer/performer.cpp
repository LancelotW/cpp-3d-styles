#include "footsteps.hpp"

namespace wire {
Load balance(double t){ return artist::Beat(t).load(); }
}

#ifndef HAVE_FEET
#include "slipper.h"
#include "copper.h"
namespace wire {
void paintPerformer(Canvas& c,const Frame& f) {
   artist::Actor petit(f);
   artist::Brush brush(c,petit);
   for(int leg=0;leg<2;leg++)artist::Leather(brush,leg).draw();
   for(int leg=0;leg<2;leg++)artist::Trouser(brush,leg).draw();
   artist::Rod(brush).draw();
   artist::Jersey(brush).draw();
   for(int hand=0;hand<2;++hand)artist::Palm(brush,hand).draw();
   artist::portrait(brush);
}
}
#endif
