#pragma once
#include "audio.hpp"

// Three reaches of the cove heard from sand height. The pressure wave
// precedes the foam. Each patch of air arrives, collapses and drains on its
// own schedule. Keep the run-in audible across the change of lens at 22 s.
struct Cove {
    Mix &m;
    Random rng{0x63726573746c696eULL};

    void breaker(double at,double crest,double end,double strength,double pan,
                 double width,double near=0.,double sweep=.17){
        for(int bank:{-1,0,1}){
            Random air(rng.bits()),rock(rng.bits());
            Low bed(42.),deep(168.),body(520.+210.*near),mist(1850.+1230.*near),
                soft(1470.+2140.*near),shingle(988.+1850.*near),wind(5.6),sheet(22.);
            Band roll(315.+120.*near,.75),spindrift(1320.+580.*near,.72);
            const double start=at+bank*sweep*.38;
            const double peak=crest+bank*sweep+rng.between(-.065,.065)-start;
            const double length=end-start+bank*sweep*.33;
            const double breakTime=.22+.23*near;
            const double accent=(bank?.75:1.)*(1.+rng.between(-.11,.11));
            m.source(start,length,pan+bank*width,.028*strength*accent,Bus::World,0.,[&](double t){
                const double front=rise(0.,peak,t)*(1.-rise(peak+.13,length,t));
                const double swell=.54+.46*std::exp(-sq((t-peak+.09)/(.28+.28*peak)));
                const double curl=rise(peak*.48,peak+.04,t)*(1.-rise(peak+breakTime,length,t));
                const double spray=std::exp(-sq((t-peak-.14)/(.24+.39*near)));
                const double gain=clamp(.84+wind(rock.noise())*8.2,.39,1.34);
                const double boil=clamp(.63+sheet(rock.noise())*8.5,.21,1.18);
                double n=air.noise(),flat=bed(n),low=deep(n),warm=body(n);
                // Adjacent bands share the moving water. The top octave
                // belongs to individual bubbles, never to white excitation.
                double mass=1.07*(low-.89*flat)+(.28+.14*near)*(warm-.74*low)+.15*roll(n);
                double veil=(mist(n)-warm)*(.09+.14*near)+.11*spindrift(n);
                return shingle(soft(mass*front*swell*gain+veil*curl*(.31+.82*spray)*boil))
                    *window(t,length,.058,.16);
            });
        }
    }

    // A pocket of trapped air shrinks on release. Its frequency climbs
    // slightly as the bubble vanishes. Many overlapping lifetimes make the
    // granular close fizz. Rare larger pockets empty from the shell's lip.
    void bubble(double at,double pan,double level,double f,double life){
        const double a=rng.between(.035,.22),p=rng.between(.0,1.);
        const double length=life*6.1;
        Random burst(rng.bits());Band splash(f*1.44,.9);Low wall(4250.);
        m.source(at,length,pan,level,Bus::World,0.,[&](double t){
            double age=t/life;
            double phase=f*(t*(1.+a)-life*a*(1.-std::exp(-age)));
            return wall(wave(phase+p)+.23*wave(phase*1.81)+.47*splash(burst.noise()))
                  *std::exp(-age)*window(t,length,.00036,life*1.3);
        });
    }
    void foam(double start,double length,double x,double dest,double power,int pockets,double lower){
        for(int j=0;j<pockets;++j){
            const double u=rng.unit(),c=start+length*u;
            const double front=x+u*(dest-x)+rng.between(-.25,.25);
            const double level=power*std::sin(pi*(.10+.8*u))*rng.between(.34,1.23);
            const int grains=4+int(rng.unit()*13.);
            const double spread=rng.between(.007,.071);
            for(int i=0;i<grains;++i){
                double f=lower*std::exp2(rng.between(.0,2.51));
                double life=rng.between(.0017,.0042)*std::sqrt(1260./f);
                const double when=c+spread*sq(rng.unit()),pos=front+rng.between(-.07,.07);
                bubble(when,pos,.00175*level*rng.between(.26,1.),f,life);
            }
        }
    }
    void draw(double at,double length,double v,double pan){
        Random r(rng.bits()),gesture(rng.bits());Low body(1060.),bed(213.),motion(18.),film(3630.);
        Band sand(2370.,.68);double chip=0;
        m.source(at,length,pan,.028*v,Bus::World,0.,[&](double t){
            double p=clamp(.56+motion(gesture.noise())*5.8,.1,1.);
            chip*=.71;
            if(r.unit()<dt*(430.+1930.*p))chip+=r.noise();
            double y=.58*body(chip)-.46*bed(chip)+.14*sand(chip)+.13*film(chip);
            return y*window(t,length,.066,.32)*p;
        });
    }
};

inline void ocean(Mix&m){
    if(!m.use("sea"))return;
    Cove s{m};
    // The open horizon has depth but no constant noise floor. Each row
    // specifies the start of a swell, the shore break and the last runout.
    struct Distant{double at,crest,end,force,x;};
    const Distant offshore[]={
      {-2.4, .96, 4.66,.175,-.27}, {1.68,4.15,7.81,.14,.32},
      {4.68,6.43,10.11,.16,-.19}, {7.97,10.78,13.43,.147,.18},
      {10.81,12.66,16.04,.12,-.05},{13.46,16.09,19.72,.17,.26},
      {15.97,18.77,22.11,.27,-.21},
      {24.96,27.55,31.6,.17,-.19},{28.53,30.78,34.67,.16,.06},
      {31.64,34.47,37.13,.12,-.18},{34.61,36.88,40.42,.13,.23},
      {37.74,39.93,43.17,.115,-.28},{40.69,42.96,46.21,.22,.13},
      {43.28,45.42,49.45,.15,-.06},{47.06,49.16,52.61,.16,.22},
      {49.64,51.97,55.04,.14,-.13},{52.06,54.68,58.83,.14,.07},
      {55.39,57.94,60.41,.185,-.28},{57.75,60.71,64.23,.13,.12},
      {60.79,63.31,67.23,.17,-.19},{63.84,66.81,70.84,.119,.16},
      {67.84,70.39,74.6,.14,-.1},{71.02,73.93,77.48,.168,.22},
      {74.47,76.2,79.29,.103,-.24},{76.49,79.33,82.22,.108,.19},
      {79.52,82.12,84.29,.132,-.08},
      // The camera descends into the lee of the cap. Tide almost gone.
      {82.65,84.31,87.1,.041,.17},{84.95,87.39,90.92,.143,-.09},
      {87.63,90.33,93.71,.155,.28},{90.42,92.55,95.67,.12,-.20},
      {93.18,95.37,99.87,.204,.15},{95.6,97.39,100.5,.182,-.16}
    };
    for(const auto &q:offshore)s.breaker(q.at,q.crest,q.end,q.force,q.x,.60,.06,.21);

    // The slow offshore crest launches a fast shore break. The latter
    // travels from right to left in windfall, in front of the little crab.
    s.breaker(18.89,20.83,23.48,.66,-.08,.59,.38,-.29);
    s.breaker(20.79,22.47,24.39,.74,.38,.49,.64,-.215);
    s.breaker(21.77,23.12,25.77,.90,.11,.64,.94,-.205);
    s.breaker(22.62,24.31,26.14,1.08,.19,.66,1.,-.147);
    s.breaker(23.96,24.84,27.26,.47,.34,.42,.82,-.09);
    // Short secondary collapses are staggered across the longer front.
    // The biggest one follows the water curling around the prize shell.
    s.breaker(23.39,23.75,24.66,.42,-.15,.24,.89,-.070);
    s.breaker(24.11,24.49,25.22,.56,.42,.27,.96,-.058);
    s.breaker(24.72,25.08,25.55,.29,.35,.23,.90,.086);
    s.foam(21.93,1.29,.79,.37,.55,85,680.);
    s.foam(22.68,1.75,.71,-.38,1.,199,490.);
    s.foam(23.85,1.92,.24,-.64,1.18,247,465.);
    s.foam(24.26,1.31,.72,.22,1.26,145,312.);
    s.foam(23.57,.61,.04,-.40,.85,71,360.);
    s.foam(24.39,.46,.51,.22,1.29,59,260.);
    s.foam(24.92,.53,.31,.03,.87,49,387.);
    s.draw(24.61,2.18,.49,.14);
    s.draw(25.31,1.42,.30,-.25);
    s.draw(26.31,1.56,.28,.16);
    s.foam(25.41,1.43,-.39,.30,.69,87,415.);
    s.foam(26.29,1.18,.25,.15,.45,53,645.);
    for(auto q:{std::array<double,3>{24.415,.38,421.},{24.512,.48,677.},
                std::array<double,3>{24.587,.44,547.},{25.346,.24,482.},
                std::array<double,3>{25.421,.19,672.},{26.216,.15,896.},
                std::array<double,3>{26.857,.18,1362.},{27.168,.23,1478.}}){
        s.bubble(q[0],q[1],.0033,q[2],.0086);
        s.bubble(q[0]+.011,q[1]-.041,.0019,q[2]*1.41,.0036);
    }
}
