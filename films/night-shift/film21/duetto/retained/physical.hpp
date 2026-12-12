#pragma once
#include "audio.hpp"

namespace physical {
inline void cloth(Mix& m,double at,double len,double strength,double pan,uint64_t seed){
    Random r(seed);Band weave(390,.76),pile(970,.88);Low soft(1550.),movement(23.);
    m.source(at,len,pan,.0052*strength,Bus::Foley,.035,[&](double t){
        double u=t/len,n=r.noise(),pressure=.58+.22*sin(tau*2.2*u)+.12*sin(tau*5.1*u+.7);
        double grains=.64+.36*clamp(movement(r.noise())*11.+.5);
        return soft(.36*norm(weave,n)+.045*norm(pile,n))*pressure*grains*window(t,len,min(.035,len*.25),min(.065,len*.30));
    });
}
inline void clothFlap(Mix& m,double at,double strength,double pan,uint64_t seed){
    Random r(seed);Mode a(112,.022,.54),b(246,.015,.27,.4),c(570,.008,.10);Low top(1700.);Band pile(840,.71);
    m.source(at,.17,pan,.026*strength,Bus::Foley,.035,[&](double t){
        double grain=.13*norm(pile,r.noise())*exp(-t/.015);
        return top(a()+b()+c()+grain)*smooth(t/.003)*smooth((.17-t)/.025);
    });
}
inline void shoe(Mix& m,double at,double strength,double pan,uint64_t seed,bool left=false){
    Random r(seed);double variation=r.between(.96,1.04);
    Mode heel((left?143:158)*variation,.011,.34,pi*.5),sole(338*variation,.008,.17,.8),edge(1480*variation,.0037,.27,.4),tile(2730,.0021,.095,.5);
    Band grit(1090,.77);Low top(4300.);
    m.source(at,.15,pan,.038*strength,Bus::Foley,.075,[&](double t){
        double contact=.16*norm(grit,r.noise())*exp(-t/.0034);
        return top(heel()+sole()+edge()+tile()+contact)*smooth(t/.00065)*smooth((.15-t)/.022);
    });
}
inline void bare(Mix& m,double at,double strength,double pan,uint64_t seed,bool steel=false){
    Random r(seed);Mode heel(steel?210:134,.010,.36,pi*.5),skin(379,.006,.14,.5),tap(steel?1190:740,.004,.15,.8);
    Mode rung1(578,.046,steel?.13:0),rung2(1483,.023,steel?.070:0),rung3(2842,.012,steel?.025:0);
    Band wet(1540,.72);Low top(3600.);
    m.source(at,.22,pan,.030*strength,Bus::Foley,steel?.09:.055,[&](double t){
        double tack=.14*norm(wet,r.noise())*exp(-t/.004);
        return top(heel()+skin()+tap()+rung1()+rung2()+rung3()+tack)*smooth(t/.0011)*smooth((.22-t)/.025);
    });
}
inline void squeak(Mix& m,double at,double len,double strength,double pan,uint64_t seed,bool cap=false){
    Random r(seed);Low rough(97.),warm(4900.);double phase=r.unit();
    double base=cap?1470.:960.;
    m.source(at,len,pan,(cap?.026:.021)*strength,Bus::Foley,.032,[&](double t){
        double u=t/len,slip=rough(r.noise())*5.;
        double f=base*(1.-.065*u+.018*sin(pi*u)+.10*slip);
        phase+=f*dt;
        double pulse=.57*wave(phase)+.25*wave(2*phase+.12)+.13*wave(3*phase+.29)+.045*wave(5*phase);
        double chatter=.80+.20*wave((cap?72.:51.)*t+.12);
        double e=window(t,len,.005,.012)*(1.-.34*u);
        return warm(pulse)*e*chatter;
    });
}
inline void capKiss(Mix& m,double kiss,double pan){
    // Identical pressure and release every time; the cap, not an exaggerated mouth smack.
    Mode a(282,.008,.24,pi*.5),b(681,.004,.11,.8),c(1517,.0028,.07);Low warm(2800.);
    m.source(kiss-.012,.10,pan,.024,Bus::Foley,.025,[&](double t){return warm(a()+b()+c())*smooth(t/.0015)*smooth((.10-t)/.02);});
    squeak(m,kiss+.115,.052,.66,pan,216110,true);
    Mode pressure(411,.007,.32),release(972,.0035,.13);
    m.source(kiss+.29,.072,pan,.0035,Bus::Foley,.018,[&](double t){return (pressure()+release())*smooth(t/.0015)*smooth((.072-t)/.02);});
}
inline void ceremony(Mix& m,double kiss){
    const double pan=.06;
    cloth(m,kiss-2.78,.38,.24,-.12,210010);
    cloth(m,kiss-2.33,.31,.48,.12,210011);
    clothFlap(m,kiss-2.01,.53,.03,210012);
    cloth(m,kiss-1.90,.22,.22,.03,210013);
    bare(m,kiss-1.87,.57,-.08,210021);bare(m,kiss-1.28,.63,-.055,210022);bare(m,kiss-.78,.44,-.02,210023);
    cloth(m,kiss-1.28,.45,.46,.08,210014);
    clothFlap(m,kiss-.64,.62,-.06,210015);clothFlap(m,kiss-.39,.56,.13,210016);
    cloth(m,kiss-.28,.15,.17,.08,210017);
    capKiss(m,kiss,pan);
}
inline void enamel(Mix& m,double at,double strength){
    Mode a(1880,.017,.62),b(3665,.009,.26),c(6201,.004,.08);Low top(5400.);
    m.source(at,.12,.30,.019*strength,Bus::Foley,.055,[&](double t){return top(a()+b()+c())*smooth(t/.0007)*smooth((.12-t)/.02);});
}
inline void whistle(Mix& m,double at,double len,double strength,double pan,uint64_t seed){
    Random r(seed);Low drift(31.),front(7600.);Band air(5200,.9);double phase=r.unit(),pea=0;
    m.source(at,len,pan,.050*strength,Bus::World,.12,[&](double t){
        double u=t/len,flutter=drift(r.noise())*11.;
        double pressure=window(t,len,.021,.035)*(1.-.10*u);
        pea+=(42.+8.*sin(tau*.73*t)+flutter)*dt;
        double f=2820.+90.*smooth(t/.018)-55.*u+15.*flutter+21.*wave(pea);
        phase+=f*dt;
        double tone=.77*wave(phase)+.15*wave(2*phase+.11)+.045*wave(3*phase+.31);
        double body=(.79+.21*wave(pea))*tone+.010*norm(air,r.noise());
        return front(body)*pressure;
    });
}
inline void bubble(Mix& m,double at,double length,double frequency,double strength,double pan,uint64_t seed,bool submerged=false){
    Random r(seed);double phase=r.unit();Low warm(submerged?2100.:5700.);
    m.source(at,length,pan,.018*strength,Bus::World,.04,[&](double t){
        double f=frequency*(1.+.080*(1.-exp(-t/.014)));
        phase+=f*dt;double e=exp(-t/(length*.17))*smooth(t/.0015)*smooth((length-t)/.018);
        return warm(wave(phase)+.24*wave(1.37*phase+.2)+.10*wave(2.18*phase+.5))*e;
    });
}
inline void splash(Mix& m,double at,double strength,double pan,uint64_t seed){
    Random r(seed);Band body(330,.65),sheet(1360,.65),spray(3200,.8);Low round(4100.);
    m.source(at,.62,pan,.039*strength,Bus::World,.075,[&](double t){
        double n=r.noise(),envelope=window(t,.62,.045,.25)*exp(-t/.18);
        double water=.19*norm(body,n)+.37*norm(sheet,n)+.11*norm(spray,n);
        return round(water)*envelope;
    });
    for(int k=0;k<11;k++){
        double t=at+.047+k*.025+r.between(-.006,.006);
        bubble(m,t,r.between(.025,.052),r.between(890.,2700.),strength*r.between(.24,.65),pan+r.between(-.13,.13),r.bits());
    }
}
inline void board(Mix& m,double at,double strength,double pan,uint64_t seed){
    Random r(seed);Mode foot(170,.010,.24,pi*.5),plank(367,.017,.16,.4),second(971,.008,.08,.2),edge(2270,.003,.08,.7);Low top(4300.);Band contact(1760,.79);
    m.source(at,.21,pan,.043*strength,Bus::Foley,.10,[&](double t){double tap=.12*norm(contact,r.noise())*exp(-t/.0025);return top(foot()+plank()+second()+edge()+tap)*smooth(t/.0009)*smooth((.21-t)/.035);});
}
inline void brake(Mix& m,double at,double len,double strength,double pan,uint64_t seed){
    Random r(seed);Band rubber(390,.71),edge(1220,.71);Low dark(2100.);
    m.source(at,len,pan,.022*strength,Bus::Foley,.045,[&](double t){
        double n=r.noise(),e=window(t,len,.012,.045)*(1.-.60*t/len);
        return dark(.50*norm(rubber,n)+.13*norm(edge,n))*e;
    });
}
}
