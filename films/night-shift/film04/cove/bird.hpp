#pragma once
#include "materials.hpp"
#include <iterator>

struct Shorebird {
    Mix&m;
    // Thick leading edge, then the wing opens into primaries. Their
    // openings travel across the frame and are out of phase with the
    // pressure peak. Recovery sits behind the chest instead of buzzing.
    void wing(double crest,double v,double pan,double length=.47){
        Random feather(0x66656174686572ULL+uint64_t(crest*48000.));
        double dir=pan<.32?1.:-1.;
        for(int stroke:{0,1}){
            Random r(feather.bits()),hand(feather.bits());
            const double d=length*(stroke?.64:.90);
            const double off=stroke?.245*length:-.37*length;
            const double pos=pan+dir*(stroke?.19:-.073);
            Low body(stroke?520.:338.),bed(77.),edge(1340.),speed(19.),soft(927.);
            Band chest(stroke?314.:189.,.94),quill(stroke?818.:662.,.88);
            m.source(crest+off,d,pos,.055*v*(stroke?.34:1.),Bus::Studio,0.,[&](double t){
                const double u=t/d,peak=stroke?.39:.415;
                double load=std::exp(-sq((u-peak)/(u<peak?.236:.268)));
                double p=clamp(.77+5.9*speed(hand.noise()),.46,1.11);
                double n=r.noise(),a=body(n),b=edge(n);
                double y=1.5*(a-.93*bed(n))+.68*chest(n)+.12*quill(n)+.077*(b-a);
                return soft(y)*window(t,d,d*.18,d*.28)*load*p;
            });
        }
        for(int j=0;j<7;j++){
            Random r(feather.bits());double u=j/6.;
            double start=crest+length*(-.19+.355*u+feather.between(-.017,.017));
            double len=length*feather.between(.18,.36),f=feather.between(681.,1556.);
            double pos=pan+dir*(u-.41)*.47,force=feather.between(.52,1.22);
            Low veil(2380.),tail(454.);Band tip(f,2.3);
            m.source(start,len,pos,.010*v*force,Bus::Studio,0.,[&](double t){
                double n=r.noise(),q=std::sin(pi*t/len);
                return veil(.70*tip(n)+.22*tail(n))*q*q*window(t,len,.011,.023);
            });
        }
    }
    void billAir(double at,double v,double pan,double length=.165){
        Random r(0x62696c6c616972ULL+uint64_t(at*48000));
        Low high(1820.),low(398.),soft(2830.);Band edge(1130.,1.4);
        m.source(at,length,pan,.019*v,Bus::Studio,0.,[&](double t){
            double u=t/length,n=r.noise(),a=high(n);
            double pass=std::exp(-sq((u-.72)/.256));
            return soft(a-.83*low(a)+.59*edge(n))*pass*window(t,length,.04,.025);
        });
    }
    void sandSnap(double at,double pan){
        Random r(0x73616e6462696c6cULL);Low grain(4200.),body(830.);Band edge(2470.,.81);
        Mode bone(1167.,.0031,.18,.09);
        Materials contact{m};contact.toe(at,.67,pan,1.38);
        m.source(m.picture.at(at),m.picture.at(.095),pan,.048,Bus::Studio,0.,[&](double seconds){
            double t=seconds,n=r.noise();
            return (bone()+(.61*grain(n)+.43*body(n)+.26*edge(n))*std::exp(-t/.0041))*window(t,.095,.0003,.028);
        });
        // Separate grains, thrown briefly across the little traveller's path.
        Random grains(0x71756172747aULL);
        for(int j=0;j<24;j++){
            double offset=grains.between(.004,.175),f=grains.between(1390.,6200.),level=grains.between(.32,.86)*(1.-offset*3.2);
            double position=clamp(pan+grains.between(-.26,.73),-.92,.92);
            Random chip(grains.bits());Mode a(f,grains.between(.0012,.0027),.26,.06),b(f*.711,.002,-.17,.12);Low dust(7300.);
            m.source(m.picture.at(at+offset),m.picture.at(.036),position,.014*level,Bus::Studio,0.,[&](double seconds){
                double t=seconds;
                return dust(a()+b()+.37*chip.noise()*std::exp(-t/.0014))*window(t,.036,.00015,.012);
            });
        }
    }
    void pinch(double at,double pan,double strength=1.){
        Random r(0x70696e6368ULL);Mode a(1490.,.0047,.24,.12),b(3140.,.0018,-.16,.07);Low horn(5400.);
        m.source(m.picture.at(at),m.picture.at(.065),pan,.027*strength,Bus::Studio,0.,[&](double seconds){
            double t=seconds;
            return horn(a()+b()+.40*r.noise()*std::exp(-t/.0012))*window(t,.065,.00025,.019);
        });
    }
};
