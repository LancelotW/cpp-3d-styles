#pragma once
#include "preserved_perspective.hpp"

struct WetWorld {
    Mix&m;Random choice{0x6275666f6a6170ULL};
    void drop(double at,V point,double v,uint64_t seed){
        auto p=acoustics::at(at,point,1.2);Random r(seed);double ph=0.,f=r.between(1120.,1670.);
        Mode rim(r.between(2290.,3170.),.004,.14);Band splash(3600.,.65);Low damp(6100.);
        m.source(m.picture.at(at),.14,p.pan,.009*v*p.level,Bus::Studio,.075,[&](double t){
            ph+=f*(.61+.39*std::exp(-t*62.))*dt;
            return damp(.62*wave(ph)*std::exp(-t/.016)+rim()+.41*splash(r.noise())*std::exp(-t/.0023))*window(t,.14,.0007,.04);
        });
    }
    void pad(double at,V point,double v,uint64_t seed,bool release=false){
        auto p=acoustics::at(at,point,1.1);Random r(seed);
        Mode wet(370.+r.between(-55.,60.),.009,.11),skin(1320.+r.between(-160.,130.),.004,.03);Low contact(release?3900.:2300.);Band water(3300.,.73);
        m.source(m.picture.at(at),.095,p.pan,.018*v*p.level,Bus::Studio,.065,[&](double t){
            double n=r.noise();return (wet()+skin()+.90*contact(n)*std::exp(-t/.004)+.32*water(n)*std::exp(-t/.006))*window(t,.095,.0006,.023);
        });
    }
    void call(double at,V point,double v,uint64_t seed,double size=1.,double duration=.31){
        auto p=acoustics::at(at,point,1.6);Random r(seed);double phase=r.unit(),sub=r.unit();
        Band throat(760./size,2.6),sack(1260./size,2.3),mouth(2140./size,1.2),body(350./size,1.6);
        Low jitter(31.),air(4900.);double pulseRate=r.between(27.,33.);
        m.source(m.picture.at(at),duration+.12,p.pan,.023*v*p.level,Bus::Studio,.12,[&](double t){
            double u=clamp(t/duration),rough=jitter(r.noise());
            double f=(330.+45.*std::sin(pi*u)-35.*u)*(1.+.18*rough)/size;
            phase+=f*dt;sub+=f*.501*dt;
            double glottis=std::pow(max(0.,wave(phase)),3.2)-.39*std::pow(max(0.,wave(phase+.19)),2.2);
            glottis+=.25*wave(sub)+.42*air(r.noise())*max(0.,wave(phase+.08));
            double reed=.08*glottis+.55*throat(glottis)+.60*sack(glottis)+.26*mouth(glottis)+.30*body(glottis);
            double pulse=.38+.62*std::pow(max(0.,wave(pulseRate*t+.12)),.45);
            return reed*pulse*window(t,duration,.009,.054)*(1.-.23*u);
        });
    }
    void fleck(double at,V point,double v,uint64_t seed){
        auto p=acoustics::at(at,point,1.2);Random r(seed);Low wet(5100.);Band leaf(2380.,.68);
        m.source(m.picture.at(at),.037,p.pan,.006*v*p.level,Bus::Studio,.045,[&](double t){
            double n=r.noise();return (.64*wet(n)+.43*leaf(n))*std::exp(-t/.0026)*window(t,.037,.00015,.010);
        });
    }
};
inline void wildlife(Mix&m){
    if(!m.use("toads"))return;WetWorld w{m};
    w.call(61.50,pond::hero(61.5)+V(.04,.06,0),1.,71001,1.,.29);
    int cue=0;V start(.9,0,2.46);
    for(const auto&j:pond::leaps){
        V end=start+V(j.dist,0,j.drift);
        for(int side:{-1,1}){
            w.pad(j.a+.004*side,start+V(-.041,0,side*.047),.35,72000+cue++,true);
            w.pad(j.b-.010*side,end+V(.046,0,side*.049),.67,72000+cue++);
            w.pad(j.b+.033-.008*side,end+V(-.046,0,side*.046),.35,72000+cue++);
        }
        start=end;
    }
    const double jumps[]={75.13,77.18,80.38},lengths[]={.29,.36,.28};
    for(int j=0;j<3;j++){
        w.pad(jumps[j],pond::second(float(jumps[j])),.34,73000+j*2,true);
        w.pad(jumps[j]+lengths[j],pond::second(float(jumps[j]+lengths[j])),.66,73001+j*2);
    }
    Random migration(0x6d696772617465ULL);
    for(int j=0;j<42;j++){
        double t=migration.between(75.0,91.2);V point(migration.between(-3.1,3.6),0,migration.between(4.1,20.));
        w.pad(t,point,migration.between(.19,.40),74000+j*43);
    }
    const double replies[]={76.78,79.57,82.61,84.83,87.69,90.18};
    for(int j=0;j<6;j++)w.call(replies[j],V(j%2?-2.8:2.7,.05,7.9+j*1.1),.42,75000+j*53,.83+.072*(j%4),.19+.021*(j%3));
    // The last little voice carries the world beyond the machines and title.
    w.call(95.35,V(-2.04,.06,12.79),.74,76001,1.04,.265);
}
inline void rain(Mix&m){
    if(!m.use("world"))return;WetWorld w{m};
    w.drop(59.91,V(.976,0,2.488),1.,81001);
    w.drop(61.84,pond::hero(61.84)+V(.061,0,.012),.34,81002);
    Random r(0x737072696e6772ULL);
    // Discrete light spring rain: no looping hiss, wind pad or traffic bed.
    for(int j=0;j<80;j++){
        double t=r.between(58.1,97.70);int scene=acoustics::shot(t);auto c=acoustics::camera(scene,t);
        V point=c.p+c.f*float(r.between(.35,3.6))+c.r*float(r.between(-1.7,1.7));point.y=0;
        w.fleck(t,point,r.between(.075,.22),82000+j*71);
    }
}
