#pragma once
#include "audio.hpp"

struct Hands {
    Mix &m;Random fingers{0x726f6f6d6f776eULL};
    void vessel(double at,double midi,double v,double held=.72,double pan=.12,bool deep=false){
        m.note(at,deep?"deep vessel":"vessel",midi,v,held);
        // One hand cups the opening while the other strikes the shoulder.
        // The brief squeeze at the mouth relaxes into the written pitch.
        // Surface chatter and the stopping hand are pitched independently.
        const double f=hz(midi)*std::exp2(fingers.between(-1.7,1.7)/1200.);
        Random contact(fingers.bits());vector<Mode> modes;
        const double power=fingers.between(.96,1.04),wall=contact.between(.982,1.023);
        const double bend=contact.between(.010,.026),relax=deep?.043:.024;
        const double riseTime=(deep?.008:.0035)*contact.between(.76,1.33);
        double phase=.006;
        modes.emplace_back(f*2.173*wall,held*.232,.33*fingers.between(.78,1.18),.13);
        modes.emplace_back(f*3.723/wall,held*.114,.179*fingers.between(.81,1.23),-.09);
        modes.emplace_back(f*5.143*wall,held*.068,.079*fingers.between(.76,1.22),.21);
        modes.emplace_back(f*contact.between(1.003,1.009),held*.61,.20,.12);
        modes.emplace_back(f*2.006,held*.36,.118,.08);
        modes.emplace_back(f*4.457/wall,held*.049,-.064,.16);
        Band mouth(deep?269.:726.,1.72),touch(1460.,1.1),knuckle(382.,1.33),wood(1940.,2.13);
        Low round(deep?1820.:3680.),rub(1150.);
        const double len=deep?held*2.7+.14:held+.39;
        const double release=contact.between(.058,.088),heel=contact.between(.004,.012);
        double damping=1.;
        m.source(at,len,pan,(deep?.085:.071)*v,Bus::Music,deep?.14:.178,[&](double t){
            double y=0;for(auto &mode:modes)y+=mode();
            phase+=f*dt*(1.+bend*std::exp(-t/relax));
            double note=.89*power*wave(phase)*std::exp(-t/(held*.71));
            double n=contact.noise(),press=n*(std::exp(-t/.016)+.46*std::exp(-sq((t-heel)/.005)));
            double knock=.96*mouth(press)+.73*knuckle(press)+.54*touch(press)
                        +.60*wood(n)*std::exp(-t/.0043);
            double hand=rub(n)*std::exp(-sq((t-held)/.028))*.052;
            if(!deep&&t>held)damping*=std::exp(-dt/release);
            return round((note+y)*smooth(t/riseTime)+(knock+hand)*smooth(t/.00085))
                  *damping*smooth((len-t)/.12);
        });
    }
    void skin(double at,double midi,double v,double pan=-.16,bool mute=false){
        m.note(at,mute?"muted membrane":"membrane",midi,v,.125);
        const double f=hz(midi)*fingers.between(.992,1.008),life=(mute?.065:.125)*fingers.between(.90,1.12);
        Random r(fingers.bits());vector<Mode> modes;
        const double ratios[]={1.,1.593,2.136,2.296,2.653,2.918,3.50};
        const double weight[]={1.,.39,.24,-.17,.13,-.095,.064};
        for(int j=0;j<7;j++)modes.emplace_back(f*ratios[j],life/(1.+j*.39),weight[j],fingers.between(-.12,.12));
        Band pad(1780.,.8);Low round(3200.);double len=mute?.27:.52;
        m.source(at,len,pan,.071*v,Bus::Music,.075,[&](double t){
            double y=0;for(auto &x:modes)y+=x();
            return round(y+.39*pad(r.noise())*std::exp(-t*295.))*smooth(t/.0018)*smooth((len-t)/.07);
        });
    }
    void rim(double at,double v,double pan=.18,bool brush=false){
        m.note(at,brush?"brushed rim":"rim",-1,v,.07);
        Random r(fingers.bits());Mode a(733.,.006,.7,.07),b(1789.,.003,-.36,.17),c(3180.,.0016,.18,-.11);
        Band finger(2480.,.7);Low soft(5200.);double len=brush?.10:.07;
        m.source(at,len,pan,.039*v,Bus::Music,.045,[&](double t){
            double friction=brush?.18*finger(r.noise())*std::exp(-t*59.):.20*finger(r.noise())*std::exp(-t*570.);
            return soft(a()+b()+c()+friction)*smooth(t/.0006)*smooth((len-t)/.018);
        });
    }
    void roll(double at,double v,double pan){
        const double offsets[]={0.,.021,.045,.078};
        for(int j=0;j<4;j++)rim(at+offsets[j]+fingers.between(-.001,.002),v*(1.-j*.15),pan+(j-1.5)*.018,true);
    }
};
