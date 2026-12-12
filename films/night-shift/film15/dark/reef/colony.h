#pragma once
#include "release.h"
#include "nursery.h"
#include "deposit.h"
#include "congregation.h"
#include "foothold.h"

namespace reef {
struct Habitat:Scene{
    Scene& out;
    Nursery garden;
    Settlement residents;
    int bedTag=code(arch,129+focusArch);
    explicit Habitat(Scene&s): Scene(s.cam,s.s,s.shot,s.t),out(s),garden(s.pose),residents(s,garden){pose=s.pose;loss=pose.loss;}
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m)override{
        if(m.tag==bedTag)host(out,garden,a,b,c,m);
        else out.triangle(a,b,c,m);
        drape(out,a,b,c,m,garden,old(pose),m.tag==bedTag);
        residents.sprinkle(a,b,c,m,m.tag==bedTag);
    }
    void inhabitants(){
        meadow(out,garden);
        annex(out,garden);
        shells(out);
        residents.report();
    }
};
}
