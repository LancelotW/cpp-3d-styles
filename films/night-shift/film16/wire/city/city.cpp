#include "map.h"
#include "light.h"
#include "river.h"
#include "roofs.h"
#include "avenue.h"
#include "vessels.h"
#include "wharf.h"
#include "Jersey.h"
#include "basin.h"
#include "reaches.h"
#include "sand.h"
#include "viaduct.h"
#include "worksite.h"
#include "west.h"
#include "people.h"
#include "isles.h"
#include "battery.h"
namespace wire {
void paintCity(Canvas& p,const Frame& frame){
    using namespace town;
    Timing clock;
    Brush s(p,frame);
    s.light.prepare(s.map);
    clock.check("shadow");
    buildings(s);gilbert::paint(s);clock.check("building");
    ground(s);clock.check("land");
    paving(s);crossings(s);traffic(s);clock.check("streets");
    sound(s);clock.check("water");
    haulTracks(s);dunes(s);seawall(s);clock.check("tips");
    viaduct(s);clock.check("viaduct");
    sidewalks(s);clock.check("walkers");
    tipSite(s);clock.check("site");
    inland(s);outer::reaches(s);clock.check("jersey");
    piers(s);yard::industry(s);clock.check("piers");
    islands(s);clock.check("isles");
    battery(s);clock.check("park");
    riverTraffic(s);clock.check("ships");
}
}
