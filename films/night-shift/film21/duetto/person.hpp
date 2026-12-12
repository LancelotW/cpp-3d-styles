#pragma once
#include "physical.hpp"
#include "human.hpp"

namespace person {
inline void swallow(Mix&m,double at,bool child,double strength,uint64_t seed){
    Random r(seed);Mode neck(child?191.:127.,.021,.34,.7),skin(510.,.009,.15,1.1);
    Band wet(910.,.72);Low dark(1900.);
    m.source(at,.16,.02,.025*strength,Bus::Foley,.12,[&](double t){
        double grain=.07*norm(wet,r.noise())*(exp(-t/.005)+.31*exp(-sq((t-.063)/.010)));
        return dark(neck()+skin()+grain)*window(t,.16,.003,.038);
    });
}
inline void skin(Mix&m,double at,double length,double strength,double pan,uint64_t seed){
    Random r(seed);Band ridge(780.,.65),palm(230.,.74),tip(1560.,.84);Low top(2300.),load(17.);
    m.source(at,length,pan,.032*strength,Bus::Foley,.105,[&](double t){
        double n=r.noise(),weight=.46+.54*sq(sin(pi*t/length)),pressure=.75+4.*load(r.noise());
        double touch=.24*norm(ridge,n)+.34*norm(palm,n)+.08*norm(tip,n);
        return top(touch)*weight*pressure*window(t,length,.012,min(.055,length*.3));
    });
}
inline void grip(Mix& m,double at,double pressure,double pan,uint64_t seed){
    Random r(seed);
    // Contact travels from the pad of the index finger to the palm.
    // Let the fingers arrive separately as the hand closes.
    for(int k=0;k<4;k++){
        double u=k*.010+r.between(0.,.003),v=pressure*r.between(.71,1.03);
        double f=r.between(360.,535.)-47.*k;
        Mode pad(f,.008,.31,.51),ridge(2.15*f,.004,.16,.3);Band slide(1100.,.80);
        Low dark(1700.);
        m.source(at+u,.071,pan+.014*k,.009*v,Bus::Foley,.13,[&](double t){
            double x=pad()+ridge()+.24*norm(slide,r.noise())*exp(-t/.009);
            return dark(x)*window(t,.071,.0019,.021);
        });
    }
    skin(m,at+.018,.098,.066*pressure,pan,seed+9);
}
inline void knock(Mix&m,double at,double strength,uint64_t seed){
    Random r(seed);double size=r.between(.96,1.035);
    Mode bone(325.*size,.010,.44,.4),flesh(137.*size,.016,.32,.6),higher(920.*size,.0037,.07);
    Low skin(2400.);Band smack(1390.,.76);
    m.source(at,.135,.11,.036*strength,Bus::Foley,.18,[&](double t){
        return skin(bone()+flesh()+higher()+.15*norm(smack,r.noise())*exp(-t/.004))*window(t,.135,.001,.025);
    });
}
inline void doorBump(Mix&m,double at){
    Mode board(117.,.033,.37,.7),panel(288.,.019,.23,.3),louvre(817.,.009,.10,.9);
    Low dark(2100.);
    m.source(at,.21,.11,.026,Bus::Foley,.31,[&](double t){return dark(board()+panel()+louvre())*window(t,.21,.0018,.025);});
}
inline void foot(Mix&m,double at,double strength,double pan,uint64_t seed,bool rung=false,bool wet=false){
    Random r(seed);double size=r.between(.96,1.035);
    Mode heel(91.*size,.018,.47,.65),arch(204.*size,.012,.21,.4),sole(540.*size,.006,.12,.5);
    Mode steel1(578.,.046,rung?.13:0),steel2(1483.,.023,rung?.065:0);
    Band skin(1120.,.77);Low top(rung?3300.:2700.);
    m.source(at,.26,pan,.057*strength,Bus::Foley,rung?.25:.21,[&](double t){
        double slip=(wet?.16:.080)*norm(skin,r.noise())*(exp(-t/.006)+.24*exp(-sq((t-.033)/.017)));
        return top(heel()+arch()+sole()+steel1()+steel2()+slip)*window(t,.26,.0013,.034);
    });
}

// One expelled laugh. Pressure starts in the breath before the folds catch.
// As the jaw drops the first formant opens, then narrows again on release.
inline void laugh(Mix& m,double at,double length,double strength,double pitch,uint64_t seed,double pan){
    bool child=pitch>205.,sister=child&&pitch<305.;
    Random breath(seed),fold(seed+401);human::Tract f1,f2,f3;
    Low dc(25.),air(3150.),wander(11.);double phase=.17,previous=0.,period=1.,force=1.;
    int cycle=-1,counter=0;
    double scale=sister?1.13:child?1.23:1.,shape=fold.between(-39.,39.),lift=fold.between(.16,.235);
    double release=fold.between(.59,.87),tilt=fold.between(.18,.29),breakAt=fold.between(.23,.36);
    double tremor=fold.between(12.8,18.1),start=fold.unit();
    m.source(at,length,pan,(child?.077:.105)*strength,Bus::Foley,.17,[&](double t){
        double q=t/length,opening=rise(.015,.31,q)*(1.-rise(.40,.98,q));
        if((counter++&31)==0){
            f1.set(scale*(538.+185.*opening)+shape,child?225.:190.);
            f2.set(scale*((sister?1630.:1370.)+181.*opening-90.*q)+shape,child?345.:284.);
            f3.set(scale*(2560.+102.*opening),child?530.:435.);
        }
        double catchAir=.91+.09*wave(tremor*t+start);
        double voiced=rise(.045,.16,q)*(1.-rise(.40,release,q))*catchAir;
        double contour=.91+lift*rise(.052,breakAt,q)-tilt*rise(breakAt,.83,q)+.026*wave(t*tremor+start);
        phase+=pitch*dt*(contour*period+.07*wander(fold.noise()));
        int c=int(phase);
        if(c!=cycle){
            cycle=c;period=fold.between(.976,1.024);
            force=fold.between(.86,1.12);
        }
        double p=phase-floor(phase),flow=0.,peak=.51-.055*opening,end=.74-.083*opening;
        if(p<peak)flow=.5*(1.-cos(pi*p/peak));
        else if(p<end)flow=.5*(1.+cos(pi*(p-peak)/(end-peak)));
        double y=(flow-dc(flow))*force*voiced*(child?.39:.54);
        double h=(.069+.089*(1.-voiced))*air(breath.noise());
        double tract=f3(f2(f1(y+h))),radiation=(tract-.965*previous)*8.6;
        previous=tract;
        return radiation*window(t,length,.014,length*.31)*(.58+.42*opening);
    });
}
inline void muffledCrowd(Mix&m,double at,double length,double strength,uint64_t seed,double pan){
    Random r(seed);Low top(460.),air(1200.),dc(60.),drift(4.);double phase=.11;
    m.source(at,length,pan,.0030*strength,Bus::World,.10,[&](double t){
        double q=t/length,f=151.-15*q+5.*drift(r.noise());phase+=f*dt;
        double voice=.14*wave(phase)+.12*wave(2*phase+.2)+.035*wave(3*phase+.7);
        double x=top(voice+.025*air(r.noise()));x-=.65*dc(x);
        return x*window(t,length,.12,.20)*sq(sin(pi*q));
    });
}
inline void kissSkin(Mix&m,double at,double pan){
    Mode soft(191.,.013,.24,.5),lip(571.,.006,.14,.8),contact(1090.,.003,.04);
    Low top(1800.);
    m.source(at-.008,.13,pan,.021,Bus::Foley,.020,[&](double t){return top(soft()+lip()+contact())*window(t,.13,.002,.025);});
    skin(m,at+.115,.064,.29,pan,21110125);
}
}
