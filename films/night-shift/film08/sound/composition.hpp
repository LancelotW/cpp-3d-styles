#pragma once
#include "instruments.hpp"
#include "cadence.hpp"

inline void compose(Mix&m){
    if(!m.use("music"))return;
    Orchestra o{m};
    struct N{double q,n,len,v;};
    // Quarter-note positions in four original 3/4 bars. The final F sharp
    // asks for G; the first two interventions deny that ending.
    const N theme[]={
        {0,67,.95,1.12},{1,71,.43,.92},{1.5,74,.43,.96},{2,72,.92,.99},
        {3,71,1.43,1.03},{4.5,69,.43,.84},{5,67,.91,.91},
        {6,69,.92,1.03},{7,72,.43,.93},{7.5,76,.43,1.00},{8,74,.92,1.02},
        {9,72,.92,1.07},{10,71,.43,.92},{10.5,69,.43,.88},{11,66,.94,.98}
    };
    auto melody=[&](double start,double beat,double end,double energy,bool finalVariation){
        vector<Orchestra::BowNote> line;
        for(const auto&n:theme){
            double t=start+n.q*beat;if(t>=end-.0001)continue;
            if(finalVariation&&n.q>=9)break;
            double note=n.n;
            double hold=min(n.len*beat,end-t-.010);
            if(hold>.02)line.push_back({t-start,note,hold,n.v*energy});
        }
        o.leadLine(start,(finalVariation?53.:end)-start,line);
        if(finalVariation){
            // Two separate, crisp bow strokes: A4, F sharp 4, then the rest.
            // Releasing the preceding string prevents a false pitch chirp.
            o.section(53.,69,.135,1.12,0);
            o.section(53.166666667,66,.145,1.02,0);
        }
    };
    struct H{double bass,low,a,b;};
    const H harmony[]={{43,55,59,62},{40,55,59,64},{45,57,60,64},{38,54,60,62}};
    auto accompaniment=[&](double start,double beat,double end,double energy){
        for(int bar=0;bar<4;bar++){
            const auto&h=harmony[bar];double t=start+bar*3*beat;
            if(t>=end)break;
            o.pizz(t,h.bass-12,min(.62*beat,end-t),energy*.78,-.02);
            o.section(t,h.bass,min(.72*beat,end-t),energy*.40,2);
            for(int k=1;k<=2;k++){
                double s=t+k*beat;if(s>=end-.008)continue;
                o.string(s,h.a,min(.40*beat,end-s-.008),energy*.81,.24,1);
                o.string(s+.005,h.b,min(.39*beat,end-s-.013),energy*.69,.35,1);
                o.string(s+.003,h.low,min(.39*beat,end-s-.012),energy*.46,.08,2);
            }
            if(t+beat*.10<end){
                double hlen=min(beat*1.62,end-t-.02);
                o.reed(t+.012,h.low,hlen,energy*.58,.12);
                if(bar==1||bar==2)o.flute(t+.010,h.b+12,hlen,energy*.47,-.03);
            }
        }
    };
    melody(0,.5,6.,1.,false);accompaniment(0,.5,6.,1.);
    melody(14,.5,16.5,.91,false);accompaniment(14,.5,16.5,.90);
    // The entire 40–46 cadenza belongs to actual cellophane alone.
    melody(46,1./3.,50.,1.05,false);accompaniment(46,1./3.,50.,1.03);
    melody(50,1./3.,53.333333333,1.20,true);accompaniment(50,1./3.,53.333333333,1.13);
    // Four visible harp rises; the bass and cello remain independent.
    const double harpAt[]={0,3,46,48};
    for(int run=0;run<4;run++){
        const double g[]={55,59,62,67},a[]={57,60,64,69};
        for(int j=0;j<4;j++)o.pizz(harpAt[run]+j*(run<2?.044:.030),(run%2?a:g)[j],.70,.38,-.32,true);
    }
    // A cadential silence for the tiny sweet. At 54 the long-denied G arrives.
    o.section(54,79,.69,1.03,0);
    o.section(54,71,.66,.78,1);o.section(54,62,.67,.78,2);
    o.string(54,67,.68,.81,-.12,1);o.string(54,55,.68,.75,.18,2);
    o.pizz(54,31,.72,1.13,-.01);o.flute(54,79,.65,.72,-.05);o.reed(54,55,.65,.75,.15);
    const double finalHarp[]={55,62,67,71,74,79};
    for(int j=0;j<6;j++)o.pizz(54+j*.018,finalHarp[j],.73,.30,-.31,true);
    o.kettle(46,43,.48);o.kettle(54,43,.70);o.cymbal(54,.72);
    // A discreet orchestral wink on the title's final little offbeat.
    o.pizz(70.25,55,.18,.26,-.08);o.pizz(70.25,71,.16,.18,.17);o.pizz(70.25,74,.15,.15,.27);
}
