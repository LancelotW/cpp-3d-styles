#pragma once
#include "perspective.hpp"
#include "footfalls.hpp"
#include "../intercept/wetbeats.hpp"

struct WetWorld {
    Mix&m;
    // The small wet impact precedes the entrained bubble. The latter
    // rises in pitch as it contracts. Never put the same ping on a toe.
    void drop(double at,V point,double v,uint64_t seed){
        auto p=acoustics::at(at,point,1.2);Random r(seed);
        double ph=0.,size=.65+.38*v,frequency=r.between(812.,1227.)/size;
        Mode skin(r.between(438.,677.),.009,.18),rim(r.between(2210.,3220.),.005,.115);
        Band splash(2300.,.76);Low wet(3350.);
        m.source(m.picture.at(at),.16,p.pan,.020*v*p.level,Bus::Studio,.38,[&](double t){
            double u=max(0.,t-.0051);
            ph+=frequency*(1.-.23*std::exp(-u*54.))*dt;
            double bubble=wave(ph)*rise(0.,.0034,u)*std::exp(-u/.019);
            double n=r.noise();
            return (.26*bubble+skin()+rim()+(.62*wet(n)+.65*splash(n))*std::exp(-t/.0078))*window(t,.16,.00061,.032);
        });
        fleck(at+.041,p.pan+.069,.62*v,seed+917);
        fleck(at+.059,p.pan-.061,.41*v,seed+541);
    }
    void pad(double at,V point,double v,uint64_t seed,bool release=false){
        auto p=acoustics::at(at,point,1.5);Random r(seed);
        double stick=r.between(.004,.010),depth=r.between(.82,1.17);
        Band slap(940./depth,.85),water(2490.,1.45),suction(562./depth,1.96);
        Low wet(release?2860.:1810.),distance(1050.+2430.*rise(.08,.51,v));
        Mode palm(r.between(163.,246.),.016,release?.045:.235);
        m.source(m.picture.at(at),.13,p.pan,.025*v*p.level,Bus::Studio,.38,[&](double t){
            double n=r.noise();
            double onset=std::exp(-t/(release?.0033:.0063));
            double heel=sq(max(0.,1.-std::abs(t-stick)/.0047));
            double spread=std::exp(-t/(release?.013:.019));
            return distance(palm()+(.84*wet(n)+.67*slap(n))*onset+.45*water(n)*(spread+heel)
                    +suction(n)*(release?1.38:.41)*spread)*window(t,.13,.0015,.033);
        });
        if(v>.39)for(int i=0;i<4;i++){
            double delay=r.between(.007,.058),pan=r.between(-.16,.16),weight=r.between(.29,.71);
            fleck(at+delay,p.pan+pan,v*weight,seed+153+i*89);
        }
    }
    // Different-sized throats. Each air packet excites the same moving
    // membrane, with a small unvoiced opening and a loose, low release.
    void call(double at,V point,double v,uint64_t seed,double size=1.,double duration=.31){
        auto p=acoustics::at(at,point,1.83);Random r(seed);
        bool lead=seed==71001,last=seed==76001;
        double frequency=r.between(222.,263.)/size;
        double pulses=r.between(11.3,18.7)/size;
        double push=r.between(.095,.21),fall=r.between(.11,.29);
        double pre=lead?at-wetbeats::catchInThroat:r.between(.009,.035);
        double phase=.13,cycle=.81,flutter=r.unit(),pressure=1.,jitter=0.;
        Band pouch(488./size,2.3),fold(769./size,3.5),mouth(1280./size,2.77),rasp(2080./size,1.81);
        Low wind(1440.),instability(43.),air(4100.);
        double level=(last?.58:p.level)*.041*v;
        double pan=last?-.28:p.pan;
        m.source(m.picture.at(at-pre),duration+pre+.09,pan,level,Bus::Studio,.47,[&](double t){
            double voice=t-pre,u=clamp(voice/duration),n=r.noise();
            double grit=instability(n);
            flutter+=(pulses*(1.14-.29*u+.16*wave(u*.77)+.52*grit))*dt;
            double packet=.29+.71*std::pow(.5+.5*wave(flutter-.138),1.72);
            double f=frequency*(1.+push*wave(.71*u)-fall*sq(u)+.30*grit+.046*wave(flutter));
            phase+=f*(1.+jitter)*dt;
            if(phase>=1.){phase-=1.;pressure=r.between(.79,1.19);jitter=r.between(-.054,.054);}
            cycle+=f*.486*dt;
            double open=sq(std::sin(pi*min(1.,phase/.29)));
            double glottis=(1.20*open-.17+.12*wave(cycle)+.23*wave(phase+.08))*pressure;
            double moving=(.7*air(n)+.4*wind(r.noise()))*(.45+.55*open);
            double onset=window(t,pre+.018,.009,.017);
            double breath=window(voice,duration,.012,duration*.30);
            double source=(glottis+.93*moving)*packet*breath*(1.-.14*u)+.47*moving*onset;
            double reed=.71*pouch(source)+.74*fold(source)+.68*mouth(source)+.37*rasp(source);
            return std::tanh(1.29*reed)*window(t,duration+pre+.09,.003,.041);
        });
    }
    void fleck(double at,double pan,double v,uint64_t seed){
        Random r(seed);Low wet(r.between(1440.,5470.));
        Mode ring(r.between(680.,2710.),r.between(.0041,.0099),r.between(.043,.16));
        double life=r.between(.0029,.0094);
        m.source(m.picture.at(at),.067,pan,.0038*v,Bus::World,.61,[&](double t){
            return (ring()+wet(r.noise())*std::exp(-t/life))*window(t,.067,.00081,.017);
        });
    }
};
// Pin is the only contact shot exposed on a slowed road clock.
// Map the on-screen ripples back to the exact water events.
inline double pinTime(double road){
    auto first=choice::cuts[choice::PIN];
    return first.first/24.+(road-first.road)/choice::factor(choice::PIN);
}
inline void wildlife(Mix&m){
    if(!m.use("toads"))return;
    WetWorld w{m};
    w.call(wetbeats::croak,pond::hero(float(wetbeats::croak-4))+V(.04,.06,0),1.,71001,1.,.291);
    for(int side:{-1,1}){
        w.pad(pinTime(choice::firstLanding-choice::firstDuration+.006*side),V(.436,0,2.427+side*.049),.33,71100+side+1,true);
        w.pad(pinTime(choice::firstLanding-.008*side),V(.947,0,2.46+side*.048),.69,71110+side+1);
        w.pad(pinTime(choice::firstLanding+.021-.007*side),V(.853,0,2.46+side*.042),.37,71120+side+1);
    }
    V start(.9,0,2.46);int cue=0;
    for(const auto&j:pond::leaps){
        V end=start+V(j.dist,0,j.drift);
        for(int side:{-1,1}){
            w.pad(j.a+4.+.004*side,start+V(-.041,0,side*.047),.43,72000+cue++,true);
            w.pad(j.b+4.-.010*side,end+V(.046,0,side*.049),.79,72000+cue++);
            w.pad(j.b+4.+.033-.008*side,end+V(-.046,0,side*.046),.44,72000+cue++);
        }
        start=end;
    }
    // Recover crossings, releases and landings from the actual cast.
    auto migration=wetsteps::crossing();
    for(auto step:migration.contacts){
        V point(step.x,0,step.z);
        double v=(step.lift?.37:.74)*step.scale;
        if(step.number>1&&step.number!=migration.inFocus)v*=.46-.14*rise(85.6,87.1,step.time);
        uint64_t seed=74539+step.number*2017+step.index*5+int(step.lift);
        w.pad(step.time,point,v,seed,step.lift);
        if(!step.lift&&step.number<2)w.pad(step.time+.029,point+V(-.063,0,.012),v*.41,seed+2);
    }
    // Across the verge, a deep short reply, two smaller voices, then
    // the big animal in focus. Give the folding headlamps their own turn.
    w.call(80.78,V(2.7,.05,7.9),.60,75000,1.32,.267);
    w.call(83.57,V(-2.8,.05,9.),.62,75053,.76,.179);
    w.call(86.61,V(2.7,.05,10.1),.37,75106,1.14,.331);
    w.call(88.83,V(-2.8,.05,11.2),.64,75159,.82,.223);
    w.call(91.69,V(2.7,.05,12.3),.24,75212,.87,.146);
    w.call(94.18,V(migration.finalX,.05,migration.finalZ),.58,75265,1.11,.284);
    w.call(99.35,V(-2.04,.06,12.79),.53,76001,.86,.224);
}
inline void rain(Mix&m){
    if(!m.use("world"))return;
    WetWorld w{m};
    // Once both bodies are stationary the only thing to touch the road
    // is the witness drop from the mirror. See intercept/drop.hpp.
    auto space=choice::cuts[choice::SPACE];
    auto screen=[&](double road){return space.first/24.+(road-space.road)/choice::factor(choice::SPACE);};
    auto bead=choice::coach(acoustics::screenDrive(screen(57.547),1),V(.987,.8075,.493));
    double fall=(sqrt(sq(.064)+19.612*max(0.,bead.y-.0042))-.064)/9.806;
    w.drop(screen(57.547+fall),V(bead.x+.016*fall,0,bead.z+.018*fall),.34,81000);
    w.drop(63.91,V(.976,0,2.488),.96,81001);
    w.drop(wetbeats::bead,pond::hero(61.84)+V(.061,0,.012),.48,81002);
    Random r(0x737072696e6772ULL);
    // Fine rain beyond the verge. Overlapping splashes in the trees
    // run together beneath the individual landing sounds on the road.
    // The open side of the gully turns towards us as the lamps fold.
    for(int side:{-1,1}){
        Random fine(0x66696e6572ULL+side*113);
        Low wash(1710.),gust(4.7),rim(3690.),pool(305.);
        Band branch(960.+137.*side,.76),stone(2200.-231.*side,1.27);
        double pan=.77*side;
        m.source(0.,m.n*dt,pan,.00221,Bus::World,.33,[&](double seconds){
            double t=m.picture.nominal(seconds),n=fine.noise(),flutter=gust(n);
            double depth=.27+.53*rise(50.7,52.,t)+.49*rise(60.,62.,t)+.19*rise(85.5,89.5,t)-.77*rise(95.67,96.52,t);
            double gusts=.88+.16*wave(.32*t+side*.078)+.11*wave(.78*t+.47*side)+4.1*flutter;
            double air=rim(n)-wash(n);
            double distant=.49*air+.24*stone(n)+.31*branch(fine.noise())+.92*pool(fine.noise());
            return distant*depth*gusts*(1.-rise(100.44,101.997,t));
        });
    }
    // Light rain on needles, paint and tar. Distant runoff is a slower
    // series of overlapping, low, hollow knocks under the close spray.
    for(double t=0;t<102.;){
        double density=82.+23.*wave(.103*t+.17)+10.*wave(.311*t+.42);
        t-=std::log(r.unit())/density;
        double exposure=.52+.39*rise(51.,52.,t)+.36*rise(60.,62.,t)-.36*rise(95.65,96.40,t);
        double envelope=exposure*(1.-rise(100.76,102.,t));
        double pan=r.between(-.98,.98),strength=envelope*(.041+.32*sq(r.unit()));
        w.fleck(t,pan,strength,r.bits());
        if(r.unit()<.24){
            Mode gutter(r.between(285.,794.),r.between(.011,.026),.109);
            Low leaf(r.between(458.,1980.));
            double life=r.between(.006,.015);
            double side=r.between(-.99,.99),gain=.00186*envelope*r.between(.27,1.3);
            m.source(m.picture.at(t),.093,side,gain,Bus::World,.43,[&](double d){
                return (gutter()+leaf(r.noise())*std::exp(-d/life))*window(d,.093,.0012,.031);
            });
        }
    }
    // light/title.cpp projects j into the plane of the lettering. Reuse
    // the plate's exact seed, impact time, pan and size for the last rain.
    auto hash=[](uint32_t s){s^=s>>16;s*=0x45d9f3bu;s^=s>>16;s*=0x45d9f3bu;s^=s>>16;return float(s)/4294967296.f;};
    for(int j=0;j<291;j++){
        unsigned b=15613u+j*1337639u;
        double t=96.+(j+hash(b+3214))/48.5;
        double x=hash(b)-.5,y=hash(b+137)-.5,size=.55+hash(b+127)*.69;
        if(std::abs(x)>.44||std::abs(y)>.41)continue;
        double gain=(.095+.79*sq((size-.55)/.69))*(.8+.41*y)*(1.-rise(100.97,101.98,t));
        w.fleck(t,1.74*x,gain,b+1387);
    }
}
