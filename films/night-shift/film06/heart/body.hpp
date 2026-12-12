#pragma once
#include "audio.hpp"
#include "footfalls.hpp"
#include <cstring>

// Following the lens, in order: approach down the boulevard, knee insert,
// mural, climb, passage, far stand, portrait, line and the runner off screen.
struct Distance {
    double power,pan,air,send;
};
inline Distance perspective(double at) {
    if(at<5.)return {.047,-.33+.57*rise(.20,2.7,at),1900.,.22};
    if(at<30.){
        double x=rise(23.,30.,at);
        return {.075+.89*x,-.49+.68*x,1150.+2900.*x,.11};
    }
    if(at<36.)return {1.,-.035,4040.,.205};
    if(at<43.)return {.55+.09*rise(36.,39.,at),.015,3400.,.24};
    if(at<51.){
        double close=rise(47.55,48.40,at);
        return {.41+.51*close,.19+.16*rise(49.8,51.,at),2800.+800.*close,.17};
    }
    if(at<58.){
        double turn=rise(54.55,58.,at);
        return {.73-.22*turn,-.21+.38*turn,4190.,.59-.41*turn};
    }
    if(at<68.){
        double n=rise(59.4,68.,at);
        return {.090+.145*n,-.53+.59*n,950.+600.*n,.68};
    }
    if(at<76.)return {.59-.14*rise(69.75,71.44,at)+.13*rise(72.26,75.51,at),-.04,3700.,.18};
    double c=rise(76.,80.4,at),departure=rise(82.2,90.05,at);
    return {(.34+.41*c)*(1.-.97*departure),-.22+.56*rise(79.85,84.1,at),3450.-2010.*departure,.21+.13*departure};
}

// Each foot loads the surface twice. A low, irregular impact travels
// through the heel, then a lighter scatter moves up the shoe. A guarded
// right foot offers less weight and more friction as the sole comes flat.
inline void sole(Mix&m,const Contact&hit,uint64_t seed){
    bool right=hit.foot=='R',stone=!strcmp(hit.surface,"passage");
    bool track=!strcmp(hit.surface,"cinder"),stumble=!strcmp(hit.action,"broken stride");
    bool test=!strcmp(hit.action,"toe tests ground"),catching=!strcmp(hit.action,"catch weight");
    double at=hit.time,weight=hit.weight;
    auto space=perspective(at);Random r(seed);
    double len=.293;
    double level=.207*weight*space.power*r.between(.85,1.10)*(catching?1.26:1.);
    double pan=space.pan+(right?.035:-.043);
    double roll=std::min(.124,hit.stance*r.between(.106,.209));
    double heelTime=r.between(.026,.047)*(right?.82:1.06);
    double secondTime=r.between(.034,.063)*(right?.77:1.);
    double scuff=r.between(.06,.24)*(right?1.06:.73);
    double soleLoad=r.between(.43,.87)*(right?.75:1.);
    double shoe=r.between(.82,1.15)*(stone?1.17:1.);
    Mode pad(shoe*r.between(84.,117.),heelTime*.86,.139*r.between(.79,1.2),r.noise()*.8);
    Mode shell(shoe*r.between(155.,206.),heelTime*.71,.083,r.noise()*2.);
    Mode welt(shoe*r.between(250.,339.),heelTime*.39,.049,r.noise()*2.);
    Mode fore(shoe*r.between(103.,158.),secondTime*.87,.099);
    Low tread(r.between(235.,419.)),felt(r.between(735.,1190.)),edge(r.between(2480.,3950.));
    Low distance(space.air*.76),soleEdge(r.between(1390.,2140.)),base(145.);Band chamber(r.between(405.,695.),.70),grit(r.between(1340.,2090.),.69);
    double skip=r.between(.0041,.0117),particle=.0,next=.0;
    vector<float> a(samples(len));
    for(int j=0;j<int(a.size());++j){
        double t=j*dt,n=r.noise();
        double heel=std::exp(-t/heelTime)*rise(0.,.0086,t);
        double s=t-roll,flat=std::exp(-max(s,0.)/secondTime)*rise(-.016,.013,s);
        double pressure=heel+soleLoad*flat;
        double contact=tread(n)*.85+felt(n)*.14+.067*chamber(n);
        double brush=edge(n)-base(n);
        if(t>next){particle=r.between(.2,1.);next=t+r.between(.0009,.0067);}
        particle*=.981;
        double chips=(.76*grit(n)+.44*brush)*particle*(track?.37:stone?.10:.23);
        double leather=.042*std::exp(-sq((t-skip)/.0051))+.39*scuff*std::exp(-sq((s-.01)/.027));
        double sound=(pad()+shell()+welt())*(test?.12:.80)+pressure*contact;
        if(s>=0.)sound+=fore()*soleLoad*rise(0.,.003,s);
        sound+=leather*brush+chips*(heel+.82*flat+.12*std::exp(-sq((s-.051)/.054)));
        a[j]=float(distance(soleEdge(sound))*window(t,len,.0071,.066));
    }
    int pos=0;
    m.source(m.picture.at(at),len,pan,level,Bus::Studio,space.send,[&](double){return a[pos++];});
    // The distinct first reflection is close to the floor of the underpass.
    // The stadium receives only a blurred, much later return.
    if(stone||track){
        Low wall(stone?1800.:1050.);int index=0;
        double delay=stone?.039+.015*rise(53.,57.,at):.138+.033*rise(58.,84.,at);
        m.source(m.picture.at(at+delay),len,-.47*pan-.22,level*(stone?.205:.073),Bus::Studio,0.,[&](double){
            return wall(a[index++]);
        });
    }
    // An edge dragging under load is an event, not another equal beat.
    if(stumble||test||r.unit()<(right?.54:.23)){
        Low soft(r.between(1950.,3050.)),lower(320.);Band rub(1130.,.81);
        double length=stumble?.19:r.between(.052,.130);
        double start=stumble?at+.009:hit.release-length*.82;
        double force=stumble?.214:r.between(.021,.050)*(track?1.26:.82);
        double peak=r.between(.25,.65);
        double grain=.0;
        m.source(m.picture.at(start),length,pan,level*force,Bus::Studio,space.send,[&](double t){
            double u=t/length,n=r.noise(),v=soft(n);
            if(r.unit()<.009)grain=r.between(.37,1.);
            grain*=.995;
            return (.30*(v-.63*lower(v))+.55*rub(n))*(.65+grain)*window(t,length,.018,.036)*std::exp(-sq((u-peak)/.34));
        });
    }
}

inline void cloth(Mix&m,double at,double len,double level,uint64_t seed){
    Random r(seed);Low weave(2320.),low(260.);Band fold(670.,.77);
    double crimp=r.between(.24,.76),split=r.between(.37,.61);
    m.source(m.picture.at(at),len,.07,level*.56,Bus::Studio,at>51?.35:.08,[&](double t){
        double u=t/len,n=r.noise(),y=weave(n);
        double pressure=.18+.73*std::exp(-sq((u-crimp)/.22))+.18*std::exp(-sq((u-split)/.071));
        return (y-.85*low(y)+.32*fold(n))*window(t,len,.025,.043)*pressure;
    });
}

// Audible air changes shape between the throat and teeth. A little voice
// catches the exhale at the stumble and again when the stiff arm bends.
inline void breath(Mix&m,double at,double len,double level,bool inhale,uint64_t seed,double catchInThroat=0.){
    Random r(seed);Low air(inhale?2480.:1900.),warm(330.),lips(inhale?1930.:1380.);
    double formant=inhale?r.between(685.,835.):r.between(394.,592.);
    Band mouth(formant,1.4),throat(r.between(1000.,1340.),1.2),teeth(2340.,1.02);
    double uneven=r.between(2.4,4.6),cross=r.between(.21,.58),phase=r.unit(),flutter=0.;
    double pitch=r.between(107.,131.),pitchJitter=0.;int j=0;
    m.source(m.picture.at(at),len,.03,level,Bus::Studio,at>51&&at<58?.45:.12,[&](double t){
        double u=t/len,n=r.noise();
        if((j++&127)==0){
            mouth.set(formant*(inhale?.97+.29*u:1.14-.29*u),1.21+.42*std::sin(pi*u));
            flutter=flutter*.82+r.noise()*.18;
        }
        phase+=dt*pitch*(1.14-.29*u+pitchJitter+.017*wave(4.*t));
        if(phase>=1.){phase-=1.;pitchJitter=r.noise()*.036;}
        double voiced=catchInThroat*std::exp(-sq((u-.27)/.16))*(wave(phase)+.55*wave(2*phase+.1)+.43*wave(3*phase-.12));
        double v=air(n)+voiced;
        double b=.08*v+1.18*mouth(v)+.46*throat(v)+.16*teeth(v)+.45*warm(v);
        double effort=window(t,len,inhale?.10:.055,inhale?.075:.176)*(.86+.12*wave(uneven*t+.21)+.29*flutter);
        double impulse=inhale?.52+.50*u:std::exp(-1.82*u)*1.26;
        return lips(b)*effort*impulse*(inhale?.78:.93)*(1.-.21*std::exp(-sq((u-cross)/.054)));
    });
}

inline void body(Mix&m){
    if(!m.use("body"))return;
    int j=0;
    for(const auto& hit:contacts)sole(m,hit,410003+j++*197);
    // Peaks follow the jaw and ribs in the close views. The wide view is
    // left physically distant and the lift of the chin breaks the pattern.
    struct Air{double at,len,level;bool in;double voice=0.;};
    const Air breathing[]={
        {28.98,.52,.021,false},{31.48,.49,.034,false},{32.59,.38,.017,true},
        {33.73,.45,.025,false},{34.88,.44,.022,true},{35.92,.40,.017,false},
        {37.13,.56,.039,false},{38.13,.39,.021,true},{39.32,.55,.033,false},
        {40.52,.38,.026,true},{41.51,.47,.034,false},{42.71,.45,.024,true},
        {44.93,.45,.021,false},{47.16,.44,.033,false},{47.96,.30,.028,true},
        {48.51,.56,.043,false,.195},{49.36,.53,.035,true},{50.55,.51,.028,false},
        {51.56,.49,.028,true},{52.79,.42,.028,false},
        {53.40,.67,.045,false,.209},{54.12,.38,.033,true},
        {54.99,.48,.036,false},{56.19,.38,.020,true},{57.20,.47,.017,false},
        {68.48,.54,.030,false},{69.50,.41,.025,true},{70.67,.45,.036,false},
        {72.88,.43,.021,true},{74.12,.47,.032,false},{75.10,.43,.020,true},
        {76.29,.45,.014,false},{78.49,.48,.017,false},{80.73,.42,.026,false},
        {81.89,.41,.022,true},{83.18,.72,.039,false,.050},{84.17,.51,.022,true}
    };
    j=0;for(const auto&b:breathing)breath(m,b.at,b.len,b.level,b.in,420000+j++*149,b.voice);
    // A hand brushes the bandaged thigh. Four seconds later it is the
    // other hand that takes his weight, with the heel and then the fingers.
    cloth(m,48.59,.246,.024,425001);cloth(m,49.13,.227,.019,425002);
    Random r(425003);Low skin(3380.),mass(415.);Band plank(726.,.74);
    Mode weight(171.,.021,.095),bone(316.,.012,.050);
    m.source(m.picture.at(53.20),.255,.036,.128,Bus::Studio,.51,[&](double t){
        double n=r.noise();
        double e=std::exp(-t/.016)+.54*std::exp(-sq((t-.023)/.010));
        return ((skin(n)*.24+mass(n)*1.03+plank(n)*.37)*e+weight()+bone())*window(t,.255,.0015,.067);
    });
    cloth(m,53.26,.29,.021,425004);cloth(m,54.37,.157,.022,425005);
    // The last two off-screen steps dissolve into the texture of the paper.
    sole(m,{88.046,.55,88.36,.314,'R',"order","cinder","away"},429000);
    sole(m,{88.651,.63,89.08,.429,'L',"order","cinder","away"},429173);
}
