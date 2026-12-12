#pragma once
#include "accepted_world.hpp"

// Fleeting people heard through a passing opening. The voice is a small,
// wordless physical vocal model, not intelligible dialogue or an instrument.
struct HumanDetail {
    Mix&m;
    void step(double at,double amount,double pan,uint64_t seed,bool timber,Bus bus){
        Random hand(seed);Low leather(1850.),grit(3900.);Band plank(timber?246.:617.,.84);
        Mode weight(timber?102.:137.,.019,.24),sole(timber?384.:493.,.009,.095);
        m.source(m.at(at),m.at(.205),pan,amount,bus,bus==Bus::Close?.21:0.,[&](double actual){
            double t=m.nominal(actual),n=hand.noise();
            double heel=std::exp(-t/.0058),toe=std::exp(-max(0.,t-.027)/.0065)*rise(.023,.027,t);
            double pressure=.30*leather(n)*(heel+.36*toe)+.055*grit(n)*std::exp(-t/.0017);
            return (weight()+sole()+pressure+.12*plank(n)*heel)*window(t,.205,.0007,.026);
        });
    }
    void wood(double at,double amount,double pan,uint64_t seed){
        Random hand(seed);Low edge(2900.);Mode board(123.,.024,.25),rib(277.,.016,.13),wicker(911.,.006,.034);
        m.source(m.at(at),m.at(.20),pan,amount,Bus::World,0.,[&](double actual){
            double t=m.nominal(actual);
            return (board()+rib()+wicker()+.21*edge(hand.noise())*std::exp(-t/.0036))*window(t,.20,.0007,.023);
        });
    }
    void call(double at,double amount,double pan){
        // Breath at the edges, an irregular glottal closure and changing
        // vowel poles. There is no vibrato oscillator or repeated syllable.
        constexpr double length=.62;
        Random hand(0x11ca11),cycle(0x11ca12);
        Low breath(4200.),bottom(190.),far(2980.),drift(6.7),grain(37.);
        Band open(733.,4.1),middle(1437.,5.7),high(2570.,6.1);
        double phase=.21,prior=0,jitter=0,shimmer=1.;
        Track voice(samples(m.at(length)));
        for(int j=0;j<int(voice.size());j++){
            double t=m.nominal(j*dt),wandering=drift(hand.noise());
            double f=(224.+35.*rise(.025,.17,t)-47.*rise(.21,.52,t))*(1.+jitter+.14*wandering);
            double old=phase;phase+=f*dt;
            if(int(old)!=int(phase)){jitter=cycle.between(-.016,.016);shimmer=cycle.between(.90,1.07);}
            double p=phase-floor(phase),quotient=.56+.055*rise(.10,.47,t);
            double glottis=p<quotient?sq(sin(pi*p/quotient)):0.;
            double closure=(glottis-prior)/(tau*f*dt);prior=glottis;
            double n=hand.noise(),air=breath(n)-.83*bottom(n);
            double voiced=window(t,length,.055,.13)*(1.-.20*std::exp(-sq((t-.275)/.031)));
            double aspiration=(.080+.28*(1.-rise(.02,.095,t))+.16*rise(.44,.59,t))*air;
            double excitation=.74*closure*shimmer+.24*air*(.6+6.*std::abs(grain(n)));
            double formants=.93*open(excitation)+.67*middle(excitation)+.19*high(excitation);
            double y=far((formants+aspiration)*voiced)*amount;
            voice[j].add(y*sqrt(1.-.84*pan),y*sqrt(1.+.84*pan));
        }
        // Two quiet returns from the quay walls, losing their upper edge.
        Track dry=voice;Low echoL(1490.),echoR(1360.);
        for(int j=0;j<int(voice.size());j++){
            if(j>=samples(.083))voice[j].add(echoL(dry[j-samples(.083)].r)*.13,echoR(dry[j-samples(.083)].l)*.11);
            if(j>=samples(.161))voice[j].add(dry[j-samples(.161)].l*.036,dry[j-samples(.161)].r*.049);
        }
        m.place(voice,m.at(at),1.,Bus::World);
    }
};

inline void people(Mix&m){
    HumanDetail h{m};Texture clothes(m);
    if(m.use("world")){
        h.step(57.085,.0025,.06,0x115701,true,Bus::World);
        h.step(57.365,.0027,.03,0x115702,true,Bus::World);
        h.call(57.515,.024,.02);
        // The small foot catches; the basket reaches the planks at 58 exactly.
        h.step(57.750,.0018,.08,0x115703,true,Bus::World);
        h.step(57.814,.0010,.06,0x115704,true,Bus::World);
        h.wood(58.000,.019,.035,0x115800);
        clothes.linen(58.018,.30,.0042,.02,Bus::World);
        h.step(58.240,.0036,-.015,0x115824,true,Bus::World);
        clothes.linen(58.50,.86,.0042,-.06,Bus::World);
        h.wood(58.790,.0039,-.09,0x115879);
        const double times[]={59.538,59.817,60.131,60.435,60.749,61.056};
        const double weights[]={.93,1.08,.96,1.04,.91,1.07};
        for(int k=0;k<6;k++){
            double q=k/5.;
            h.step(times[k],(.0084+.0067*q)*weights[k],-.14-.42*q,0x115900+k,true,Bus::World);
        }
        clothes.linen(60.83,.39,.0040,-.52,Bus::World);
        // Sandals arrest the remaining momentum on the end boards. The
        // outstretched hand closes on air; there is no contact with the boat.
        h.step(61.335,.0172,-.62,0x116134,true,Bus::World);
        h.step(61.536,.0112,-.69,0x116154,true,Bus::World);
        clothes.linen(61.76,.61,.0024,-.79,Bus::World);
    }
    if(m.use("close")){
        const double times[]={65.17,65.47,65.79,66.10,66.43,66.77};
        const double amounts[]={.0047,.0062,.0072,.0078,.0069,.0042};
        for(int k=0;k<6;k++)h.step(times[k],amounts[k]*1.6,.52-1.12*k/5.,0x116500+k,false,Bus::Close);
        clothes.linen(65.94,.37,.0018,-.02,Bus::Close);
    }
}
