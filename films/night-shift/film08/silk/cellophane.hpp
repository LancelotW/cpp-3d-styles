#pragma once
#include "audio.hpp"
#include "cadence.hpp"
#include "sheet.hpp"

// Keep the accepted source byte for byte, including its original random
// history. The optional baseline generator is an audit aid, not an audio file.
#define Cellophane AcceptedCellophane
#define wrapper acceptedWrapper
#include "accepted_cellophane.hpp"
#undef wrapper
#undef Cellophane

struct Cellophane {
    Mix& m; Random hand{0x6a616465666f696cULL};
    void buckle(double at,double v,double tension,double pan,uint64_t seed){
        SugarPaper{m}.small(at,v,tension,pan,seed);
    }
    void fold(double at,double len,double v,double tension=1.,double pan=.12,int flourish=0){
        const uint64_t a=hand.bits(),b=hand.bits();
        SugarPaper{m}.move(at,len,v,tension,pan,b^(a<<17),flourish);
    }
    void silk(double at,double len,double v,uint64_t seed){
        Random r(seed);Low down(1450.),low(260.);Band weave(800.,.64);
        m.source(m.picture.at(at),len,-.025,.0042*v,Bus::Studio,.035,[&](double t){
            double n=r.noise(),y=down(n);return (y-.80*low(y)+.5*weave(n))*window(t,len,.055,.11)*(.55+.45*sq(wave(5.4*t+.17)));
        });
    }
    void snap(double at,double v){
        const uint64_t a=hand.bits(),b=hand.bits(),c=hand.bits();
        SugarPaper{m}.free(at,v,a,b,c);
    }
    void sweet(double at,double v){
        // Her palm receives the weight first. The rebound turns the
        // bright cut edge towards us for the small answering glass tap.
        bool landing=std::abs(at-ConcertoScore::sweetLanding)<.0001;
        Random r(hand.bits());
        Mode body(landing?1270.:1394.,.010,.28),edge(3430.,.006,.17),
             shine(6520.,.0029,.075),pad(316.,.008,.34);
        Low touch(6400.),hush(1550.);
        Band glove(780.,.84);
        m.source(m.picture.at(at),.11,.015,.021*v,Bus::Studio,.19,[&](double t){
            double n=r.noise();
            double weight=landing?2.34:.56;
            double cloth=(.47*hush(n)+.69*glove(n))*std::exp(-t/.0104);
            double contact=(cloth+pad())*weight;
            double sugar=body()+edge()+shine()+.37*touch(n)*std::exp(-t/.0018);
            return (contact+sugar)*window(t,.11,.00016,.035);
        });
    }
    void bag(double at,double len,double v,uint64_t seed){
        if(std::abs(at-ConcertoScore::bagCrinkle)<.0001)SugarPaper{m}.lift(at,seed^19451);
        SugarPaper{m}.packet(at,len,v,seed);
    }
};

inline void wrapper(Mix&m){
    if(getenv("SILK_ACCEPTED")){acceptedWrapper(m);return;}

    if(!m.use("wrapper"))return;
    Cellophane c{m};
    c.silk(6.48,.115,.32,30001);
    c.fold(6.58,.29,1.20,1.,.13,1);c.buckle(7.13,.92,1.07,.13,30002);
    c.buckle(8.86,.20,1.18,.11,30003);
    c.fold(14.52,.11,.66,1.05,.13);c.fold(15.,.10,.73,.96,.12);c.fold(15.50,.13,.81,1.08,.12);
    c.fold(16.67,.31,1.45,.88,.12,2);
    // One uncomfortably long squeeze, incrementally dying into the pause.
    c.fold(22.40,.33,1.15,.92,.08,1);c.fold(22.72,.29,.78,.88,.06,1);
    c.fold(23.03,.22,.43,1.05,.08);c.buckle(23.36,.18,1.1,.10,30004);
    c.buckle(25.36,.34,1.22,.12,30005);
    c.silk(34.75,.72,.68,30006);
    // Four bars, wholly unaccompanied: attack, release, rests and swagger.
    c.fold(40.0,.16,1.05,.89,.10);
    c.buckle(40.5,.73,1.22,.12,31001);
    c.fold(41.0,.22,.94,1.02,.12,1);
    c.snap(41.5,.48);
    c.buckle(42.25,.55,1.24,.10,31002);c.buckle(42.292,.26,1.06,.10,31003);
    c.fold(42.5,.23,1.15,.91,.06,1);
    c.fold(43.0,.23,1.19,1.03,-.03,1);
    c.fold(43.5,.105,.81,1.12,-.07);
    c.buckle(43.75,.73,1.25,-.06,31004);
    c.fold(44.,.29,1.20,.87,-.10,2);
    c.fold(44.5,.115,.84,1.16,-.07);
    c.fold(45.,.28,1.29,.98,-.04,2);
    c.fold(45.5,.26,1.34,1.16,.07,1);
    // The orchestra now recognises her vocabulary and races beside it.
    for(int q=0;q<12;q++){
        double at=46.+q/3.;
        if(q%3==0)c.fold(at,.14,.80+q*.024,.94,.10,1);
        else c.buckle(at,.57+q*.017,1.11+.05*(q%2),.11,32000+q*97);
    }
    for(int q=0;q<4;q++)c.fold(50.+q/3.,.15,1.06+.12*q,1.02,.08,1);
    // The primary trill accents match the wrapper rig's odd local frames;
    // secondary alternations fall between, not on a reused crackle loop.
    for(int q=0;q<15;q++){
        double at=51.208333333+q/12.;
        if(at>52.4)break;
        double v=(q%2==0?1.12:.59)*(1.+q*.021);
        if(q%2==0)c.fold(at,q==14?.022:.050,v*.70,.94,.065,0);
        else c.buckle(at,v,1.22,.095,33000+q*151);
    }
    c.snap(ConcertoScore::wrapperSnap,1.15);
    c.sweet(ConcertoScore::sweetLanding,.30);c.sweet(ConcertoScore::sweetTap,.85);
    c.bag(ConcertoScore::bagCrinkle,.47,.91,34001);
    c.bag(ConcertoScore::bagCrump,.63,1.30,34002);
    c.fold(ConcertoScore::finalOffbeat,.095,.62,1.17,.12);
}
