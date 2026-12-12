#pragma once
#include "mechanics.hpp"

// The camera is in snow beside one cold prismatic lamp. The two finite
// contacts are internal failure, with no hand, lever, hum or recovery.
struct Filament {
    Mix&m;
    void failure(double at,bool last){
        Random r(last?0x01f14041:0x01f14021);
        const double length=last?.117:.205,scale=last?1.23:1.;
        Mode tungsten(2317*scale,.0081,last?.20:.27),mount(764*scale,.0044,.085),
             glass1(3419*scale,last?.014:.027,.082),glass2(5177*scale,last?.010:.019,.049),
             glass3(7861*scale,.006,.022),cup(148,.010,.052);
        Band spark(3210,.74),edge(6470,.72);Low soft(9100.);
        m.source(at,length,last?-.27:-.13,last?.0082:.0126,false,0.,[&](double t){
            double n=r.noise();
            double hiss=(.045*sqrt(3./spark.a)*spark(n)+.024*sqrt(3./edge.a)*edge(n))*exp(-t/(last?.0009:.0013));
            double y=tungsten()+mount()+glass1()+glass2()+glass3()+cup()+hiss;
            return soft(y)*smooth(t/.00020)*smooth((length-t)/.012);
        });
    }
    void winterSpace(){
        const auto&c=m.picture;
        double at=c.at(11.91),length=c.at(3.30);Random r(0x01f1c01d);
        double shaft[2]={.128,.591};Low distance(330.),pressure(12.),wander(1.3),dc(31.);
        Band snowAir(271,.61),cold(917,.69);Low top(1500.);
        m.source(at,length,.12,.0048,false,0.,[&](double time){
            double t=time*91./c.duration,u=t/3.30;
            double motion=wander(r.noise()),s=0;
            for(int k=0;k<2;k++){
                shaft[k]+=dt*(k?27.624:27.436)*(.987-.018*smooth(u)+.009*motion);
                double blade=3*shaft[k],p=pow(.5+.5*wave(blade),10.)-.17619705;
                s+=(k?.91:1.09)*(.43*p+.15*wave(blade)+.07*wave(2*blade+.13)+.028*wave(2*shaft[k]));
            }
            double body=distance(s);body-=dc(body);
            double n=r.noise(),air=.030*sqrt(3./snowAir.a)*snowAir(n)+.009*sqrt(3./cold.a)*cold(n);
            double breath=.43+.34*exp(-sq((t-.81)/.49))+.23*exp(-sq((t-2.43)/.58));
            // Only this cutaway gets the distant continuity. The twin stays
            // far offscreen; the ground has no propeller wash.
            double e=window(t,3.30,.28,.58);
            return top(body*(.83+.06*pressure(n))+.20*air*breath)*e;
        });
    }
    void score(){
        if(m.use("mechanics")){failure(m.picture.switchDown(),false);failure(m.picture.switchUp(),true);}
        if(m.use("engine"))winterSpace();
    }
};

// A gloved hand braces on the grille, works the handset up off its spring
// clip, then carries it to the right. The little set stays on the left.
struct Radio:Location {
    void rub(double begin,double end,double a,double b,double amount,int seed,bool cloth){
        Random r(0x1532ae + 113*seed);
        BandNoise palm(cloth?216.:327.,.82),hide(cloth?1071.:729.,1.31),seam(cloth?2607.:1795.,.88);
        Low grain(41.),motion(9.6),clothEdge(cloth?3800.:2613.);
        double len=end-begin,phase=.1;
        scene(begin,end,Space::cab,[&](double t){
            double u=t/len,v=r.noise(),pressure=clamp(1.+6.*grain(r.noise())+19.*motion(r.noise()),.15,2.);
            phase+=dt*(319.+135.*u+41.*pressure);
            double rub=.31*palm(v)+.44*hide(v)+.25*seam(v);
            double give=cloth?0.:.074*wave(phase+.129*wave(.51*phase))*exp(-sq((u-.62)/.19));
            double e=window(t,len,len*.33,len*.54);
            return std::pair{amount*e*clothEdge(rub*pressure+give),a+(b-a)*smooth(u)};
        });
    }
    void lift(){
        const auto &c=m.picture;
        Mechanics metal{{m}};
        double grip=c.micGrip(),free=c.micFree();
        rub(49.59,50.391,.694,.17,.0038,21,true);
        rub(c.edit(grip)-.159,c.edit(grip)+.316,.19,.102,.0064,19,false);
        metal.impact(grip-.041,.020,.157,{{121,.49,.041},{301,-.38,.029},{543,.19,.014}},.0052,Space::cab);
        metal.impact(grip+.142,.012,.096,{{215,.44,.026},{443,-.39,.023},{837,.39,.014}},.0033,Space::cab);
        rub(c.edit(free)-.27,c.edit(free)+.061,.101,.125,.0057,73,false);
        // The pin slides upwards, then the steel clip snaps shut against the dash.
        metal.impact(free-.105,.018,.12,{{316,.41,.019},{896,-.51,.022},{1831,.23,.011}},.0013,Space::cab);
        metal.impact(free,.044,.11,{{137,.59,.034},{261,-.49,.016},{482,.32,.012},{965,-.43,.006},{2201,.33,.003}},.00079,Space::cab);
        metal.impact(free+.023,.024,.10,{{249,.37,.014},{634,-.36,.011},{1129,.38,.008},{2543,-.46,.004}},.00049,Space::cab);
        metal.impact(free+.058,.011,.11,{{153,.54,.031},{371,.39,.018},{718,-.24,.009}},.0018,Space::cab);
        rub(c.edit(free)+.082,c.edit(free)+.986,.154,.73,.0041,82,true);
        for(int j=0;j<4;++j){
            const double when[]={.24,.338,.471,.719},force[]={.009,.014,.010,.007};
            metal.impact(free+when[j],force[j],.194+.116*j,{{173,.51,.023},{441,-.47,.018},{811,.36,.012}},.0026,Space::cab);
        }
    }
    void key(double at,bool release){
        // Once the hand has left the picture its push-to-talk switch is on
        // the right. The speaker on the dashboard is still on the left.
        Mechanics press{{m}};
        const double f=release?.76:1.;
        press.impact(at,f*.024,.51,{{187,.51,.016},{461,-.41,.014},{1095,.38,.007},{2713,-.23,.004}},.00053,Space::cab);
        press.impact(at+.012,.011*f,.49,{{249,.39,.018},{692,.33,.009},{1493,-.21,.005}},.00036,Space::cab);
    }
    void squelch(double at,bool release){
        Random r(release?0x01cb994:0x01cb993);
        BandNoise speaker(1590.,2.13),edge(2670.,1.23),cone(796.,2.18);
        Low paper(3930.),couple(697.),rf(62.);
        Mode pop(473.,.005,.38),winding(1279.,.0073,.21);
        double length=release?.158:.053;
        scene(m.picture.edit(at),m.picture.edit(at)+length,Space::cab,[&](double t){
            double n=r.noise();
            double wire=.45*speaker(n)+.43*edge(n)+.19*cone(n);
            double x=wire-couple(wire);
            double open=release?(1.-.19*rise(.019,.067,t)-.28*rise(.102,.145,t)):1.-.39*rise(.011,.049,t);
            double e=window(t,length,.0012,release?.012:.007);
            double flutter=clamp(1.+3.1*rf(r.noise()),.61,1.47);
            // A small paper speaker overloads slightly, then shuts cleanly.
            double squelch=paper(std::tanh(x*1.78)+pop()+winding());
            return std::pair{squelch*e*open*flutter*(release?.0164:.0125),-.32};
        });
    }
    void score(){
        if(!m.use("mechanics"))return;
        const auto&c=m.picture;
        lift();
        key(c.keyDown(),false);squelch(c.keyDown()-.046,false);
        key(c.keyUp(),true);squelch(c.keyUp()+.018,true);
        Mechanics{{m}}.impact(c.keyUp()+.174,.0068,-.31,
            {{282,.64,.011},{737,.42,.009},{1863,-.31,.0032}},.00064,Space::cab);
    }
};
inline void filamentAndRadio(Mix&m){Filament{m}.score();Radio{{m}}.score();}
