#include "gazette.h"
#include "../wire/performer/slipper.h"
#include "../wire/performer/copper.h"
#include "../wire/gull/route.hpp"
namespace wire {
Load balance(double t){return artist::Beat(t).load();}
V birdAt(double t){return gull::shoulder(t);}
}
namespace gazette {
void dancer(Film& film,Canvas& c,const Page& page){
    auto& f=page.f;
    if(!c.visible(cable(f.load.x,f)+Y*.84,4.66))return;
    artist::Actor petit(f);
    artist::Brush b(c,petit);
    film.layer=Black;
    for(int leg=0;leg<2;++leg)artist::Leather(b,leg).draw();
    for(int leg=0;leg<2;++leg)artist::Trouser(b,leg).draw();
    artist::Rod(b).draw();artist::Jersey(b).draw();
    for(int hand=0;hand<2;++hand)artist::Palm(b,hand).draw();
    if(c.visible(petit.ear,.21)){
        artist::Likeness(b).face();
        film.layer=Red;
        artist::Copper(b).draw();
    }
}
}
