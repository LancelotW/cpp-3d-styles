#pragma once
#include "accepted_bread.hpp"

struct BuriedTime {
    Mix&m;
    void plaster(double at,double amount,double pan,uint64_t seed){
        Random hand(seed);Low edge(5300.),body(820.);Mode chip(1763.,.0028,.085),dust(3421.,.0015,.047);
        m.source(m.at(at),m.at(.087),pan,amount,Bus::Close,.19,[&](double actual){
            double t=m.nominal(actual),n=hand.noise();
            return (chip()+dust()+(.43*edge(n)+.16*body(n))*std::exp(-t/.0029))*window(t,.087,.00022,.017);
        });
    }
    void air(double at,double len,double amount,double pan,uint64_t seed,bool winter=false){
        Random hand(seed),motion(seed+71);Low low(winter?280.:640.),bottom(54.),upper(winter?850.:1840.),gust(8.1);Band seam(winter?533.:1230.,.73);
        m.source(m.at(at),m.at(len),pan,amount,Bus::World,0.,[&](double actual){
            double t=m.nominal(actual),n=hand.noise(),g=gust(motion.noise());
            double x=low(n)-.86*bottom(n)+.14*upper(n)+.06*seam(n);
            double shape=window(t,len,min(.13,len*.27),min(.21,len*.28));
            return x*shape*(.43+.57*sq(sin(pi*t/len)))*(1.+3.*g);
        });
    }
    void rain(double at,double len,double amount,uint64_t seed,bool roof=false){
        Random schedule(seed);
        int count=int(len*(roof?121.:157.));
        for(int k=0;k<count;k++){
            double q=schedule.unit(),when=at+len*q,life=schedule.between(.012,.033);
            double f=schedule.between(roof?630.:890.,roof?2180.:2980.);
            double level=amount*schedule.between(.35,1.)*(.37+.63*sin(pi*q));
            double pan=schedule.between(-.63,.63);
            Random drop(schedule.bits());Low splash(6100.),body(1460.);Mode stone(f,life*.13,.015),ring(f*1.713,life*.07,.006);
            m.source(m.at(when),m.at(life),pan,level,Bus::World,0.,[&](double actual){
                double t=m.nominal(actual),n=drop.noise();
                return (stone()+ring()+(.67*splash(n)+.08*body(n))*exp(-t/(life*.13)))*window(t,life,.00018,.003);
            });
        }
    }
    void summer(double at,double len,double amount){
        Random hand(0x11a570),envelope(0x11a571);Low edge(6800.),bottom(3200.),gust(16.);
        Band insects(4540.,1.9),grass(2180.,.68);
        m.source(m.at(at),m.at(len),.38,amount,Bus::World,0.,[&](double actual){
            double t=m.nominal(actual),n=hand.noise(),flutter=gust(envelope.noise());
            double beat=.30+.70*sq(sin(tau*(173.*t+flutter*.27)));
            double x=.47*(edge(n)-bottom(n))+.34*insects(n)+.11*grass(n);
            return x*beat*window(t,len,.21,.25)*(.63+.37*sq(sin(t*8.7+.6)));
        });
    }
    void leaf(double at,double len,double amount,double pan,uint64_t seed){
        Random hand(seed),motion(seed+721);Low top(5400.),bottom(670.),pressure(26.);Band veins(2310.,.81);double crinkle=0;
        m.source(m.at(at),m.at(len),pan,amount,Bus::World,0.,[&](double actual){
            double t=m.nominal(actual),p=clamp(.41+4.*pressure(motion.noise()),.06,.95);
            crinkle*=.63;
            if(hand.unit()<dt*(130.+1100.*p))crinkle+=hand.noise();
            double x=top(crinkle)-.74*bottom(crinkle)+.24*veins(crinkle);
            return x*p*window(t,len,.025,min(.13,len*.3));
        });
    }
    void builder(double at,double amount,double pan,uint64_t seed){
        Random hand(seed);Low stone(1400.);Mode mass(173.,.021,.17),edge(617.,.009,.064),tool(2213.,.008,.012);
        m.source(m.at(at),m.at(.19),pan,amount,Bus::World,0.,[&](double actual){
            double t=m.nominal(actual);
            return (mass()+edge()+tool()+.13*stone(hand.noise())*exp(-t/.0034))*window(t,.19,.0011,.041);
        });
    }
    void chisel(double at){
        Random hand(0x11c415e1);Low contact(6200.);Mode steel(2767.,.0115,.12),edge(4381.,.006,.067),bright(6841.,.003,.025),stone(1189.,.0035,.052);
        m.source(m.at(at),m.at(.14),-.12,.014,Bus::Close,.15,[&](double actual){
            double t=m.nominal(actual);
            return (steel()+edge()+bright()+stone()+.32*contact(hand.noise())*exp(-t/.0018))*window(t,.14,.00024,.021);
        });
    }
    void scratch(double at,double len){
        Random hand(0x115c4a7),load(0x115c4a8);Low top(3910.),bottom(570.),motion(31.);Band edge(1760.,.78),rock(719.,.68);double chips=0,stick=0;
        m.source(m.at(at),m.at(len),-.09,.014,Bus::Close,.12,[&](double actual){
            double t=m.nominal(actual),p=clamp(.45+5.*motion(load.noise()),.07,.97),n=hand.noise();
            chips*=.51;if(hand.unit()<dt*(160.+580.*p))chips+=hand.noise();
            stick=.84*stick+.16*n;
            double contour=window(t,len,.038,.08)*(1.-.59*exp(-sq((t-.27)/.037)));
            return contour*p*(.26*(top(n)-.87*bottom(n))+.47*edge(chips)+.22*rock(stick));
        });
    }
};

inline void burialAndCenturies(Mix&m){
    BuriedTime earth{m};Texture f(m);
    if(m.use("close")){
        // Keep the original tile material, moving only its 10 ms spotting
        // offset. Its original serial is fixed by the unaltered bread score.
        Texture oldTile(m),newTile(m);oldTile.serial=newTile.serial=11010;
        oldTile.clay(69.28,-.115,-.43,true);newTile.clay(69.29,.115,-.43,true);
        f.grains(69.291,.095,.0034,-.31,Bus::Close,0x116929,1.6,.16);
        // The little pull-along horse only travels 1.7 cm. Keep its intact
        // ceramic contacts small among the falling plaster, not a sting.
        Texture toy(m);toy.serial=0x1169648;
        toy.wood(69.339,.0024,-.40,true);
        toy.clay(69.648,.0135,-.33,false);
        toy.clay(69.762,.0043,-.32,false);
        earth.plaster(80.74,.031,-.49,0x118074);
        f.grains(81.72,1.04,.0094,-.48,Bus::Close,0x118172,1.5,.15);
        // A few close grains remain as the camera begins to leave the room.
        f.grains(85.21,1.06,.0052,-.05,Bus::Close,0x118521,1.92,.10);
        f.fibre(87.34,.61,.0017,.08,Bus::Close,false,.05,0x118734);
        f.fibre(94.09,.54,.0018,-.03,Bus::Close,false,.05,0x119409);
        earth.chisel(95.25);earth.scratch(95.62,.63);
        f.grains(96.33,.57,.0061,-.08,Bus::Close,0x119633,1.63,.13);
    }
    if(m.use("world")){
        earth.air(81.28,.59,.012,-.69,0x118128);
        // Four compressed seasonal textures; no clock, caption sting or
        // new melodic phrase tells the viewer how much time has elapsed.
        earth.rain(88.03,1.27,.0066,0x118803);
        earth.air(88.27,.74,.0033,-.31,0x118827);
        earth.summer(89.22,1.41,.0019);
        earth.leaf(90.55,.57,.0055,-.48,0x119066);
        earth.leaf(91.02,.66,.0046,.28,0x119108);
        earth.leaf(91.35,.47,.0031,.53,0x119139);
        earth.air(91.97,1.26,.011,.14,0x119197,true);
        earth.builder(92.57,.0016,-.19,0x119257);
        earth.builder(92.93,.0010,.24,0x119293);
        // A last wet season passes a new roof, not the old ground surface.
        earth.rain(93.17,.76,.0051,0x119335,true);
        const double years[]={88.93,89.66,90.83,92.15,93.42};
        for(int k=0;k<5;k++){
            double pan=-.40+.17*k,level=.0030+.0003*k;
            earth.builder(years[k],level,pan,0x11b0000+k);
            earth.builder(years[k]+.091+.011*k,level*.47,-pan*.6,0x11b1000+k);
        }
    }
}
