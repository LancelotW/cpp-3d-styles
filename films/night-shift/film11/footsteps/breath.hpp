#pragma once
#include "audio.hpp"

// Moving mouth resonances driven by a short, asymmetric air pulse.
// There are no words. The fine changes of air, pitch and vowel are mostly
// lost to the hard surfaces between a talker and the display case.
namespace breath {
struct Cavity {
    double a=0,b=0,c=0,z1=0,z2=0;
    void aim(double f,double width){
        double w=tau*f*dt,k=sin(w)*width/(2*f);
        a=k/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);
    }
    double feed(double x){double y=a*x+z1;z1=z2+b*y;z2=-a*x-c*y;return y;}
};
struct Mouth {double first,second,air;};
constexpr Mouth shape[]={{398,1423,.094},{586,1844,.054},{741,1287,.067},
                         {429,1002,.106},{326,2098,.114},{484,1209,.16}};
inline void syllable(Mix&m,double at,double length,Bus bus,double level,double pan,
                     double send,uint64_t seed,double f0,double f1,int from,int to,
                     bool calling=false){
    Random hand(seed),cycle(seed+0x70A);Cavity a,b,c;
    Low air(calling?3890.:2950.),bass(173.),lip(calling?3100.:1780.),drift(14.);
    Band tongue(2465.,1.3);
    double scale=clamp(.91+.00118*(f0-94.),.86,1.26);
    double onset=calling?.028:hand.between(.013,.045),release=calling?.097:min(.069,length*.34);
    double split=calling?.41:hand.between(.48,.65),phase=hand.unit(),jitter=0,weight=1;
    double hiss=calling?.043:hand.between(.022,.13),scoop=hand.between(-.04,.084);
    Mouth start=shape[from],end=shape[to];int step=0;
    m.source(m.at(at),m.at(length),pan,level,bus,send,[&](double actual){
        double t=m.nominal(actual),q=t/length,u=rise(.05,.93,q);
        double n=hand.noise(),s=drift(n);
        double lift=calling?.145*sin(pi*min(q*1.78,1.))-.065*rise(.52,.97,q):scoop*sin(pi*q);
        double f=((1-u)*f0+u*f1)*(1+lift+jitter+.24*s);
        phase+=f*dt;
        if(phase>=1){phase-=1;jitter=cycle.between(-.024,.023);weight=cycle.between(.82,1.18);}
        double angle=phase/split;
        double pulse=angle<.74?sin(pi*angle/.74):angle<1?-2.6*sin(pi*(angle-.74)/.26):0.;
        if(!(step++%16)){
            a.aim(scale*(start.first+u*(end.first-start.first)),calling?137.:103.);
            b.aim(scale*(start.second+u*(end.second-start.second)),calling?203.:169.);
            c.aim(scale*(2498.+184.*u),297.);
        }
        double puff=air(n)-.87*bass(n);
        double rasp=(.08+start.air+u*(end.air-start.air))*puff;
        double voiced=rise(.019,.139,q)*(1-.46*rise(.79,.99,q));
        double breath=calling?.69+.31*sq(sin(t*35+1.72)):1.;
        double x=(weight*pulse*voiced*breath+rasp*(2.4-1.4*voiced));
        double accent=(calling?.34:.24)*a.feed(x)+.165*b.feed(x)+.072*c.feed(x);
        double consonant=hiss*tongue(n)*(exp(-sq((q-.083)/.091))+.44*exp(-sq((q-.86)/.08)));
        double tilt=calling?(1-.31*exp(-sq((q-.45)/.055))):.85+.15*sin(pi*q);
        return lip(accent+.018*puff+consonant)*window(t,length,onset,release)*tilt;
    });
}

// Non-synchronous figures in adjacent bays. A few stresses emerge from
// the aggregate, followed by gaps for the glide of a shoe or a cloth fold.
inline void cluster(Mix&m,double at,double end,double level,double pan,double pitch,
                    int count,uint64_t seed){
    Random actor(seed);int shape0=int(actor.bits()%6);
    double f=pitch*actor.between(.92,1.05);
    for(int j=0;j<count;j++){
        double length=actor.between(.105,.248)*(j==count-1?1.24:1.);
        int shape1=(shape0+1+actor.bits()%5)%6;
        double goal=pitch*actor.between(.86,1.16)*(j==count-1?.87:1.);
        double volume=level*actor.between(.39,.99)*(j==0?.88:1.);
        double local=at+actor.between(-.016,.016);
        if(end-local<.085)break;
        syllable(m,local,min(length,end-local),Bus::Museum,volume,pan,1.18,
                 actor.bits(),f,goal,shape0,shape1);
        at+=length*actor.between(.78,1.16);
        shape0=shape1;f=goal;
    }
}
inline void callAcrossWater(Mix&m,double when){
    // The figure is already turning. A harsh expelled breath over one
    // open cry reaches the skiff, then two soft returns from the quay.
    for(int i=0;i<3;i++){
        double gain=i==0?1:i==1?.224:.124;
        double t=when+(i==0?0.:i==1?.107:.259),pan=i==0?.018:i==1?-.48:.46;
        syllable(m,t,.426,Bus::World,.026*gain,pan,0,0x115715,249.,282.,1,2,true);
        syllable(m,t+.352,.186,Bus::World,.012*gain,pan,0,0x115716,277.,216.,2,5,true);
    }
}
}
