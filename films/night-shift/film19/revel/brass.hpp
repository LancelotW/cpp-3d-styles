#pragma once
#include "dsp.hpp"

namespace ford_audio {
// One player's mouth, tube and bell, including the two failed attacks at
// the ford. Change the overtone balance with lip pressure. The broad first
// sound is present before the brighter travelling wave reaches the bell.
struct Trumpeter {
    Random r;
    Low drift{19}, grain{4000}, throat{1300}, edge{8200};
    Band mouth{885,1.5}, brass{2310,1.4}, spit{1160,.81};
    High wind{490};
    Table soft,open;
    double f,phase,tongue,rate,arrival,vibrato,lean;
    Trumpeter(double frequency,uint64_t seed):r(seed),
        soft(frequency,[](int h,double p){
            return (h==1?1.14:h==2?.76:h==3?.39:.96/(h*1.12))
              *(.56+.47*std::exp(-sq((p-635.)/792.)))*std::exp(-p/4100.);
        }),
        open(frequency,[](int h,double p){
            double flare=.29+.98*std::exp(-sq((p-1350.)/972.))
                             +.79*std::exp(-sq((p-2540.)/1120.));
            return flare*std::pow(h,-.51)*std::exp(-p/6230.);
        }),f(frequency),phase(r.unit()),tongue(r.range(.011,.023)),
        rate(r.range(4.31,5.5)),arrival(r.range(.8,1.22)),vibrato(r.unit()),lean(r.range(.85,1.18)) {}

    double sound(double t,double length,double force,double free=1.,double bend=1.){
        double u=clamp(t/length), breath=r.noise(),v=drift(r.noise());
        double attack=sm(t/tongue),decay=sm((length-t)/std::min(.129,length*.27));
        double mouthAir=attack*decay;
        double blow=(.79+.16*std::sin(PI*u)+.094*std::exp(-sq((t-.045)/.042))
                       +.038*sine(1.73*t+vibrato)+.31*v)*mouthAir;
        double lip=-.033*std::exp(-t/(.019*arrival))+.0039*std::exp(-sq((t-.052)/.028))
                   +.0031*rise(.17,.59,t)*sine(rate*t+vibrato)-.007*(1.-decay);
        double pitch=1.+lip*lean+.017*v;
        phase+=f*DT*pitch*bend;
        double noise=wind(grain(breath)),rim=brass(noise);
        double flutter=throat(r.noise());
        double fire=clamp(1.047*force*(.19+.81*rise(.007,.039*arrival,t))*
                          (.31+.69*blow)*(.3+.7*free)+.021*flutter);
        double tone=mix(soft(phase),open(phase+.008*fire+.0028*flutter),fire);
        double tongueSound=(.181*noise+.218*rim)*std::exp(-t/.041);
        double turbulent=mouth(noise)*(.16+.84*(1.-free))+.04*rim;
        double lipSound=std::tanh(tone*(1.26+.44*fire))*.96;
        return edge((lipSound*free*blow+tongueSound*mouthAir
                   +turbulent*(.24+.4*(1.-free))*mouthAir));
    }
};
inline void horn(Mix&m,double at,double duration,double midi,double level,double pan,double force=1.,uint64_t seed=7,Bus bus=Bus::Procession){
    double f=hz(midi);
    Trumpeter player(f,seed);
    m.add(bus,"ceremonial natural horn",at,duration,pan,level,bus==Bus::Procession?.72:.57,f,[&](double t){
        return player.sound(t,duration,force);
    });
}

// The second intake follows his glance into the bell. The first little
// piece of the D is the heroic opening, then the player loses the column
// of air. The next effort moves the water with barely a tone left in it.
inline void floodedNote(Mix& m,double at,double length,double level,double pan,bool second,uint64_t seed){
    Trumpeter player(hz(62),seed);
    Random r(seed+7931);
    Band bore(second?410:610,2.72),lip(1540,1.15);
    Low foam(2740);
    double cycle=0.,flutter=1.,jet=0.;
    m.add(Bus::Procession,second?"one last push into the flooded bell":"first drowned note of the call",
          at,length,pan,level,.38,hz(62),[&](double t){
        double u=t/length;
        double squeeze=second?rise(.016,.097,t):rise(.084,.243,t);
        cycle+=DT*(second?11.7:11.3-6.1*u+1.43*sine(4.7*t))*flutter;
        if(cycle>=1.){cycle-=1.;flutter=r.range(.84,1.21);}
        double slug=sm((sine(cycle+.121)+.2)*1.43);
        double escape=mix(second?.69:1.,.055+.64*slug,squeeze);
        escape*=1.-.83*rise(.53,.94,u);
        double sag=1.-(second?.204:.112)*squeeze-(second?.155:.203)*rise(.54,.96,u);
        double pitch=sag-.062*squeeze*(1.-slug)+.012*sine(cycle+.42);
        double stream=r.unit()<.11?r.noise()*1.7:0.;
        double churn=foam(.84*bore(stream)+.36*lip(stream));
        jet+=DT*(179.+47.*slug-93.*u);
        double blockage=(churn+.081*sine(jet))*envelope(t,length,.017,.07)*(1.-escape);
        return player.sound(t,length,second?.76:.95,escape,pitch)+2.17*blockage;
    });
}
}
