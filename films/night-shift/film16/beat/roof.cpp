#include "gazette.h"
#include "../wire/twins/decks.h"
#include "../wire/twins/plaza.h"
#include "shade.h"
namespace gazette {
namespace {
using namespace wire::twins;
void men(Film& film,const Studio& s,const Page& page){
    if(s.f.t<82.)return;
    for(int who=0;who<3;++who){
        if(who>1&&page.shot!=Hush&&page.shot!=Air&&page.shot!=Reach&&page.shot!=Return)continue;
        Officer o=cast(s.f,page,who);
        if(s.collecting){
            if(page.series())coverOfficer(*s.relief,o);
            else beat::silhouette(*s.relief,beat::Litho(s,o,page,who));
            continue;
        }
        if(!s.seen(o.hip,1.286))continue;
        film.layer=Uniform;
        beat::player(s,o,page,who);
    }
    film.layer=Towers;
}
void one(Film& film,Studio& s,const Tower& t,const Page& page){
    if(!window(s.f,t.o-Y*206.,gridE*31.701,Y*219.,gridN*31.701))return;
    Relief cloud(s,t);
    s.relief=cloud.drawing?&cloud:nullptr;
    if(s.relief){
        cloud.lip();s.collecting=true;
        machineryDeck(s,t);
        if(t.northward)men(film,s,page);
        s.collecting=false;
    }
    deck(s,t);machineryDeck(s,t);
    V n=gridE;
    for(int face=0;face<4;++face){
        V lead=perp(n),d=norm(n+lead);
        Basis wall{t.o+n*hside,lead,Y,n};
        Basis fold{t.o+d*diagonal,perp(d),Y,d};
        int seed=t.seed+face*317;
        flutes(s,t,wall,seed);tridents(s,t,wall,seed);
        shim(s,t,wall,-hface,hface,seed,false);corner(s,t,fold,seed+19);
        n=lead;
    }
    if(t.northward)men(film,s,page);
    s.relief=nullptr;
}
}
void towers(Film& film,Canvas& c,const Page& page){
    if(page.shot==Bow)return;
    Frame background=page.f;
    if(page.series())background.t=126.99+(page.time-39.)*.421;
    wire::twins::Studio s(c,background);
    film.layer=Towers;
    one(film,s,wire::twins::Tower(false),page);
    one(film,s,wire::twins::Tower(true),page);
    film.layer=Town;
    wire::twins::square(s);
}
}
