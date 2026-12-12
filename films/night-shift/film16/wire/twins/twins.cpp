#include "decks.h"
#include "plaza.h"
#include "officers.h"
namespace wire::twins {
inline void towers(Studio& s,const Tower& t){
    if(!window(s.f,t.o-Y*206.,gridE*31.701,Y*219.,gridN*31.701))return;
    Relief cloud(s,t);
    s.relief=cloud.drawing?&cloud:nullptr;
    if(s.relief){
        cloud.lip();
        s.collecting=true;
        machineryDeck(s,t);
        if(t.northward)renderOfficers(s);
        s.collecting=false;
    }
    deck(s,t);
    machineryDeck(s,t);
    V n=gridE;
    for(int face=0;face<4;face++){
        V lead=perp(n),diagonalN=norm(n+lead);
        Basis frame{t.o+n*hside,lead,Y,n};
        Basis fold{t.o+diagonalN*diagonal,perp(diagonalN),Y,diagonalN};
        int seed=t.seed+face*317;
        flutes(s,t,frame,seed);
        tridents(s,t,frame,seed);
        shim(s,t,frame,-hface,hface,seed,false);
        corner(s,t,fold,seed+19);
        n=lead;
    }
    if(t.northward)renderOfficers(s);
    s.relief=nullptr;
}
}
namespace wire {
void paintTwins(Canvas& c,const Frame& f){
    using namespace twins;
    Studio s(c,f);
    towers(s,Tower(false));
    towers(s,Tower(true));
    square(s);
}
}
