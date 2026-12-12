#pragma once
#include "preserved_engines.hpp"

namespace acoustics {
inline int shot(double t){for(int j=0;j<18;j++)if(t<director::cuts[j].end)return j;return 17;}
inline director::Lens camera(int shotIndex,double time){return director::compose(shotIndex,float(time),2112,880);}
struct Point {double sample=0,level=0,pan=0,distance=0;};
inline Point source(double audioTime,double duration,int id,bool inlet,int shotIndex){
    double story=audioTime*98./duration;auto lens=camera(shotIndex,story);
    double emission=story,distance=0;Car car;V p;
    for(int j=0;j<4;j++){
        car=drive(float(emission),id);p=car.point(inlet?(id?-.31f:.45f):.25f,inlet?.57f:.30f,inlet?(id?1.13f:-.18f):-2.08f);
        distance=len(p-lens.p);emission=story-distance/343.*98./duration;
    }
    V ray=norm(lens.p-p);double back=dot(ray,-car.f),front=dot(ray,car.f);
    double directivity=inlet?(id?(.57+.43*sq(.5+.5*front)):.80):(.31+.69*sq(.5+.5*back));
    double level=directivity/std::pow(1.+distance/3.9,.79);
    double pan=clamp(dot(norm(p-lens.p),lens.r)*.99,-.96,.96);
    return {(audioTime-distance/343.+EngineAudio::preroll)*SR,level,pan,distance};
}
inline double cutWeight(double t,double a,double b){
    const double overlap=.0075;
    double in=a==0?1.:rise(a-overlap,a+overlap,t);
    double out=b>=98?1.:1.-rise(b-overlap,b+overlap,t);
    return in*out;
}
inline void radiate(Mix&m,const EngineAudio&engine){
    if(!m.use(engine.id?"red":"white"))return;
    constexpr int control=240;
    for(int shotIndex=0;shotIndex<18;shotIndex++){
        double a=director::cuts[shotIndex].at,b=director::cuts[shotIndex].end;
        if(shotIndex==17)b=98;
        int first=max(0,samples(m.picture.at(a-.0075))),last=min(m.n,samples(m.picture.at(b+.0075)));
        for(int component=0;component<2;component++){
            bool inlet=component==1;const auto&dry=inlet?engine.intake:engine.exhaust;
            Low left(8000.),right(7900.);Point p0=source(first*dt,m.picture.duration,engine.id,inlet,shotIndex),p1;
            double sourceLevel=inlet?.044:.068;
            for(int start=first;start<last;start+=control){
                int end=min(last,start+control);p1=source(end*dt,m.picture.duration,engine.id,inlet,shotIndex);
                double cutoff=clamp(10000./(1.+.026*(p0.distance+p1.distance)*.5),950.,9900.);
                left.set(cutoff);right.set(cutoff*.96);
                for(int i=start;i<end;i++){
                    double u=double(i-start)/(end-start),pos=p0.sample+(p1.sample-p0.sample)*u;
                    double pan=p0.pan+(p1.pan-p0.pan)*u,level=p0.level+(p1.level-p0.level)*u;
                    double story=i*dt*98./m.picture.duration,weight=cutWeight(story,a,b);
                    // The distant voices retain their scale but remain legible
                    // on small speakers. Red claims the outside as a soloist.
                    double distanceTrim=shotIndex==1?4.5:shotIndex==6?3.0:0.;
                    if(shotIndex==10&&engine.id)distanceTrim+=2.+4.*rise(45.7,47.62,story);
                    level*=gain(distanceTrim);
                    double ear=pan*.00039*SR;
                    double l=engine.read(dry,pos-ear)*sqrt(1.-.80*pan),r=engine.read(dry,pos+ear)*sqrt(1.+.80*pan);
                    l=left(l)*level*sourceLevel*weight;r=right(r)*level*sourceLevel*weight;
                    m.music[i].add(l,r);m.musicSend[i].add(l*.22,r*.22);
                }
                p0=p1;
            }
        }
    }
}
struct Location{double pan,level,distance;};
inline Location at(double t,V p,double scale=3.5){
    auto lens=camera(shot(t),t);double distance=len(p-lens.p);
    return {clamp(dot(norm(p-lens.p),lens.r),-.95,.95),1./std::pow(1.+distance/scale,.8),distance};
}
inline Location car(double t,int id,V offset=V(0,.3,0)){return at(t,drive(float(t),id).point(offset));}
}
