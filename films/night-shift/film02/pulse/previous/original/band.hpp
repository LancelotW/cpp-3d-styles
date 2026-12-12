#pragma once
#include "audio.hpp"

struct LobbyBand {
    Mix &m;Random player{19640615};
    void key(double at,int midi,double velocity,double held=.28,double pan=.07){
        const double f=hz(midi)*std::exp2(player.between(-1.1,1.1)/1200.);
        const double life=1.34+.48*clamp((62.-midi)/24.);
        const double length=held+.54;
        Mode fundamental(f,life,1.,player.between(-.04,.04));
        Mode pair(f*1.0016,life*.77,.18,.13);
        Mode second(f*2.004,.32,.19+.08*velocity,.08);
        Mode fourth(f*3.988,.13,.058+.038*velocity,-.12);
        Mode hammer(f*6.267,.042,.057+.044*velocity,.19);
        Mode keybed(197.,.012,.063,-.30);
        Low velvet(5200.);double damp=1.;const double release=std::exp(-dt/.087);
        m.source(at,length,pan,.095*velocity,true,.20,[&](double t){
            if(t>held)damp*=release;
            const double tine=fundamental()+pair()+second()+fourth()+hammer();
            const double pickup=tine-.034*tine*tine*tine;
            return velvet(pickup*damp+keybed())*smooth(t/.0034)*smooth((length-t)/.041);
        });
    }
    void chord(double at,std::initializer_list<int> notes,double velocity,double held=.23){
        int i=0;
        for(int note:notes){key(at+.006*i,note,velocity*player.between(.88,1.04),held+player.between(-.025,.025),-.12+.085*i);i++;}
    }
    void bass(double at,int midi,double velocity,double held=.56){
        const double f=hz(midi)*std::exp2(player.between(-1.7,1.7)/1200.);
        vector<Mode> wire;
        for(int k=1;k<=14;k++){
            const double fret=std::sin(pi*k*.186)/std::sin(pi*.186);
            const double weight=fret*std::pow(k,-1.08)/(1.+sq(f*k/1450.));
            wire.emplace_back(f*k*std::sqrt(1.+.000035*k*k),1.31/(1.+.29*(k-1)),weight,player.between(-.08,.08));
        }
        Mode wood(137.,.037,.23),neck(351.,.013,.083,-.13);
        Random finger(player.bits());Band touch(769.,.73);
        Low round(2250.);double damp=1.;const double release=std::exp(-dt/.085);
        m.source(at,held+.48,-.17,.101*velocity,true,.15,[&](double t){
            double y=0;for(auto &s:wire)y+=s();if(t>held)damp*=release;
            const double nail=.11*std::sqrt(3./touch.a)*touch(finger.noise())*std::exp(-t/.013);
            return round(y*damp+wood()+neck()+nail)*smooth(t/.0048)*smooth((held+.48-t)/.049);
        });
    }
    void brush(double at,double level,bool rim=false){
        Random d(player.bits());Band skin(194.,.82),hair(1327.,.79),edge(3591.,.71);
        Low soft(4900.);Mode wood(574.,.019,.31),click(1943.,.006,.17);
        const double length=rim?.105:.184;
        m.source(at,length,.27,level,true,.12,[&](double t){
            const double x=d.noise();
            const double membrane=.17*std::sqrt(3./skin.a)*skin(x);
            const double bristle=.40*std::sqrt(3./hair.a)*hair(x)+.10*std::sqrt(3./edge.a)*edge(x);
            const double contact=std::exp(-t/(rim?.018:.044))*smooth(t/.0024)*smooth((length-t)/.019);
            return soft((rim?.35:.80)*bristle+membrane+(rim?wood()+click():.24*wood()))*contact;
        });
    }
    void bar(double at,int midi,double velocity,double held=.7){
        const double f=hz(midi);
        Mode a(f,1.90,1.),b(f*4.027,.16,.13,.17),c(f*10.08,.032,.037,-.13);
        Low soft(6500.);double damper=1.;const double release=std::exp(-dt/.14);
        m.source(at,held+.74,.13,.074*velocity,true,.27,[&](double t){
            if(t>held)damper*=release;
            return soft(a()+b()+c())*damper*(.97+.03*wave(5.3*t))*smooth(t/.0038)*smooth((held+.74-t)/.039);
        });
    }
};

inline void music(Mix &m){
    if(!m.use("music"))return;
    LobbyBand p{m};const auto &c=m.picture;
    auto bass=[&](double t,int n,double v=.43,double hold=.48){p.bass(c.at(t),n,v,hold);};
    auto key=[&](double t,int n,double v=.40,double hold=.28){if(n>=63)p.bar(c.at(t),n,v,hold*1.6);else p.key(c.at(t),n,v,hold);};
    auto chord=[&](double t,std::initializer_list<int> n,double v=.35,double hold=.22){p.chord(c.at(t),n,v,hold);};
    auto brush=[&](double t,double v=.010,bool rim=false){p.brush(c.at(t),v,rim);};

    // A sunny little E-flat 6/9 combo, with a chromatic courtesy in its tune.
    // The ensemble plays in short islands. It never explains a comic hold.
    bass(.13,39);chord(.15,{55,60,65,70});brush(.49,.009);
    key(.64,67,.44,.29);key(.99,70,.37,.26);
    bass(1.17,34,.38);chord(1.50,{56,60,62,67},.30,.18);
    key(1.66,69,.29,.12);key(1.84,68,.31,.16);
    bass(2.20,39,.40);key(2.23,67,.42,.36);chord(2.55,{55,60,65},.29,.21);
    brush(2.76,.0095,true);bass(3.24,41,.40);chord(3.26,{56,60,63,67},.32,.25);
    key(3.63,65,.35,.30);bass(4.25,34,.35,.17);key(4.28,62,.31,.14);
    // The speck is a physical whump, not a musical pratfall.
    bass(5.13,39,.32,.45);chord(5.18,{55,60,65,70},.30,.24);
    key(5.62,63,.29,.16);brush(5.80,.007,true);

    // First approach: brisk and entirely reasonable. The trigger interrupts it.
    bass(17.33,39,.36);chord(17.35,{55,60,65,70},.29,.20);
    key(17.87,67,.34,.22);key(18.23,70,.30,.22);
    bass(18.37,34,.34);brush(18.70,.0078,true);
    key(19.03,68,.30,.21);chord(19.39,{56,60,62,67},.26,.20);
    bass(19.47,34,.28,.20);

    // The three-leaf jaunt is a tiny polished routine with three different
    // articulations. Its last note stops just before the hold on perfection.
    bass(27.33,41,.39);chord(27.37,{56,60,63,67},.31,.20);
    key(27.89,68,.36,.19);p.bar(c.hit(28.20)+.035,72,.24,.32);
    bass(28.40,34,.35);key(28.72,67,.33,.24);brush(28.97,.0086);
    chord(29.16,{56,60,62,67},.29,.19);key(29.70,65,.33,.23);
    p.key(c.hit(30.15)+.028,62,.31,.16,-.02);bass(30.36,39,.36);
    chord(30.39,{55,60,65,70},.32,.24);brush(30.74,.008,true);
    key(31.12,67,.38,.22);key(31.47,70,.33,.18);
    bass(31.71,34,.31,.27);key(31.83,68,.26,.12);
    p.chord(c.hit(32.25)+.028,{55,60,65,70},.30,.27);
    bass(32.33,39,.33,.48);p.bar(c.at(32.80),75,.20,.18);
    // 34–61: room for the machine, leaves, gust, and the decision to leave.

    // The lift is exquisitely untroubled. A small, civilised phrase emerges
    // from it, then leaves the last red leaf and the final stare alone.
    // The actual lift ding at 62.8 belongs to the Foley, with no extra sting.
    bass(63.34,41,.24,.40);chord(63.38,{56,60,63,67},.20,.18);
    key(63.88,68,.24,.23);key(64.23,67,.20,.20);
    bass(64.42,34,.21,.36);chord(64.79,{56,60,62,67},.19,.18);
    key(65.12,65,.20,.21);
    bass(65.83,39,.23,.42);chord(65.87,{55,60,65,70},.21,.20);
    key(66.47,63,.22,.21);p.bar(c.at(66.79),75,.12,.23);

    // A fresh band button lands on the title. The dot receives a separate,
    // barely touched bar after the band has courteously finished its sentence.
    bass(75.00,39,.43,.23);chord(75.00,{55,60,65,70},.37,.20);
    key(75.012,79,.25,.18);brush(75.018,.012,true);
    p.bar(c.dot(),82,.048,.08);
}
