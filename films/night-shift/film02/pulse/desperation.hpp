#pragma once
#include "mechanical.hpp"

struct DesperationFoley: FineFoley {
    explicit DesperationFoley(Mix& mix):FineFoley(mix,1964120923ULL){}
    void gearLook(double at,double len,double level,double pan){
        gears(at,len,level,pan);
        hit(at+len-.018,level*.56,pan,{{421,.43,.006},{1091,-.37,.004},{2617,.17,.002}},.00041,.13);
    }
    void drive(double at,double len,double level,double begin,double end){
        Random rotor(r.bits());Low soft(830.),wander(11.);double phase=.13;
        m.source(at,len,-.025,level,false,.10,[&](double t){
            const double u=t/len,f=begin+(end-begin)*smooth(u);
            phase+=f*dt;
            const double torque=.90+.08*wave(phase/7.)+.035*wander(rotor.noise());
            const double motor=.57*wave(phase)+.22*wave(2*phase+.17)+.085*wave(5*phase-.23);
            return soft(motor)*torque*window(t,len,min(.11,len*.27),min(.13,len*.25));
        });
    }
    void perform(){
        if(m.use("machine")){
            // The original three-contact cough is copied at PCM level by the
            // renderer. It is followed by one feeble tooth and two gear looks.
            hit(58.44,.0040,-.025,{{147,.42,.016},{389,-.26,.010},{1269,.15,.004}},.0008,.20);
            rub(58.445,.047,.0013,-.025,479.,.24);
            gearLook(58.63,.18,.0016,-.045);
            gearLook(59.04,.22,.0017,.035);
            gearLook(59.70,.23,.0017,-.015);

            Polisher p(m);
            drive(60.04,.55,.00225,58.,113.);
            p.brush(60.04,60.45,.0047,1.15,4.6,-.035,-.025);
            p.brush(60.45,61.65,.0118,4.6,5.5,-.025,.045);
            drive(60.45,1.20,.0019,113.,119.);
            p.rolling(60.45,61.65,.0050,-.025,.045);
            for(double t:{60.750,61.+2./24.,61.375}){
                rub(t-.019,.068,.0050,.025,729.,.35);
                hit(t,.0095,.025,{{147,.46,.022},{353,-.29,.015},{1019,.19,.007}},.0011,.21);
            }
            p.settle(61.65,.0140,.045);
            rub(61.65,.086,.0031,.045,313.,.21);
            p.brush(61.96,62.92,.0061,3.6,.75,.045,-.015);
            p.rolling(61.96,62.92,.0037,.045,-.015);
            drive(61.96,.96,.0013,94.,55.);
            p.settle(62.92,.0037,-.015);

            // Pride is only a little lift of the lamp; no extra on/off relay.
            gears(63.72,.19,.00155,-.015);
            hit(63.88,.00115,-.015,{{283,.36,.012},{797,-.23,.006}},.0011,.13);

            // Three diminishing physical gear contacts, without a pitched
            // comic slide or a sad musical sting. He runs out of effort.
            gearLook(66.28,.25,.00155,-.025);
            gearLook(66.57,.20,.00115,-.025);
            gearLook(66.81,.09,.00075,-.025);
            relay(67.04,-.025,.0075);
        }
        if(m.use("leaves")){
            rub(57.93,.040,.0025,-.025,1439.,.18);
            leafTap(57.932,.0038,-.025);
            // Two fans, made of individual leaves and brief brush pressure.
            // There is no second gust or continuous noise under his labour.
            for(int fan=0;fan<2;fan++)for(int k=0;k<5;k++){
                const double at=60.65+fan*.40+k*.046;
                const double pan=(fan==0?-.23:.23)+(k-2)*.055;
                flutter(at,.30+(k%2)*.065,.0034+(k%3)*.00065,pan,fan==0?-.18:.18);
            }
            const double at[]={61.08,61.24,61.41,61.61,61.84,62.13,62.48,63.12};
            const double pan[]={-.42,.31,-.21,.45,-.33,.26,-.39,.35};
            for(int k=0;k<8;k++)leafTap(at[k],.0046-.00034*k,pan[k]);
            flutter(64.13,.47,.0025,.06,-.055);
            leafTap(64.62,.0110,.025);
            hit(64.92,.0037,.025,{{1739,.39,.0031},{3071,-.21,.0020},{743,.13,.0046}},.00024,.16);
        }
    }
};

inline void desperation(Mix& m){DesperationFoley f(m);f.perform();}
