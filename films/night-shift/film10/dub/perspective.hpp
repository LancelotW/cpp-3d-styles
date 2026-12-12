#pragma once
#include "engines.hpp"
#include "pickup_camera.hpp"

namespace acoustics {
// The first eleven listening positions are the untouched original cut.
// Everything after them follows the new screen clock, not the slowed road
// clock: propagation delay, combustion and tyre vibration stay in real time.
inline constexpr director::Cut cuts[]={
 {"pursuit",0,6},{"bridges",6,11},{"rubber",11,14},{"pines",14,20},
 {"boxing",20,25},{"breath",25,28},{"bend",28,35},{"slit",35,39},
 {"door",39,42},{"inches",42,44},{"outside",44,50},{"prize",50,51},
 {"discover",51,52},{"pin",52,53.25},{"warn",53.25,54},{"blind",54,55},
 {"glass",55,56},{"target",56,56.75},{"barrage",56.75,59},{"doorway",59,60},
 {"broadside",60,61},{"space",61,62},{"shelter",62,66},{"reverse",66,69},
 {"jump",69,73},{"gate",73,78},{"pilgrims",78,86},{"goodnight",86,96},{"coda",96,102}};
inline constexpr int cutCount=sizeof(cuts)/sizeof(cuts[0]);
inline int shot(double t){for(int j=0;j<cutCount;j++)if(t<cuts[j].end)return j;return cutCount-1;}
inline Car screenDrive(double t,int id){
    if(t<50.)return ::drive(float(t),id);
    return choice::drive(choice::roadTime(float(t)),id);
}
inline director::Lens camera(int shotIndex,double time){
    if(shotIndex<11)return director::compose(shotIndex,float(time),2112,880);
    // Each microphone carries its own tail across the cut. Picking the
    // lens by time here would switch both taps on the same sample.
    return choice::compose(min(shotIndex-11,int(choice::GOODNIGHT)),float(min(time,95.999)),2112,880);
}
struct Point {double sample=0,level=0,pan=0,distance=0;};
inline Point source(double audioTime,double duration,int id,bool inlet,int shotIndex){
    double story=audioTime*98./duration;auto lens=camera(shotIndex,story);
    // Discover's push into the headlight is an optical transition, not a
    // microphone travelling hundreds of metres in a second. Carry the
    // bonnet's propagation clock while its listening level falls away.
    V physicalEar=lens.p;
    if(shotIndex==12)physicalEar=screenDrive(story,1).point(.266f,1.037f,.753f);
    double emission=story,distance=0,travel=0;Car car;V p;
    for(int j=0;j<4;j++){
        car=screenDrive(emission,id);p=car.point(inlet?(id?-.31f:.45f):.25f,inlet?.57f:.30f,inlet?(id?1.13f:-.18f):-2.08f);
        distance=len(p-lens.p);travel=len(p-physicalEar);emission=story-travel/343.*98./duration;
    }
    V ray=norm(lens.p-p);double back=dot(ray,-car.f),front=dot(ray,car.f);
    double directivity=inlet?(id?(.57+.43*sq(.5+.5*front)):.80):(.31+.69*sq(.5+.5*back));
    double level=directivity/std::pow(1.+distance/3.9,.79);
    double pan=clamp(dot(norm(p-lens.p),lens.r)*.99,-.96,.96);
    return {(audioTime-travel/343.+EngineAudio::preroll)*SR,level,pan,distance};
}
inline double cross(double edge){
    if(edge>=50.&&edge<61.)return edge==53.25?.050:.078;
    return edge<50.?(edge==6.||edge==14.||edge==44.?.253:.157):.168;
}
inline double cutWeight(double t,double a,double b){
    double in=a==0?1.:rise(a-cross(a),a+cross(a),t);
    double out=b>=102?1.:1.-rise(b-cross(b),b+cross(b),t);
    return sqrt(in*out);
}
inline void radiate(Mix&m,const EngineAudio&engine){
    if(!m.use(engine.id?"red":"white"))return;
    constexpr int control=240;
    for(int shotIndex=0;shotIndex<cutCount;shotIndex++){
        double a=cuts[shotIndex].at,b=cuts[shotIndex].end;
        int first=max(0,samples(m.picture.at(a-cross(a)))),last=min(m.n,samples(m.picture.at(b+cross(b))));
        for(int component=0;component<2;component++){
            bool inlet=component==1;const auto&dry=inlet?engine.intake:engine.exhaust;
            Low left(8000.),right(7900.);Point p0=source(first*dt,m.picture.duration,engine.id,inlet,shotIndex),p1;
            double sourceLevel=inlet?.076:.103;
            for(int start=first;start<last;start+=control){
                int end=min(last,start+control);p1=source(end*dt,m.picture.duration,engine.id,inlet,shotIndex);
                double cutoff=clamp(6650./(1.+.033*(p0.distance+p1.distance)*.5),810.,6500.);
                if(shotIndex==15||shotIndex==19)cutoff*=.54; // windscreen
                left.set(cutoff);right.set(cutoff*.96);
                for(int i=start;i<end;i++){
                    double u=double(i-start)/(end-start),pos=p0.sample+(p1.sample-p0.sample)*u;
                    double pan=p0.pan+(p1.pan-p0.pan)*u,level=p0.level+(p1.level-p0.level)*u;
                    double story=i*dt*98./m.picture.duration,weight=cutWeight(story,a,b);
                    // The distant voices retain their scale but remain legible
                    // on small speakers. Red claims the outside as a soloist.
                    double distanceTrim=shotIndex==1?5.7:shotIndex==6?3.9:0.;
                    if(shotIndex==10&&engine.id)distanceTrim+=2.+4.*rise(45.7,47.62,story);
                    if(!engine.id&&(shotIndex==15||shotIndex==16||shotIndex==17||shotIndex==19))distanceTrim+=2.2;
                    level*=gain(distanceTrim);
                    double ear=pan*.000185*SR;
                    double l=engine.read(dry,pos-ear)*sqrt(1.-.69*pan),r=engine.read(dry,pos+ear)*sqrt(1.+.69*pan);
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
inline Location car(double t,int id,V offset=V(0,.3,0)){return at(t,screenDrive(t,id).point(offset));}
}
