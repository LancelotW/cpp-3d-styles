#pragma once
#include "water.hpp"

// The same outdoor bath heard from the stands, the platform and the tiles.
// These events recede on the two looks down. The audience is on the dry
// side of the water, and the close views of the family stay private.
namespace lido {
inline void breeze(Mix& m,double from,double to,double pan,double strength,uint64_t seed){
    Random r(seed);double len=to-from,k=r.between(.83,1.2),phase=r.unit();
    Band canvas(153.*k,.97),rail(345.*k,.69),flags(970.*k,.74);Low gust(2.7),gust2(12.);
    m.source(from,len,pan,.00113*strength,Bus::World,.18,[&](double t){
        double wind=.63+.21*wave(.38*t+phase)+.12*wave(.84*t)+9.*gust(r.noise());
        double low=.54*norm(canvas,r.noise())+.61*norm(rail,r.noise());
        double bright=.28*norm(flags,r.noise())*(.72+5.*gust2(r.noise()));
        return (low+bright)*clamp(wind,.16,1.15)*window(t,len,min(.61,.25*len),min(.81,.28*len));
    });
}
// Water runs along the tile lip, turns a corner and drains through the grille.
inline void gutter(Mix& m,double at,double len,double pan,double strength,uint64_t seed){
    Random r(seed);
    for(double u=0.;u+.55<len;u+=r.between(.48,1.18)){
        double x=pan+r.between(-.29,.29),size=r.between(.72,1.28),tail=min(len-u,r.between(.76,1.67));
        double v=strength*size*(.52+.48*sin(pi*u/len));
        water::froth(m,at+u,tail,.21*size,x,.00197*v,.85*size,r.bits(),.74);
        water::fan(m,at+u+.10,tail-.15,x,.22,21,.00154*v,2.1*size,r.bits());
    }
}
inline void stands(Mix& m,double from,double to,double strength,double pan,uint64_t seed){
    Random people(seed);
    // Dissolve overlapping vowel fragments into the acoustics of the arcade.
    for(int k=0;k<11;k++){
        double size=people.between(.80,1.24),pitch=people.between(112.,175.)*size;
        double x=clamp(pan+people.between(-.63,.63),-.87,.87);
        for(double a=from+people.between(0.,.65);a<to-.21;a+=people.between(.81,1.65)){
            double len=min(to-a,people.between(.51,1.16)),phase=people.unit(),rate=people.between(2.8,5.4);
            double f0=people.between(.91,1.08)*pitch;
            Random r(people.bits());Band mouth(size*people.between(450.,780.),1.7),nose(1430.*size,1.2);
            Low lip(1560.),inflection(8.);double u=0;
            m.source(a,len,x,.00089*strength,Bus::World,.64,[&](double t){
                double syllable=wave(phase+rate*t),q=t/len;
                u+=dt*f0*(1.+.074*syllable+.048*sin(pi*q)+.63*inflection(r.noise()));
                double y=.30*wave(u)+.24*wave(2*u+.2)+.19*wave(3*u)+.14*wave(4*u+.3)+.09*wave(6*u);
                double vowel=.72*mouth(y)+.43*nose(y)+.32*y;
                double murmur=lip(vowel+.38*r.noise());
                return murmur*(.67+.33*syllable)*window(t,len,.088,.14);
            });
        }
    }
}
inline void applause(Mix& m,double from,double len,double pan,double strength,uint64_t seed){
    // A few rows of polite hands. Different body sizes and individual tempi.
    Random group(seed);
    for(int i=0;i<26;i++){
        double x=pan+group.between(-.65,.65),pace=group.between(.235,.461),size=group.between(.70,1.47);
        double entrance=group.between(0.,.47),exit=len*group.between(.60,1.);
        for(double t=entrance;t<exit;t+=pace*group.between(.91,1.11)){
            Random r(group.bits());double f=602.*size*r.between(.88,1.15);
            Mode palm(f,.006,.48),finger(2.17*f,.003,.27);
            Band slap(f*1.48,1.22),crack(f*4.14,.81);Low far(i<5?5300.:3650.);
            double v=strength*group.between(.54,1.12)*window(t,len,.15,.57);
            double fold=r.between(.0021,.0067),ring=r.between(.004,.0081);
            m.source(from+t,.093,x,(i<5?.012:.0057)*v,Bus::World,.71,[&](double u){
                double n=r.noise(),a=.62*norm(slap,n)+.57*norm(crack,n);
                double peak=exp(-u/ring)+.58*exp(-sq((u-fold)/.0011));
                return far(a*peak+palm()+finger())*window(u,.093,.00048,.021);
            });
        }
    }
}
inline void afternoon(Mix& m){
    struct View {double from,to,level;};
    const View air[]={
        {0.,5.39,.81},{5.56,9.86,.93},{13.25,18.36,.72},{21.36,28.40,.66},
        {28.21,37.31,.78},{36.18,39.86,1.12},{40.73,43.90,.19},{43.50,46.78,.52},
        {46.36,50.38,.57},{49.46,54.29,.27},{54.24,61.89,.77},{60.91,63.66,.79},
        {67.28,73.35,.87},{73.16,78.56,.90},{77.21,82.97,.93},{82.57,85.31,.61},
        {86.58,89.18,.53},{88.94,92.24,.35},{91.77,97.30,.63},
        {104.37,110.84,.73},{110.12,114.67,.54},{114.24,119.91,.62}
    };
    uint64_t seed=21030942;
    for(auto v:air){
        breeze(m,v.from,v.to,-.64,v.level,seed++);
        breeze(m,v.from,v.to,.67,.88*v.level,seed++);
    }
    gutter(m,.03,5.33,-.36,.80,seed++);
    gutter(m,7.20,2.44,.42,.58,seed++);
    gutter(m,13.23,4.42,-.49,.81,seed++);
    gutter(m,21.48,5.28,.46,.78,seed++);
    gutter(m,36.89,2.54,-.29,.35,seed++);
    gutter(m,54.17,4.67,-.41,.85,seed++);
    gutter(m,60.29,3.38,.49,.56,seed++);
    // The eyeline comes back to the surface before either cap emerges.
    gutter(m,together::above-.21,3.52,-.52,1.41,seed++);
    gutter(m,together::above-.06,4.33,.43,1.08,seed++);
    gutter(m,105.02,5.14,.51,.81,seed++);
    gutter(m,110.26,4.32,-.54,.58,seed++);
    gutter(m,114.48,5.38,.47,.84,seed++);
    stands(m,2.84,5.47,2.85,.19,seed++);
    stands(m,10.48,11.06,.86,.08,seed++);
    stands(m,13.23,15.72,1.62,.14,seed++);
    stands(m,20.72,23.84,1.78,-.10,seed++);
    stands(m,26.33,28.79,.94,-.22,seed++);
    stands(m,36.62,39.88,1.09,.20,seed++);
    stands(m,43.79,46.52,.45,-.26,seed++);
    stands(m,54.16,57.87,1.37,.25,seed++);
    stands(m,60.41,63.69,1.64,-.36,seed++);
    stands(m,72.31,75.49,.62,-.23,seed++);
    stands(m,104.42,109.16,.71,.24,seed++);
    applause(m,10.35,.79,.14,.97,seed++);
    applause(m,13.22,1.49,.14,.52,seed++);
    applause(m,20.61,2.16,-.08,.84,seed++);
}
}
