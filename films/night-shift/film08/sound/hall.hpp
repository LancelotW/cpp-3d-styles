#pragma once
#include "audio.hpp"

inline void palm(Mix&m,double at,double level,double pan,uint64_t seed){
    Random r(seed);Band cup(r.between(790.,1350.),.66),edge(r.between(2400.,3600.),.65);Low skin(8900.),distance(6500.);
    Mode body(r.between(370.,570.),.008,.075);
    double flesh=r.between(.009,.016),second=r.between(.003,.008);
    m.source(m.picture.at(at),.23,pan,level,Bus::World,.93,[&](double t){
        double n=r.noise(),e=std::exp(-t/flesh)+.47*std::exp(-sq((t-second)/.0021))+.18*std::exp(-sq((t-.021)/.006));
        return distance(.62*skin(n*e)+.71*cup(n*e)+.91*edge(n*e)+body())*window(t,.23,.00012,.055);
    });
}
inline void applause(Mix&m){
    if(!m.use("applause"))return;
    Random r(0x68616c6c626f7873ULL);
    palm(m,56.30,.009,-.32,40001);palm(m,56.41,.007,.26,40002);palm(m,56.64,.009,-.12,40003);
    for(int person=0;person<86;person++){
        double at=person<16?r.between(56.55,57.20):person<61?r.between(57.0,58.10):r.between(58.0,58.90);
        double end=r.between(59.8,60.85),pace=r.between(.33,.57),pan=r.between(-.94,.94),level=r.between(.0027,.0054);int q=0;
        while(at<end){
            double shape=(.80+.20*r.unit())*(1.-.80*rise(59.75,60.91,at));
            palm(m,at,level*shape,pan,41000+person*181+(q++)*43);
            at+=pace*r.between(.88,1.12);
        }
    }
    const double nearLeft[]={56.30,56.77,57.25,57.72,58.20,58.70,59.17,59.65,60.14};
    for(int j=0;j<9;j++)palm(m,nearLeft[j],(j==0?.006:.018)*(1.-.65*rise(59.5,60.5,nearLeft[j])),-.49,69000+j*79);
    const double nearRight[]={56.93,57.36,57.83,58.27,58.76,59.21,59.68,60.12};
    for(int j=0;j<8;j++)palm(m,nearRight[j],.015*(1.-.65*rise(59.5,60.5,nearRight[j])),.58,69500+j*83);
}
