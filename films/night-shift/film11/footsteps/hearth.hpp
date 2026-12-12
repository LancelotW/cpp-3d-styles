#pragma once
#include "accepted_humans.hpp"
#include "accepted_centuries.hpp"
#include "accepted_music.hpp"
#include "clock.hpp"
#include "breath.hpp"

namespace table {
// The original note lengths and pitches. A bowed-in pressure curve at
// the lip, a small pitch catch and air escaping at either end of the note
// give the reed a quite different attack from its plucked partner.
inline void morning(Mix&m){
    if(!m.use("score"))return;
    Music inst(m);constexpr double c=130.8127826502993;
    auto pipe=[&](double at,double freq,double length,double level,int seed){
        Random move(seed),air(seed+121);Low lips(2490.),pressure(5.6),leak(1700.),floor(260.);
        Band hollow(973.,1.96),edge(1526.,2.73),bore(534.,1.43);
        double bend=move.between(-.015,.009),phase=0,start=move.unit(),a=move.between(.083,.184);
        m.source(m.at(at-.048),m.at(length+.119),.16,level,Bus::Score,.58,[&](double now){
            double t=m.nominal(now),q=t/(length+.119),wind=pressure(move.noise()),n=air.noise();
            double pulse=window(t,length+.119,a,.31);
            double fall=rise(.72,.99,q);
            double power=(.96+.058*wave(start+t*1.2)+.021*wave(3.37*t)+4.62*wind);
            double pitch=1+bend*exp(-t/.157)-.011*fall+.0027*wave(4.58*t+start)*rise(.21,.64,t)+.26*wind;
            phase+=freq*dt*pitch;
            double hiss=leak(n)-.86*floor(n);
            double breath=.31*hiss+.39*hollow(hiss)+.153*edge(hiss);
            double angle=phase+.0042*power*wave(phase*2.007);
            double reed=.66*wave(angle)+.11*power*wave(2*angle+.06)+.128*power*wave(3*angle+.16)
                       +.033*wave(5*angle+.08)+.018*wave(7*angle-.03);
            double voice=rise(.037,a+.094,t)*(1-.69*fall);
            double velvet=.614*reed+.228*bore(reed);
            return pulse*power*lips(voice*velvet+breath*(.183+.67*(1-voice)+.17*fall));
        });
    };
    inst.gut(8.06,c,3.3,.040,1101);pipe(9.15,c*1.5,2.73,.024,1102);
    inst.gut(12.73,c*.75,3.2,.039,1105);pipe(13.78,c*1.125,1.30,.020,1106);
    inst.gut(16.38,c,3.9,.037,1111);inst.gut(20.58,c*1.25,3.3,.033,1114);
    inst.gut(25.05,c*2./3.,3.8,.035,1121);pipe(28.43,c*5./3.,1.16,.021,1122);
    inst.gut(29.80,c,3.5,.035,1125);pipe(30.05,c*1.25,1.09,.020,1126);
    pipe(34.78,c*1.5,1.20,.021,1131);inst.gut(35.04,c*.75,3.5,.033,1132);
    pipe(36.26,c*1.25,1.23,.019,1133);pipe(37.88,c*1.125,1.06,.017,1134);
}

struct House {
    Mix&m;
    // A split billet gives off several little fractures, then a spray of
    // finer grains. The oven mouth is a short, highly damped resonator.
    void oven(double start,double span,double level,uint64_t seed){
        Random fire(seed);Low hot(712.),throat(184.),riseRate(8.);
        Band brick(162.,1.89),draught(366.,.79);
        m.source(m.at(start),m.at(span),.29,level*.38,Bus::Close,.43,[&](double now){
            double t=m.nominal(now),n=fire.noise(),s=riseRate(n);
            double heat=clamp(.61+7.*s,.18,1.)*window(t,span,.46,.95);
            return heat*(.92*throat(n)+.31*hot(n)+.35*brick(n)+.17*draught(n));
        });
        Random sparks(seed+47);
        for(double t=.09;t<span-.07;t+=sparks.between(.12,.59)){
            double base=sparks.between(.11,.45)+.73*pow(sparks.unit(),5);
            double pan=sparks.between(.18,.83);
            int count=2+int(sparks.unit()*7);
            for(int k=0;k<count;k++){
                double event=t+(k?pow(sparks.unit(),1.34)*.17:0.);
                double shade=window(event,span,.27,.67),size=k?sparks.between(.27,.89):1.;
                double length=sparks.between(.027,.078)*(.56+.71*size);
                double f=sparks.between(630.,2070.)/(size+.27);
                double volume=level*base*size*shade*(k==0?1.:.54);
                Random chip(sparks.bits());Band bark(f,1.68),wood(f*.414,2.04);
                Low spit(5250.);Mode snap(f*.62,.0027,.093);
                m.source(m.at(start+event),m.at(length),pan,volume,Bus::Close,.38,[&](double now){
                    double u=m.nominal(now),n=chip.noise();
                    double x=(.57*spit(n)+.461*bark(n)+.62*wood(n))*exp(-u/(length*.061));
                    return (snap()+x)*window(u,length,.00019,.004);
                });
            }
        }
    }

    // The edge rides over the joins in the hearth. A common stick/slip
    // driver loads a low board resonance and a brighter brick response.
    void peel(){
        constexpr double span=cues::scrapeEnd-cues::scrape;
        Random hand(0x11e530),force(0x11e531);
        Band board(189.,3.26),rib(416.,2.72),lip(763.,1.45),floor(1140.,1.42);
        Low slip(47.),fringe(2530.),low(145.);double grain=0,tension=0,limit=.6;
        m.source(m.at(cues::scrape),m.at(span),-.094,.031,Bus::Close,.37,[&](double now){
            double t=m.nominal(now),q=t/span;
            double push=.37+.47*exp(-sq((q-.21)/.11))+.29*exp(-sq((q-.42)/.14))+.42*exp(-sq((q-.81)/.13));
            double n=hand.noise(),rate=clamp(.4+.49*push+2.57*slip(force.noise()),.29,1.16);
            tension+=.0025*rate;
            double release=0;
            if(tension>=limit){
                release=hand.between(.46,1.);limit=hand.between(.31,.96);tension*=hand.between(.02,.23);
            }
            grain*=.805;
            if(hand.unit()<dt*rate*747.)grain+=hand.noise()*.62;
            double coarse=grain+release*2.2;
            double load=1.14*board(coarse)+.81*rib(coarse)+.47*lip(coarse);
            double fine=.107*(fringe(n)-.76*low(n))+.29*floor(grain);
            return window(t,span,.062,.104)*push*(load+fine*.81);
        });
    }

    // Stoneware contacts have a low, short ring and a few weak upper
    // partials. A second impact dampens the first instead of retriggering it.
    void rim(double t,double amount,double pan,double size,uint64_t seed){
        Random touch(seed);
        Mode foot(327.*size,.020,.117),edge(932.*size,.036,.083),
             bowl(1671.*size,.019,.058),high(2754.*size,.012,.034);
        Low sharp(4230.);Band body(466.*size,.96);
        m.source(m.at(t),m.at(.246),pan,amount,Bus::Close,.53,[&](double now){
            double u=m.nominal(now),n=touch.noise();
            double hit=(.416*sharp(n)+.47*body(n))*exp(-u/.0025);
            return (foot()+edge()+bowl()+high()+hit)*window(u,.246,.00039,.03);
        });
    }

    // A short descending sheet over the cup's lip followed by separate
    // trapped-air cavities. Most bursts hit the board, a few return to wine.
    void spill(){
        Random site(0x116760);Low lip(2430.),bass(135.);
        m.source(m.at(cues::wine),m.at(.49),-.18,.0042,Bus::Close,.37,[&](double now){
            double u=m.nominal(now),n=site.noise();
            return window(u,.49,.048,.24)*(lip(n)-.86*bass(n))*(.45+.18*wave(11*u));
        });
        for(int k=0;k<103;k++){
            double q=site.unit(),f=site.between(422.,2351.)*(.67+.64*q);
            double time=cues::wine+.074+pow(q,1.42)*.65;
            double life=site.between(1.67,3.67)/f;
            double amp=site.between(.00059,.0038)*pow(1-q,.52),phase=0;
            m.source(m.at(time),m.at(life*6),site.between(-.28,-.058),amp,Bus::Close,.36,[&](double now){
                double t=m.nominal(now);phase+=f*(1.+.19*rise(0,life*3,t))*dt;
                return wave(phase)*exp(-t/life)*window(t,life*6,.00037,life);
            });
        }
    }
};
inline void work(Mix&m){
    Texture f(m);House home{m};BuriedTime room{m};
    if(m.use("memory")){
        auto mark=stampGesture();
        m.place(mark,m.at(cues::separate),2.51,Bus::Memory);
        m.place(mark,m.at(MEMORY),2.51*.66*gain(MEMORY_ATTENUATION_DB),Bus::Memory);
    }
    if(m.use("close")){
        f.room(0.,7.27,0x110001);f.room(39.74,7.64,0x110002);
        f.linen(.06,.82,.00145,-.2);f.fibre(.64,.29,.0014,.05,Bus::Close,true);
        f.fibre(cues::torque,.14,.010,.03,Bus::Close,true,.18,0x1100a);
        f.linen(5.12,.49,.00093,-.42);
        // Very slight torque of the bronze as the tack of the dough parts.
        home.rim(2.223,.0028,.065,1.69,11023);
        home.oven(14.83,9.44,.014,0x1100b);home.oven(30.84,7.95,.011,0x1100d);
        const double snaps[]={17.12,17.81,18.54,19.43,20.86,22.66};
        for(int k=0;k<6;k++)f.crust(snaps[k],k%2?.0034:.0058,0x110c001+k);
        f.linen(cues::peelIn,.49,.0021,-.33);home.peel();
        f.wood(33.038,.0037,-.21,true);f.wood(33.831,.0048,-.04,true);
        f.wood(cues::jolt,.016,.02,true);f.wood(cues::jolt+.034,.004,.06,true);
        f.grains(cues::flour,1.07,.008,.03,Bus::Close,0x11f10a,.83,.24);
        f.fibre(cues::lift,.30,.0043,.08,Bus::Close,true,.26);f.linen(35.10,.75,.0016,.11);
        f.crust(36.802,.0031,0x110c09);f.crust(38.117,.0034,0x110c21);
        f.crust(41.22,.0022,0x110c42);f.crust(42.27,.0018,0x110c48);
        home.rim(43.276,.0049,-.4,.8,0x114345);home.rim(43.366,.0017,-.4,.8,0x114347);
        f.fibre(cues::ripples,.62,.0014,.16,Bus::Close,true,.31);
        f.wood(66.26,.013,-.06,true);f.fibre(66.63,.58,.004,.11,Bus::Close,true);
        home.rim(67.58,.0065,-.2,.8,0x116733);home.spill();
        f.clay(69.29,.039,-.43,true);home.rim(69.300,.018,-.43,1.13,0x116929);
        room.plaster(69.322,.009,-.39,0x116932);room.plaster(69.365,.005,-.37,0x116936);
        f.grains(69.291,.17,.0057,-.31,Bus::Close,0x116929,1.6,.22);
        f.grains(cues::grit,cues::gritEnd-cues::grit,.011,-.28,Bus::Close,0x110a5a,2.2,.27);
        f.wood(69.339,.0035,-.40,true);
        home.rim(69.648,.017,-.33,1.29,0x1169648);f.wood(69.650,.0092,-.33,true);
        f.clay(69.652,.011,-.33,false);
        home.rim(69.762,.0078,-.32,1.29,0x1169762);
        room.plaster(80.74,.018,-.49,0x118074);room.plaster(80.772,.007,-.43,0x118075);
        room.plaster(80.793,.004,-.25,0x118076);room.plaster(80.873,.0047,-.34,0x118077);
        f.grains(80.752,.35,.008,-.38,Bus::Close,0x118078,1.36,.34);
        f.grains(81.72,1.04,.017,-.48,Bus::Close,0x118172,1.5,.31);
        f.fibre(cues::cupSlide,.39,.024,.18,Bus::Close,false,.32,0x110b1a5);
        home.rim(cues::cupSlide+.20,.029,-.19,.84,0x118161);
        f.fibre(cues::flameOut,.13,.014,-.14,Bus::Close,true,.10,0x110b1a6);
        f.grains(cues::obscured,1.69,.027,-.02,Bus::Close,0x11f10a,1.72,.17);
        HumanDetail human{m};
        const double walk[]={65.17,65.47,65.79,66.10,66.43,66.77};
        const double strength[]={.009,.013,.020,.019,.014,.008};
        for(int k=0;k<6;k++)human.step(walk[k],strength[k],.52-1.12*k/5.,0x116500+k,false,Bus::Close);
        f.linen(65.94,.37,.0028,-.02);
    }
}

inline void outside(Mix&m){
    if(!m.use("world"))return;
    World bay(m);Texture cloth(m);HumanDetail runner{m};BuriedTime breeze{m};
    bay.ancientStep(1.20,.0020,-.54);bay.ancientStep(1.91,.0017,-.62);
    breeze.air(.04,6.27,.0014,.43,0x110000,true);
    bay.shore(6.65,8.88,.0101,true);bay.rope(7.58,1.08,.014,-.38);
    bay.cloth(7.04,.67,.005,-.40);bay.cloth(8.16,.24,.011,-.25);bay.cloth(8.91,.31,.009,-.11);
    bay.rope(10.61,.64,.0048,.31);bay.rope(13.72,.49,.0038,.43);
    breeze.air(8.12,6.85,.0038,-.53,0x110801,true);
    bay.shore(23.78,7.56,.0039,false);breeze.air(23.75,6.8,.0024,.26,0x112403,true);
    bay.ancientStep(24.31,.0036,-.61);bay.ancientStep(24.93,.0029,-.50);bay.ancientStep(25.53,.0023,-.40);
    bay.shutter(24.58,.0055);bay.shutter(24.82,.0042);
    bay.cloth(25.71,.38,.014,-.25);bay.ring(26.90);bay.flock(26.92,28.03,.0071,true);
    bay.wing(29.68,.0013,-.34,0x11b12d);
    breeze.air(37.91,9.18,.0014,.37,0x114062,true);bay.fly(cues::fly);bay.dog(45.86);
    bay.cloth(47.34,.79,.0026,-.51);bay.cloth(48.87,.36,.026,-.14,true);
    bay.flock(49.53,51.91,.0022,false);
    bay.shore(56.79,8.41,.0099,true);
    for(int j=0;j<3;j++){
        double at=57.43+1.25*j,pan=-.12+.35*j;
        bay.water(at,.66,.025,pan,0x110a200+j,true);bay.water(at+.61,.28,.008,pan+.08,0x110a300+j,true);
        bay.rope(at+.09,.31,.009,pan);bay.ancientStep(at+.11,.005,pan);
    }
    bay.cloth(60.60,.27,.029,.15,true);bay.cloth(60.94,.39,.024,.27,true);
    bay.rope(60.98,2.12,.008,.34);bay.cloth(61.54,1.53,.008,.42,true);bay.cloth(63.42,1.23,.006,.65,true);
    runner.step(57.085,.0036,.06,0x115701,true,Bus::World);
    runner.step(57.365,.0040,.03,0x115702,true,Bus::World);
    breath::callAcrossWater(m,57.515);
    runner.step(57.75,.0036,.08,0x115703,true,Bus::World);
    runner.step(57.814,.0020,.06,0x115704,true,Bus::World);
    runner.wood(58.,.021,.035,0x115800);cloth.linen(58.018,.30,.0042,.02,Bus::World);
    runner.step(58.240,.0052,-.015,0x115824,true,Bus::World);
    cloth.linen(58.50,.86,.0042,-.06,Bus::World);runner.wood(58.790,.0059,-.09,0x115879);
    const double feet[]={59.538,59.817,60.131,60.435,60.749,61.056,61.335,61.536};
    const double load[]={.014,.016,.018,.021,.023,.026,.030,.021};
    for(int k=0;k<8;k++){
        double pan=-.14-.55*k/7.;
        runner.step(feet[k],load[k],pan,0x115900+k,true,Bus::World);
        runner.wood(feet[k]+.024+.004*(k%3),load[k]*.69,pan,0x116105+k);
    }
    cloth.linen(60.83,.39,.0040,-.52,Bus::World);cloth.linen(61.76,.61,.0024,-.79,Bus::World);
    breeze.air(81.28,.61,.016,-.69,0x118128);
}
}
