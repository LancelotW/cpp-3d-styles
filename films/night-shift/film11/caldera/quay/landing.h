#pragma once
#include "carry.h"
#include "flight.h"
#include "drift.h"
#include <charconv>
static void atLanding(int frame,int width,int height){
    float s=57.f+frame/24.f,t=frame/191.f,run=frame/24.f;
    Timer timer;
    Stage g(camera(RUN,width,height,s,t),s,RUN,t,1190000);
    Weather weather(g);
    timer.mark("atmosphere");
    campania(g);
    timer.mark("town");
    auto p=quay::family(run);
    quay::pier(g,p,run);
    quay::shore(g,run);
    quay::Catch moving(g,p);
    timer.mark("people");
    seaGeometry(g);
    timer.mark("boats");
    if(getenv("SKYTIME")||getenv("BAY_CPU"))fprintf(stderr,"%.3fs %zu faces %zu lamps  ",s,g.faces.size(),g.lights.size());
    size_t staticCount=g.faces.size();
    if(!moving.empty())quay::pairOnSet(g,p,run);
    for(const auto& bird:avis::flightplan(g))bird.pose(g,g.s);
    baylight::Summer light(g,weather);
    g.faces.resize(staticCount);
    baylight::summer=&light;
    timer.mark("maps");
    int aa=2;if(auto a=getenv("BAY_AA"))aa=std::clamp(atoi(a),1,3);
    widescreen::Plate plate(g,weather);
    plate.resolve(aa);timer.mark("surface");
    vector<FilmTri>().swap(g.faces);
    moving.expose(plate.f,g,weather,aa);timer.mark("catch");
    seaLayer(plate.f,g,weather);moving.afterSea(plate.f);timer.mark("sea");
    capua::Airborne air(plate.f,g,weather);
    air.ember();air.haze();timer.mark("smoke");
    weather.composite(plate.f);timer.mark("weather");
    plate.blend();
    littoral::liftShutter(plate.f,g);
    air.shimmer();air.spindrift();air.particles();
    avis::air(plate.f,g,weather);timer.mark("life");
    quay::Leeward(plate.f,g,weather).apply();timer.mark("gust");
    baylight::summer=nullptr;
    moving.print(plate);
    if(getenv("SKYTIME")||getenv("BAY_CPU"))fputc('\n',stderr);
}
