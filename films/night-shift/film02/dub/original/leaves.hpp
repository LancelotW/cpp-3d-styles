#pragma once
#include "foley.hpp"

struct Autumn: Foley {
    explicit Autumn(Mix &m):Foley(m,19640003){}
    double flood(double seconds)const{
        if(seconds<47.07||seconds>54.2)return 0;
        if(seconds<47.65)return .15+.66*smooth((seconds-47.07)/.58);
        if(seconds<49.12)return .81;
        if(seconds<49.43)return .10;
        if(seconds<50.65)return 1.;
        if(seconds<52.45)return .09+.91*(1.-smooth((seconds-50.65)/1.80));
        return .09*(1.-smooth((seconds-52.45)/1.75));
    }
    void storm(){
        const auto &c=m.picture;
        // Two finite, shaped pressure fronts. Almost all high-frequency
        // detail comes from separate dry leaves, never a white-noise bed.
        Random air(19645003),wander(16801);
        Band shared(79.,.73),lowL(191.,.72),lowR(207.,.73),midL(619.,.67),midR(677.,.71);
        Low softenL(1690.),softenR(1770.),movement(3.2);
        const int first=samples(c.hit(47.07)),last=min(m.n,samples(c.hit(52.45)));
        for(int i=first;i<last;i++){
            const double t=i*dt*78./c.duration;
            auto w=[](double x,double a,double b,double in,double out){return smooth((x-a)/in)*smooth((b-x)/out);};
            const double front=.027*w(t,47.07,49.12,.41,.42);
            const double second=.040*w(t,49.43,52.45,.28,1.80);
            const double swell=front+second;
            const double irregular=clamp(1.+.13*movement(wander.noise())*82.,.65,1.29);
            const double centre=.12*unit(shared,air.noise());
            double x=air.noise(),y=air.noise();
            double l=softenL(.37*unit(lowL,x)+.34*unit(midL,x));
            double r=softenR(.37*unit(lowR,y)+.34*unit(midR,y));
            m.effects[i].add((centre+l)*swell*irregular,(centre+r)*swell*irregular);
        }
        // Flutter and contact densities follow the two independently timed
        // waves. The hollow lull is audible, and the after-skitter is sparse.
        for(double s=47.07;s<54.20;s+=r.between(.0068,.0124)){
            const double density=flood(s);
            if(r.unit()>density*.77)continue;
            const double pan=r.between(-.89,.89),level=r.between(.0016,.0062)*(.43+.57*density);
            flutter(c.at(s),r.between(.042,.112),level,pan,r.between(-.24,.24));
        }
        for(double s=47.27;s<54.12;s+=r.between(.008,.0165)){
            const double density=flood(s);
            if(r.unit()>density*.74)continue;
            const double pan=r.between(-.94,.94),close=std::pow(r.unit(),3.1);
            leafTap(c.at(s),(.0013+.0102*close)*(.49+.51*density),pan);
            if(close>.75)leafTap(c.at(s)+r.between(.036,.091),(.0011+.0031*close)*density,pan+.014);
        }
        // The first front makes physical contact with the enamel machine.
        for(auto q:std::array<std::array<double,3>,4>{{{{47.38,.018,-.11}},{{47.413,.010,.09}},{{47.481,.008,-.04}},{{47.566,.006,.16}}}})
            leafTap(c.hit(q[0]),q[1],q[2],true);
        leafTap(c.hit(54.63),.0051,-.42);leafTap(c.hit(54.63)+.137,.0033,.61);
        flutter(c.hit(55.2)-.115,.13,.0039,.04,.02);
        leafTap(c.hit(55.2),.0127,.04,true);
    }
    void perform(){
        const auto &c=m.picture;
        puff(c.at(8.29),.41,.0055,.05);
        flutter(c.hit(8.5),.91,.0056,-.11,.30);
        flutter(c.at(9.67),.61,.0033,.09,.12);
        leafTap(c.hit(10.8),.0104,.13);leafTap(c.hit(11.4),.0128,.11);
        leafTap(c.hit(11.4)+.061,.0030,.12);
        puff(c.hit(20.57),.31,.010,.02);
        flutter(c.hit(20.57)+.017,.37,.0068,.11,-.27);
        flutter(c.hit(21.18),.22,.0064,-.04,.16);
        for(auto q:std::array<std::array<double,3>,3>{{{{22.48,-.22,.0064}},{{22.78,.29,.0057}},{{23.10,.02,.0070}}}})
            flutter(c.hit(q[0]),.64,q[2],q[1],-.21*q[1]);
        leafTap(c.hit(23.62),.013,-.24);leafTap(c.hit(24.08),.011,.30);leafTap(c.hit(24.42),.014,.02);
        // The third visitor adds one unnecessary little scoot, then rests.
        rub(c.hit(25.05),.103,.0058,.03,1291.,.73);
        leafTap(c.hit(25.05)+.126,.0048,.02);
        rub(c.hit(25.05)+.239,.127,.0043,-.01,1133.,.69);
        leafTap(c.hit(25.58),.0034,-.03);
        // All three captures are sounded by the machine. No duplicate hits.
        flutter(c.hit(46.62),.16,.0067,.07,.08);
        storm();
        // One red leaf quietly persists through the otherwise faultless exit.
        rub(c.hit(65.49)-.026,.088,.0039,.03,1097.,.51);
        flutter(c.hit(65.49)+.044,.40,.0027,.02,.06);
        leafTap(c.hit(66.31),.0076,.07);
        puff(c.hit(69.15)-.18,.29,.0027,.02);
        flutter(c.hit(69.15)-.17,.36,.0039,.07,-.10);
        leafTap(c.hit(71.3),.0152,.12);
        leafTap(c.hit(71.3)+.048,.0029,.115);
        // The title leaf supplies the dot, with no new gust under the card.
        rub(c.dot()-.035,.033,.0019,.03,1411.,.37);
        leafTap(c.dot(),.0045,.03);
    }
};

inline void effects(Mix &m){
    if(m.use("machine")){Polisher p(m);p.perform();}
    if(m.use("doors")){Doors p(m);p.perform();}
    if(m.use("leaves")){Autumn p(m);p.perform();}
}
