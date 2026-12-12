#pragma once
#include "shoreline.h"
namespace tenants {
inline void picture(coast::MovingShot shot,int w,int h){
    Timer watch;
    float t=shot.seconds;
    Blocking b=block(t);
    Camera cam=shot.lens(w,h,b);
    Stage g(cam,t);coast::StageFloor floor;
    prepare(g,floor,b);
    watch.mark("bed");
    coast::Exposure shutter(cam);
    shutter.registerPart(g.faces.size(),0);
    for(auto&c:b.crabs)if(c.visible){
        hermit(g,c);shutter.registerPart(g.faces.size(),c.id+1);
    }
    for(auto&sh:b.shells)if(sh.visible){
        spiral(g,sh);shutter.registerPart(g.faces.size(),sh.id+6);
    }
    int samples=2;
    if(auto x=getenv("SHORE_SAMPLES"))samples=std::clamp(atoi(x),1,3);
    if(getenv("SKYTIME"))fprintf(stderr,"%.3fs %zu triangles ",t,g.faces.size());
    Frame frame(w,h);Footing bottom;
    coast::develop(g,frame,floor,samples,&shutter,&bottom);
    Timer next;
    shutter.roll(frame,shot,b,cam);next.mark("exposure");
    bool preserve=t<26.88f;
    Frame bed(0,0);
    if(preserve)bed=frame;
    surfLayer(frame,cam,t,b);
    if(preserve)coast::passLight(frame,bed,cam,bottom);
    next.mark("surf");
    coast::finish(frame,cam);next.mark("optics");
    writeFrame(frame.color);
    if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
}
