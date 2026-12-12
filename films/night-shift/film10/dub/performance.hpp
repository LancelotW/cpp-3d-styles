#pragma once
#include "lens.hpp"
#include "pickup_clock.hpp"

namespace performance {
struct Key {double t,v;};
template<size_t N> inline double curve(double t,const Key(&k)[N]){
    if(t<=k[0].t)return k[0].v;
    for(size_t j=1;j<N;j++)if(t<k[j].t){double u=rise(k[j-1].t,k[j].t,t);return k[j-1].v+(k[j].v-k[j-1].v)*u;}
    return k[N-1].v;
}
inline double bell(double t,double a,double b,double c,double d){return rise(a,b,t)*(1.-rise(c,d,t));}
struct Shift{double at,before,after;bool down;};
inline constexpr Shift whiteShifts[]={{5.68,6.20,4.60,false},{25.83,4.60,6.20,true},{26.82,6.20,8.90,true},{34.82,8.90,6.20,false}};
inline constexpr Shift redShifts[]={{2.50,5.74,4.30,false},{11.07,4.30,5.74,true},{26.24,5.74,7.94,true},{34.30,7.94,5.74,false}};
struct State {double rpm=0,load=0,speed=0,gear=0,run=0,station=0;};
inline State originalAt(double t,int id){
    State s;Car car=drive(float(t),id);s.speed=car.speed;s.station=car.station;
    double ratio=id?5.74:6.20,cut=1.,blip=0.;
    const Shift*changes=id?redShifts:whiteShifts;
    for(int j=0;j<4;j++){
        const auto&c=changes[j];
        ratio+=(c.after-c.before)*rise(c.at-.012,c.at+.145,t);
        cut*=1.-.91*bell(t,c.at-.045,c.at-.006,c.at+.095,c.at+.175);
        if(c.down)blip=max(blip,.83*bell(t,c.at-.020,c.at+.022,c.at+.105,c.at+.230));
    }
    const Key loadW[]={{-2,.82},{5.7,.88},{6.6,.26},{8.0,.75},{9.55,.32},{11.0,.90},{13.9,.87},{15.0,.64},{16.9,.97},{19.8,.92},{22.7,.96},{24.85,.78},{25.18,.13},{27.9,.16},{29.5,.34},{30.8,.71},{32.8,.82},{34.8,.98},{38.4,.94},{43.85,.97},{44.8,.22},{45.85,.39},{47.4,.84},{50.2,.97},{52.62,.98},{52.75,.035},{57.58,.025},{98,.025}};
    const Key loadR[]={{-2,.91},{2.4,.98},{5.8,.96},{6.65,.28},{8.0,.83},{9.55,.35},{10.9,.91},{13.8,.95},{15.0,.71},{16.9,.99},{20.3,.96},{22.4,1.0},{23.54,.96},{23.72,.025},{24.23,.035},{24.75,.57},{25.1,.22},{27.8,.19},{29.7,.32},{30.8,.81},{33.1,.92},{35.0,.99},{39.2,.98},{43.8,1.0},{44.5,.25},{45.8,.50},{46.6,.99},{50.3,1.0},{52.30,1.0},{52.40,.025},{56.82,.025},{98,.025}};
    s.load=(id?curve(t,loadR):curve(t,loadW))*cut;s.load=max(s.load,blip);
    double idle=id?1070.:890.,radius=id?.315:.305;
    double roadRPM=s.speed/(tau*radius)*60.*ratio;
    double stop=id?56.82:57.58,off=id?86.30:88.05;
    double clutch=1.-rise(stop-1.04,stop-.54,t);
    double accelerating=.018*s.load*bell(t,28.9,30.1,33.4,34.8)+.025*s.load*bell(t,45.7,46.5,48.5,49.8);
    s.rpm=(max(idle,roadRPM)*(1.+accelerating))*clutch+idle*(1.-clutch);
    s.rpm+=blip*(id?240.:330.);
    if(id){
        double b1=bell(t,70.75,70.82,70.84,71.20),b2=bell(t,71.90,71.99,72.04,72.50);
        double poised=bell(t,72.19,72.48,73.40,73.73);
        s.rpm+=1560.*b1+2380.*b2+760.*poised;
        s.load=max(s.load,.48*b1+.61*b2+.16*poised);
    }else{
        double answer=bell(t,71.10,71.25,71.32,71.74);
        s.rpm+=410.*answer;s.load=max(s.load,.17*answer);
    }
    s.run=1.-rise(off+.03,off+.39,t);
    s.rpm*=1.-rise(off,off+.36,t);
    s.load*=1.-rise(off,off+.06,t);s.gear=ratio;
    return s;
}

inline State at(double t,int id){
    if(t<=50.)return originalAt(t,id);
    State s;Car car=choice::drive(choice::roadTime(float(t)),id);
    s.speed=car.speed;s.station=car.station;
    const double idle=id?1070.:890.,radius=id?.315:.305;
    const double stop=id?60.449:61.081,off=id?90.30:92.05;
    static const Key redLoad[]={
        {50,originalAt(50,1).load},{51.48,.98},{51.79,.55},{52.08,.26},
        {53.29,.24},{53.39,.025},{60.449,.025},{102,.025}};
    static const Key whiteLoad[]={
        {50,originalAt(50,0).load},{51.0,.99},{54.0,1.0},{55.45,.995},
        {55.58,.52},{56.15,.23},{56.88,.14},{57.06,.045},{61.081,.025},
        {66.02,.025},{66.26,.15},{66.78,.27},{68.40,.20},{69.85,.12},
        {70.49,.025},{73.73,.028},{74.04,.17},{75.45,.12},{76.15,.17},
        {76.55,.05},{77.40,.025},{102,.025}};
    s.load=id?curve(t,redLoad):curve(t,whiteLoad);
    double ratio=id?5.74:6.20;
    if(!id&&t>=66.04&&t<70.72)ratio=14.1;
    if(!id&&t>=73.87)ratio=13.4;
    const double roadRPM=s.speed/(tau*radius)*60.*ratio;
    double clutch=1.-rise(stop-1.04,stop-.54,t);
    s.rpm=max(idle,roadRPM)*clutch+idle*(1.-clutch);
    if(!id&&t>=66.0){
        double reverse=bell(t,66.04,66.24,70.20,70.49);
        double forward=bell(t,73.73,73.98,77.10,77.40);
        s.rpm=idle+max(0.,roadRPM-idle)*max(reverse,forward);
        s.rpm+=430.*bell(t,66.12,66.35,66.68,67.12);
        // These two assertions now belong to White. It begins to leave,
        // then thinks better of it and puts its own body across the gap.
        double b1=bell(t,74.75,74.82,74.84,75.20);
        double b2=bell(t,75.90,75.99,76.04,76.48);
        double poised=bell(t,76.14,76.24,76.40,76.72);
        s.rpm+=1560.*b1+2380.*b2+520.*poised;
        s.load=max(s.load,.48*b1+.61*b2+.14*poised);
    }
    s.run=1.-rise(off+.03,off+.39,t);
    s.rpm*=1.-rise(off,off+.36,t);
    s.load*=1.-rise(off,off+.06,t);s.gear=ratio;
    return s;
}
struct Grid {
    static constexpr double rate=240.;double begin=-1.6;vector<State> values;
    explicit Grid(int id){for(int i=0;i<=int((104.-begin)*rate);i++)values.push_back(at(begin+i/rate,id));}
    State operator()(double t)const{
        double q=clamp((t-begin)*rate,0.,values.size()-1.000001);int j=int(q);double u=q-j;
        const State&a=values[j],&b=values[j+1];State s;
        s.rpm=a.rpm+(b.rpm-a.rpm)*u;s.load=a.load+(b.load-a.load)*u;s.speed=a.speed+(b.speed-a.speed)*u;
        s.gear=a.gear+(b.gear-a.gear)*u;s.run=a.run+(b.run-a.run)*u;s.station=a.station+(b.station-a.station)*u;return s;
    }
};
}
