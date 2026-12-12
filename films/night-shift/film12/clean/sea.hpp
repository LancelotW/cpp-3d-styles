#pragma once
#include "objects.hpp"

inline void seaSurge(Mix&m,double at,double len,double v,double pan,double size){
    Random r(uint64_t(at*7919)+0x536561ULL);Low low(154./sqrt(size)),texture(13.),edge(2450.);
    Band body(346./pow(size,.2),.87),lip(934.,.77),lace(2150.,.89);
    m.source(m.picture.at(at),m.picture.span(len),pan,.079*v,Bus::World,.11,[&](double time){
        double t=time*114./m.picture.duration,u=t/len;
        double lift=pow(sin(pi*clamp(u)),1.65);
        double crest=exp(-sq((u-.49)/.11))+.58*exp(-sq((u-.67)/.083));
        double change=clamp(.72+texture(r.noise())*7.8,.14,1.45);
        double n=r.noise();
        double y=(.99*low(n)+.83*body(n))*lift*change;
        y+=(.29*lip(r.noise())+.081*lace(r.noise()))*crest*(.48+.51*change);
        return edge(y)*window(t,len,.055,.20);
    });
}
inline void ocean(Mix&m){
    Objects o{m};
    if(m.use("wind")){
        o.brush(66,2.30,.36,-.25,420.,.7,Bus::World,.14);
        o.brush(67.25,1.43,.19,.19,930.,.4,Bus::World,.12);
        o.brush(73.48,1.19,.23,-.16,680.,.7,Bus::World,.12);
    }
    if(!m.use("sea"))return;
    o.hand=Random(0x43616e6f65ULL);
    // Separate breaking bodies, with dry airborne gaps. There is no loop.
    seaSurge(m,66.18,1.10,.30,.34,1.2);
    seaSurge(m,68.72,2.48,.75,-.29,1.7);
    seaSurge(m,70.65,.75,.78,.23,2.2);
    seaSurge(m,72.26,1.18,.88,-.14,1.4);
    seaSurge(m,73.46,.30,.34,.19,.65);
    o.splash(68.704444,.46,.56,-.05,.7,Bus::World);
    o.splash(72.26,.48,.57,-.02,.7,Bus::World);
    o.drop(74.12,.66,.37,670.,true);
    o.splash(74.80,.65,1.25,-.04,2.4,Bus::World);
    // Sound passes below the surface, shedding the bright foam at once.
    Random r(0x64697665ULL);Band mass(162.,.72),tunnel(410.,.78);Low shade(710.),irregular(9.);
    m.source(m.picture.at(74.91),m.picture.span(3.51),-.02,.022,Bus::World,.06,[&](double time){
        double t=time*114./m.picture.duration,n=r.noise();
        double e=window(t,3.51,.11,.42)*(.45+.55*exp(-t/.91));
        return shade(.62*mass(n)+.39*tunnel(n))*(.77+irregular(r.noise())*2.4)*e;
    });
    // Alternating sweeps of the two front paws. Use the submersed
    // actor's oscillating stroke clock in sea/animal.hpp.
    for(int j=0;j<10;j++){
        double phase=.45+.5*j,u=8.80+(phase-.122)/1.67;
        for(int k=0;k<4;k++)u=8.8+(phase-.122-.035*sin(3.89*u))/1.67;
        double side=j%2?-.21:.22;
        Band wake(213.+r.between(-23.,53.),1.03),rim(418.,1.54);Low shade(664.);
        m.source(m.picture.at(66.+u),m.picture.span(.236),side,.018*(1.-j*.038),Bus::World,.08,[&](double time){
            double t=time*114./m.picture.duration;
            return shade(wake(r.noise())+.42*rim(r.noise()))*window(t,.236,.060,.15);
        });
    }
    const double bubbles[]={75.04,75.19,75.36,75.61,75.84,76.12,76.58,77.06,77.68};
    for(int j=0;j<9;j++)o.drop(bubbles[j],o.hand.between(.035,.085)/(1+j*.09),o.hand.between(-.26,.26),o.hand.between(390.,1180.),true);
    o.splash(78.42,.59,.56,.02,1.2,Bus::World);
    seaSurge(m,78.68,1.10,.245,.16,.93);
    // A little undertow carries through the empty frame. Give it time
    // to retreat to the right before the first distant paw comes back.
    seaSurge(m,79.02,2.31,.075,-.40,1.88);
    seaSurge(m,79.27,2.14,.051,.58,1.61);
    o.drop(79.63,.055,.36,1400.,false);o.drop(80.42,.047,-.31,1860.,false);
    // Far away now; the near wet pads remain separate from the sea.
    seaSurge(m,82.32,2.81,.16,.53,1.7);
    // The departing dog's drips live on his contacts in contacts.hpp.
}
