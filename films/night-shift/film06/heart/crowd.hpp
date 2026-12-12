#pragma once
#include "audio.hpp"

// A soft heel of one hand, a sharper air pocket and the closure of fingers.
// The heel stays low; air and skin carry most of the sound across the track.
inline void clap(Mix&m,double at,double level,double pan,double distance,uint64_t seed){
    Random r(seed);double len=.22;
    Low skin(r.between(4050.,6750.)),air(5200.-distance*3300.);
    Band palm(r.between(570.,915.),1.21),cup(r.between(1330.,2520.),1.37);
    Mode heel(r.between(266.,460.),r.between(.009,.015),.071,r.noise()*.71);
    double second=r.between(.0036,.0107),decay=r.between(.011,.020),strength=r.between(.76,1.17);
    double flat=r.between(.71,1.27);
    m.source(m.picture.at(at),len,pan,level,Bus::World,.73+.37*distance,[&](double t){
        double n=r.noise(),e=std::exp(-t/decay)*smooth(t/.00073);
        double v=.59*std::exp(-sq((t-second)/.0027))+.14*std::exp(-sq((t-.018)/.007));
        double y= .31*skin(n*(e+v))+.66*palm(n*e)+.27*cup(n*(e+v)*flat)+heel();
        return air(y)*window(t,len,.00056,.07)*strength;
    });
}

// A voice opens out from the throat to a changing vowel and trails back
// into breath. Every call has its own register, inflection and rate. The
// first finish has many overlapping calls; the second has audible gaps.
inline void voice(Mix&m,double at,double len,double level,double pan,uint64_t seed){
    Random r(seed);
    bool upper=r.unit()<.44;
    double base=upper?r.between(206.,316.):r.between(126.,238.),phase=r.unit(),jitter=0;
    double f1=r.between(420.,815.),f2=r.between(930.,1670.);
    Band mouth(f1,1.71),throat(f2,2.44),edge(r.between(2100.,2970.),1.77);
    Low distance(r.between(1730.,2800.)),lips(3210.);
    double bend=r.between(.11,.43),peak=r.between(.19,.66),fall=r.between(.07,.34);
    double vibrato=r.between(3.8,7.8),grain=r.between(.14,.27),tone=r.between(.34,.61);
    double attack=r.between(.067,.18),tail=r.between(.12,.28);
    int i=0;
    m.source(m.picture.at(at),len,pan,level,Bus::World,1.21,[&](double t){
        double u=t/len,open=rise(.0,peak,u),close=rise(peak,1.,u);
        double pitch=base*(.96+bend*open-fall*close)*(1.+.017*wave(vibrato*t)+.023*jitter);
        phase+=pitch*dt;
        if(phase>=1.){phase-=1.;jitter=r.noise();}
        // A rounded pulse with a brief open interval. Varying breath pressure
        // keeps distant voices from settling into one sustained note.
        double pulse=phase<.67?wave(.5*phase/.67)*wave(phase/.67):0.;
        double breath=lips(r.noise());
        double v=tone*pulse+grain*breath*(.83+.19*pulse);
        if((i++&255)==0){
            mouth.set(f1*(.81+.34*open-.21*close),1.94);
            throat.set(f2*(.91+.16*open-.08*close),2.39);
        }
        double y=1.24*mouth(v)+1.06*throat(v)+.31*edge(v)+.15*v;
        double e=window(t,len,attack,tail)*(.73+.28*open-.24*close);
        return distance(y)*e;
    });
}

// A few individual open-throated calls carry above the distant vowel
// texture. The pitch lifts and breaks before the mouth closes. No speech.
inline void call(Mix&m,double at,double len,double note,double pan,double level,uint64_t seed){
    Random r(seed);double phase=.0,drift=.0;
    Band first(620.,3.3),second(1330.,3.7),third(2450.,2.6);Low air(3400.);
    int index=0;
    const double breakAt=r.between(.28,.54),slide=r.between(.16,.43);
    m.source(m.picture.at(at),len,pan,level,Bus::World,.92,[&](double t){
        double u=t/len,aperture=rise(0.,breakAt,u)-rise(.61,1.,u);
        double pitch=note*(.78+slide*rise(.02,breakAt,u)-.21*rise(.57,1.,u)+.029*wave(5.6*t)+drift);
        phase+=dt*pitch;
        if(phase>=1.){phase-=1.;drift=.027*r.noise();}
        if((index++&127)==0){
            first.set(380.+376.*aperture,2.8);
            second.set(915.+507.*aperture,3.7);
        }
        double noise=air(r.noise());
        double source=(phase<.65?wave(phase/.65)*wave(.5*phase/.65):0.);
        double release=window(t,len,.077,.235);
        double v=source*release+.29*noise;
        double dip=1.-.31*std::exp(-sq((u-breakAt-.12)/.043));
        return (.84*first(v)+.70*second(v)+.22*third(v))*window(t,len,.047,.20)*dip;
    });
}

inline void fewVoices(Mix&m,double at,double len,double level,double pan,uint64_t seed,int count=3){
    Random r(seed);
    for(int k=0;k<count;k++)voice(m,at+r.between(0.,.095),len*r.between(.76,1.06),level*r.between(.72,1.05),clamp(pan+r.between(-.13,.13),-.95,.95),seed+k*307);
}

inline void person(Mix&m,double at,int count,double level,double pan,double distance,uint64_t seed){
    Random r(seed);double t=at,pace=r.between(.40,.63);
    for(int k=0;k<count;k++){
        clap(m,t,level*r.between(.69,1.04),pan+r.between(-.025,.025),distance,seed+k*127);
        t+=pace*r.between(.83,1.17);
        if(k==2&&count>5)t+=r.between(.10,.24);
    }
}

inline void pocket(Mix&m,double at,int people,int claps,double level,double pan,uint64_t seed){
    Random r(seed);
    for(int p=0;p<people;p++)person(m,at+r.between(0.,.23),claps+(p%2),level*r.between(.64,1.),clamp(pan+r.between(-.12,.12),-.94,.94),.83,seed+p*7919);
}

inline void crowd(Mix&m){
    if(!m.use("crowd"))return;
    Random r(610003);
    // A full bowl before the winner arrives. One side of the stands
    // reacts to the tape first and the other answers across the grass.
    for(int p=0;p<57;p++){
        double at=r.between(-.52,.72),pan=r.between(-.94,.94);
        person(m,at,8,.016*r.between(.53,1.),pan,.76,615000+p*277);
    }
    for(int p=0;p<158;p++){
        double at=r.between(-.95,3.94),pan=r.between(-.95,.95);
        double release=1.-.56*rise(2.51,4.06,at);
        voice(m,at,r.between(.61,1.56),.010*release,pan,618000+p*151);
    }
    for(int p=0;p<65;p++){
        double at=r.between(1.14,1.88),pan=r.between(-.95,.94);
        voice(m,at+.21*pan,r.between(.52,1.41),.011,pan,640000+p*379);
    }
    call(m,.26,.78,272.,-.58,.018,649111);
    call(m,1.29,1.05,328.,.49,.024,649114);
    call(m,1.53,.81,202.,-.61,.023,649123);
    call(m,2.18,.91,254.,.68,.019,649970);
    // What is left of the crowd is now at the other end of the bowl.
    pocket(m,9.04,6,3,.012,-.45,620001);pocket(m,9.25,5,3,.010,.48,620002);
    fewVoices(m,9.03,.91,.013,-.62,620003,8);
    fewVoices(m,9.80,.89,.011,.37,620004,6);
    fewVoices(m,10.92,.89,.009,-.18,620005,4);
    fewVoices(m,11.79,.56,.006,.58,620007,3);
    // The first four palm contacts are the locked visible spectator's hands.
    const double lead[]={62.300,62.761,63.248,63.720,64.195,64.665,65.137,65.621};
    for(int k=0;k<8;k++)clap(m,lead[k],.127*(1.-k*.047),-.48,.47,630001+k*179);
    person(m,62.800,2,.048,-.30,.62,630017);
    person(m,62.886,2,.036,-.67,.74,630019);
    person(m,62.960,2,.038,-.18,.78,630023);
    pocket(m,64.10,3,3,.029,.43,631001);
    pocket(m,65.42,3,4,.027,.72,631002);
    fewVoices(m,65.00,.66,.017,-.44,631003,2);
    // Separate replies. Hands stop, listen, and start again across the seats.
    pocket(m,68.28,3,4,.033,-.65,632001);
    pocket(m,70.36,4,4,.047,-.35,632002);
    fewVoices(m,70.92,.65,.014,-.28,632003,3);
    call(m,70.84,.71,259.,-.48,.019,632005);
    pocket(m,73.35,3,4,.034,.58,632004);
    pocket(m,76.34,3,3,.029,-.69,633001);
    pocket(m,78.68,2,3,.031,.68,633002);
    // A modest release AFTER the finish, never a stadium-sized triumph.
    pocket(m,82.43,5,5,.045,-.48,634001);
    pocket(m,82.92,5,5,.042,.55,634002);
    pocket(m,83.57,4,3,.041,.03,634003);
    fewVoices(m,83.21,.81,.017,-.33,634004,3);
    fewVoices(m,84.46,.72,.016,.61,634005,2);
    call(m,82.81,.84,292.,.38,.019,634017);
    call(m,83.58,.67,198.,-.39,.016,634018);
    fewVoices(m,82.57,.94,.014,.44,634006,4);
    fewVoices(m,83.62,.65,.011,-.67,634007,3);
    person(m,85.46,3,.016,-.59,.94,634008);
}
