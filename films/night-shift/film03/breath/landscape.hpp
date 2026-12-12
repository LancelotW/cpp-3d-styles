#pragma once
#include "lake.hpp"

struct Landscape {
    Mix &m;Random nature{0x72656463726f776eULL};
    void reed(double at,double len,double v,double pan,double colour=1.){
        Random air(nature.bits()),motion(nature.bits());Low low(1150.*colour),floor(170.*colour),gesture(18.);FibreGrains fibres;
        Band grass(2150.*colour,.81);double grit=0;
        m.source(at,len,pan,.023*v,Bus::World,.12,[&](double t){
            double n=air.noise(),p=clamp(.70+gesture(motion.noise())*7.5,.22,1.2);
            grit*=.81;if(air.unit()<.0024){grit+=air.noise();fibres.fire(air,.34,colour*.73);}
            return (.70*low(n)-.51*floor(n)+.21*grass(grit)+.44*fibres.tick())*window(t,len,min(.19,len*.3),min(.24,len*.34))*p;
        });
    }
    void fold(double at,double len,double v,double pan){
        reed(at,len,v,pan,.75);
        for(int j=0;j<3;j++)reed(at+.08+j*.19,.16,v*.28,pan+(j-1)*.027,1.17);
    }
    void call(double at,double len,double v,double pan,bool reply){
        // A coupled, irregular syrinx-like source through a long resonant
        // tract. The rough onset and unequal pulses keep this an animal voice,
        // not a clean oscillator, flute chirp, brass note or alarm.
        Random breath(nature.bits()),voice(nature.bits());Low wander(21.),pressure(37.),distance(2180.);
        Band throat(930.,.92),beak(1890.,1.02),rasp(2390.,.76);
        double ph=.03,sub=.17,cycle=0,jitter=1.,force=1.;const double f=reply?727.:626.;
        m.source(at,len,pan,.0071*v,Bus::World,.20,[&](double t){
            const double u=t/len,drift=wander(voice.noise())*27.,rough=pressure(voice.noise())*14.;
            const double contour=(t<.115?.83:1.01)-.040*smooth((u-.66)/.34);
            ph+=dt*f*contour*(jitter+.014*drift);sub+=dt*f*.497*contour;
            if(floor(ph)!=cycle){cycle=floor(ph);jitter=voice.between(.915,1.085);force=voice.between(.63,1.17)*(int(cycle)%2?.71:1.);}
            double glottis=0.;for(int h=1;h<=8;h++)glottis+=wave(ph*h+.018*h*h)*std::pow(double(h),-.91);
            const double coupled=wave(ph+.22*wave(sub))+.51*wave(2*ph+.34*wave(sub+.18))+.19*wave(3*ph+.39*wave(sub+.31));
            glottis=.18*glottis+.82*coupled;
            glottis=force*glottis+.23*wave(sub)+.13*wave(ph*1.493+.13);
            const double crack=.39*std::sqrt(1./rasp.a)*rasp(breath.noise())*(.62+.38*std::exp(-t*13.));
            const double onset=.21*std::exp(-sq((t-.043)/.025));
            const double cry=t>.067?window(t-.067,len-.067,.039,reply?.16:.24):0.;
            const double a=(onset+cry)*(1.+.072*rough);
            const double coarse=1.-.16*std::exp(-sq((u-.49)/.042))-.14*std::exp(-sq((u-.72)/.034));
            double y=.11*glottis+.48*throat(glottis)+.27*beak(glottis)+crack;
            return distance(y)*a*coarse;
        });
    }
    void wick(double at,double len){
        Random n(nature.bits());Low pulp(570.),bass(88.);Band edge(1190.,.7);
        m.source(at,len,0.,.0068,Bus::World,.07,[&](double t){
            double x=n.noise();const double p=.42+.58*sq(sin(pi*(t/.81+.1)));
            return (.76*pulp(x)-.60*bass(x)+.11*edge(x))*window(t,len,.36,.35)*p;
        });
    }
};
inline void landscape(Mix &m){
    if(!m.use("world")&&!m.use("calls"))return;
    Landscape l{m};const auto &c=m.picture;
    // Preserve the two seeds and the difference in register. The smaller
    // crane is heard first and the original impression only then answers.
    Random voices=l.nature;
    Landscape first{m,voices};first.nature.bits();first.nature.bits();
    first.call(c.at(42.90),c.at(.82),.60,.24,true);
    l.call(c.at(44.25),c.at(25./24.),.76,-.21,false);
    if(m.stem=="calls")return;
    l.wick(c.at(34.60),c.at(2.70));l.reed(c.at(37.30),.44,.22,.19,.85);
    Random splashes(0x6d6172736877696eULL),feathers(0x77696e7465726169ULL);
    for(auto s:lake::feet)lake::water(m,Random(splashes.bits()),s);
    for(auto s:lake::strokes)lake::wing(m,Random(feathers.bits()),s);
    l.fold(c.hit(50.15),.47,.23,-.24);l.fold(c.hit(52.90),.53,.19,.24);
    l.reed(c.hit(53.785),.20,.33,.10,1.15);
    l.reed(c.hit(54.39),.13,.28,.23,1.26);
    l.fold(c.at(56.66),1.28,.53,-.23);l.fold(c.at(56.95),1.04,.39,.24);
    l.reed(c.at(61.72),.45,.24,.05,.9);
    l.fold(c.at(62.26),.78,.31,-.22);l.fold(c.at(62.65),.72,.27,.21);
    // The foreground reed rushes vanish as the ridge clears.
    l.reed(c.at(68.13),.68,.39,-.52,.81);l.reed(c.at(68.79),.69,.33,.54,.87);
    l.reed(c.at(69.56),.59,.26,-.43,.74);
    l.reed(c.at(77.07),.71,.16,.42,.78);
    l.fold(c.at(78.0),1.22,.32,-.21);l.fold(c.at(79.31),1.39,.27,.22);
    l.reed(c.at(81.05),.63,.06,-.31,.61);
}
