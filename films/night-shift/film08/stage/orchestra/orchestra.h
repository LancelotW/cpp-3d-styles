#pragma once
#include "percussion.h"
#include "folios.h"
namespace orchestra {
inline void draw(float t){
    using namespace shop;
    for(int i=0;i<nPlayers;++i) {
        Member a(i);
        Beat pulse=performance(a,t);
        if(a.job>=Harp) {
            float emphasis=a.job==Harp?.34f:.13f;
            pulse.shoulder*=emphasis; pulse.tip*=emphasis;
            pulse.head*=.52f; pulse.drift*=emphasis; pulse.lean*=emphasis;
        }
        Player p=seatActor(a,pulse);
        musicStand(a);chair(a);legs(a,p);jacket(a,pulse,p);head(a,pulse,p);
        if(a.job<=Bass) {
            Fiddle q=rigStrings(a,p,pulse);
            fiddle(a,q,pulse);fiddleHands(a,p,q,pulse);
        } else if(a.job<=Tuba) {
            winds(a,p,pulse);
        } else {
            gallery(a,p,pulse);
        }
    }
}
}
