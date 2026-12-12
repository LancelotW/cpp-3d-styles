#pragma once
#include "audio.hpp"
#include "accepted_pressure.hpp"

// The cloud has three separate time scales. Long, correlated ground
// motion runs under a changing curtain of air. Irregular fractures and
// their reflections travel over it. At the shore, fragments overtake us.
namespace current {
struct Mark {double t,level,near;};
constexpr Mark history[]={
    {39.48,0,0},{39.67,.014,.05},{40.23,.012,.06},{41.89,.002,.04},
    {43.30,.006,.05},{45.17,.002,.04},{47.47,.003,.06},
    {48.68,.024,.09},{49.42,.046,.15},{50.75,.037,.12},{51.97,.045,.15},
    {53.84,.055,.18},{55.20,.049,.2},{56.91,.057,.23},
    {57.35,.041,.24},{58.80,.036,.21},{60.39,.044,.28},{61.67,.039,.23},
    {63.48,.057,.30},{64.81,.069,.30},{65.23,.071,.28},{66.84,.059,.29},
    {67.68,.089,.33},{68.31,.072,.33},{69.25,.094,.41},{70.36,.071,.34},
    {71.15,.085,.44},{72.43,.093,.5},{74.08,.108,.54},{75.77,.124,.68},
    {76.73,.146,.73},{77.67,.174,.82},{78.42,.202,.93},{79.28,.221,.99},
    {79.86,.189,1.},{80.44,.121,.62},{81.31,.161,.64},{81.87,.202,.91},
    {82.28,.211,.99},{82.94,.184,.89},{83.65,.169,.78},{84.87,.136,.68},
    {85.25,.089,.47},{85.44,0,.41}
};
struct Wind {
    Random air,gravel;Low low{115},belly{490},rim{2920},dust{5110},shift{26};
    Band tearing;double loose=0;
    Wind(uint64_t seed,double middle):air(seed),gravel(seed+1),tearing(middle,.77){}
    double turn(double near){
        double n=air.noise(),p=shift(gravel.noise());
        double grit=.14+.74*near;
        loose*=.795;
        if(gravel.unit()<dt*(370.+4010.*near*near))loose+=gravel.noise();
        double x=n*.74+loose*.78;
        double a=low(x),b=belly(x),c=rim(x),d=dust(x);
        return (.87+2.57*p)*((b-a)*(.26+.57*near)
             +grit*grit*(.246*(c-b)+.082*(d-c)+.318*tearing(loose)));
    }
};
inline void ground(Mix&m){
    Random bed(0x11d044),movement(0x11d15);Wind l(0x117a11,851.),r(0x118b32,1014.);
    Low sub(17.),rock(73.),broad(217.),walls(581.),slow(2.8),quiver(28.);
    Low whL(2040.),whR(2040.);double load=0,friction=0;
    const int start=samples(m.at(history[0].t)),end=min(m.n,samples(m.at(history[std::size(history)-1].t)));
    int next=1;
    for(int i=start;i<end;i++){
        double t=m.nominal(i*dt);
        while(next+1<int(std::size(history))&&t>history[next].t)next++;
        auto a=history[next-1],b=history[next];double u=rise(a.t,b.t,t);
        double level=a.level+u*(b.level-a.level),near=a.near+u*(b.near-a.near);
        double n=bed.noise(),p=slow(movement.noise()),q=quiver(bed.noise());
        load*=.96;friction*=.87;
        if(movement.unit()<dt*(97.+48.*near))load+=movement.noise()*(.43+.57*movement.unit());
        if(movement.unit()<dt*(441.+1782.*near))friction+=movement.noise();
        double source=.91*n+.48*load+.31*friction;
        double f=sub(source),g=rock(source),h=broad(source),j=walls(source);
        double weight=clamp(.91+16.8*p+3.18*q,.39,1.51);
        double core=(1.49*(g-f)+.74*(h-g)+(.09+.143*near)*(j-h))*weight;
        double quay=rise(57.26,57.64,t)*(1-rise(61.56,62.65,t));
        double homes=rise(71.51,73.24,t)*(1-rise(76.46,78.76,t));
        double clearing=1.-.33*quay-.25*homes;
        double x=l.turn(near)*clearing,y=r.turn(near)*clearing;
        core*=1.-.16*quay-.085*homes;
        // The two sides hear common ground motion. Fine debris becomes
        // directional as it reaches the lens and disappears under the ash.
        m.pressure[i].add(level*(core+whL(x)*.75+.23*x),level*(core+whR(y)*.75+.23*y));
    }
}

// Roof timbers and tile courses give way in runs, first on the far side
// of the view, then in the arcades. The initial load carries a short
// resonance. The pieces that spill afterwards lose it on the first bounce.
inline void collapse(Mix&m,double when,double volume,double scale,double pan,uint64_t seed){
    Random timing(seed);
    int count=8+int(timing.unit()*14);double length=timing.between(.23,.53)*scale;
    for(int k=0;k<count;k++){
        double q=k?pow(timing.unit(),1.38):0.;
        double size=k?timing.between(.18,.77):1.;
        double freq=timing.between(84.,171.)/(scale*size);
        double life=timing.between(.021,.057)*scale*size;
        double span=life*5.75,amp=volume*size*(1.-.83*q);
        double side=clamp(pan+timing.between(-.22,.22),-.86,.86);
        Mode beam(freq,life*.81,.177),bay(freq*1.73,life*.54,.067);
        Band block(freq*1.13,2.8),timber(freq*2.22,2.1),fracture(freq*4.76,1.46);
        Low chip(3010.);Random rumble(timing.bits());double spill=0;
        m.source(m.at(when+q*length),m.at(span),side,amp,Bus::Pressure,0,[&](double now){
            double t=m.nominal(now),n=rumble.noise();
            spill*=.76;if(rumble.unit()<.041)spill+=rumble.noise();
            double x=chip(n+.79*spill);
            double y=.62*block(x)+.58*timber(x)+.39*fracture(x);
            double grit=(.17*x+.15*spill)*exp(-t/(life*.22));
            return window(t,span,.0017,.12*span)*(beam()+bay()+exp(-t/life)*y+grit);
        });
    }
}

// A short compression, a longer rarefaction, then the irregular reflections
// that make the hill, walls and openings audible. Each arrival has a fresh
// turbulent wake. These are spatial copies, never a tempo-synchronised echo.
inline void front(Mix&m,double at,double level,double pan,double scale,double direct,uint64_t seed){
    Random arrival(seed);
    for(int j=0;j<7;j++){
        double time=at+(j==0?0.:scale*(j==1?.034:arrival.between(.086,.64)));
        double length=scale*arrival.between(.59,1.26);
        double depth=scale*arrival.between(.0032,.0088)*(j>1?1.7:1.);
        double strength=level*(j==0?1.:j==1?.50:arrival.between(.085,.32));
        double side=j==0?pan:clamp(pan*.43+arrival.between(-.68,.68),-.87,.87);
        double damp=direct*(j==0?1.:.37),scatter=j==0?.45:.81;
        Random rock(arrival.bits());Low base(117./scale),coarse(419./scale),air((551.+2430.*damp)/scale);
        Low broad(46./scale),pressure(23.);Band rubble(169./scale,1.19);
        m.source(m.at(time),m.at(length),side,strength,Bus::Pressure,0,[&](double actual){
            double t=m.nominal(actual),n=rock.noise(),u=t/depth;
            double a=base(n),b=coarse(n),c=air(n),s=broad(n);
            double shock=.81*(1-u)*exp(-u);
            double crack=(.34*(b-a)+.65*damp*(c-b)+.54*rubble(n))*exp(-t/(.031*scale));
            double swell=(.55+scatter*clamp(.45+6.72*pressure(rock.noise())))*
                       (1.27*(a-s)+.62*(b-a))*exp(-t/(.239*scale));
            return (shock+crack+swell)*window(t,length,depth*.285,.125*length);
        });
    }
}

// Progressively nearer showers. Within each family larger fragments lead,
// excite lower and longer modes, and shed a short train of smaller chips.
inline void shatter(Mix&m,double start,double end,double level,double near,double pan,
                    int number,uint64_t seed){
    Random events(seed);
    for(int j=0;j<number;j++){
        double q=events.unit(),at=start+(end-start)*q;
        double size=pow(events.unit(),3.1);
        double length=events.between(.039,.135)*(.46+1.59*size);
        double f=events.between(210.,744.)/(.71+2.4*size);
        double side=clamp(pan+events.between(-.64,.64)*(.27+.73*near),-.94,.94);
        double amp=level*(.13+.87*size)*events.between(.37,1.)*window(q,1,.09,.22);
        double life=length*events.between(.094,.173);
        Random chip(events.bits());Low slow(170.),surface((611.+near*near*3111.)/(.87+.44*size));
        Band stone(f,1.4),tile(f*2.73,1.63),ridge(f*4.21,1.1);
        double second=events.between(.17,.39)*length,burst=0;
        m.source(m.at(at),m.at(length),side,amp,Bus::Pressure,0,[&](double actual){
            double t=m.nominal(actual),n=chip.noise(),d=max(0.,t-second);
            double shape=exp(-t/life)+.29*rise(second,second+.001,t)*exp(-d/(life*.6));
            burst*=.69;if(chip.unit()<.046)burst+=chip.noise();
            double z=surface(.59*n+.71*burst);
            return window(t,length,.00091,.13*length)*shape*
                   (.98*stone(z)+.76*tile(z)+.59*ridge(z)+.42*near*(z-.83*slow(z)));
        });
    }
}
inline void eruption(Mix&m){
    if(!m.use("pressure"))return;
    ground(m);
    Pressure warning(m);
    warning.cell(39.500,42.0,.023,-.19,.11);
    warning.cell(39.535,29.1,.016,.08,-.06);
    warning.cell(39.670,57.8,.009,.18,.15);
    struct Shock{double time,level,side,scale,direct;};
    const Shock wave[]={
        {39.50,.027,-.16,1.72,.08},{39.86,.013,.09,1.43,.09},
        {43.16,.008,-.29,1.85,.035},
        {48.91,.063,-.12,1.29,.33},{49.043,.030,.025,1.65,.23},
        {49.773,.016,.22,1.48,.12},{51.69,.024,-.31,1.76,.14},
        {52.007,.029,-.20,1.11,.18},{54.17,.031,.18,1.67,.21},
        {55.402,.023,.31,1.63,.24},{56.91,.021,-.30,1.18,.14},
        {58.655,.014,-.4,1.36,.23},{61.82,.022,-.29,1.39,.17},
        {64.365,.032,.17,1.42,.23},{65.47,.026,-.42,1.65,.18},
        {67.57,.045,.07,1.21,.32},{68.922,.036,-.24,1.31,.28},
        {70.459,.019,.12,1.74,.21},{71.74,.021,-.47,1.39,.24},
        {73.399,.032,.41,1.22,.22},{74.606,.039,.20,1.33,.26},
        {75.764,.049,-.32,.94,.35},{76.59,.043,.22,1.04,.36},
        {77.157,.032,.18,.92,.47},{78.313,.044,-.32,.86,.58},
        {79.48,.043,.41,1.20,.52},{79.79,.056,-.12,.89,.68},
        {80.453,.032,-.54,1.12,.33},{81.403,.041,-.53,.90,.58},
        {82.06,.060,-.24,.89,.67},{82.27,.049,.28,.95,.69},
        {82.801,.038,.47,1.23,.61},{83.95,.034,-.12,1.64,.34}
    };
    int id=0;for(auto e:wave)front(m,e.time,e.level,e.side,e.scale,e.direct,0x11e300+(++id)*107);
    collapse(m,49.53,.011,1.48,-.21,1269);
    collapse(m,52.83,.014,1.42,.13,1270);
    collapse(m,55.23,.012,1.52,-.29,1271);
    collapse(m,63.93,.019,1.39,-.41,1272);
    collapse(m,70.09,.012,1.03,-.27,1273);
    collapse(m,71.93,.018,1.66,.38,1274);
    collapse(m,73.16,.036,1.27,.46,1275);
    collapse(m,73.46,.021,.73,.25,1276);
    collapse(m,74.86,.034,1.41,.11,1277);
    collapse(m,75.37,.037,1.24,-.11,1278);
    collapse(m,76.56,.059,1.05,-.48,1279);
    collapse(m,76.73,.039,.78,-.19,1280);
    collapse(m,77.78,.069,1.32,.07,1281);
    collapse(m,78.27,.061,1.18,-.32,1282);
    collapse(m,78.89,.055,.86,-.34,1283);
    collapse(m,79.66,.047,.93,.14,1284);
    collapse(m,81.62,.034,.81,-.48,1285);
    collapse(m,82.29,.069,.95,.19,1286);
    shatter(m,48.98,51.06,.016,.21,-.07, 21,413);
    shatter(m,52.44,57.08,.009,.20,-.12, 31,414);
    shatter(m,63.12,67.48,.012,.33,-.20, 38,415);
    shatter(m,68.73,70.64,.014,.41,-.12, 21,416);
    shatter(m,71.17,77.54,.018,.46,.38,106,417);
    shatter(m,74.83,78.87,.024,.67,-.16,135,418);
    shatter(m,77.03,79.97,.032,.85,-.12,202,419);
    shatter(m,78.45,80.30,.038,.96,.30,143,420);
    shatter(m,80.64,81.89,.018,.58,-.42, 31,421);
    shatter(m,81.55,82.54,.037,.95,-.45,124,422);
    shatter(m,82.05,83.43,.032,.88,.37,167,423);
    shatter(m,82.99,84.94,.019,.56,.22,106,424);
}
}
