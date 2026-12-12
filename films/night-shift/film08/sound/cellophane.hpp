#pragma once
#include "audio.hpp"
#include "cadence.hpp"

// The sheet has a stable material identity, but no two folds replay the same
// event. A pressured crease releases many short elastic buckles and a little
// friction. Its solo becomes musical through articulation, never through a
// disguised violin or a pitched noise loop.
struct Cellophane {
    Mix&m;Random hand{0x6a616465666f696cULL};
    void buckle(double at,double v,double tension,double pan,uint64_t seed){
        Random r(seed);double size=r.between(.86,1.16),len=.054;
        Mode a(720.*size*tension,.0060,.19),b(1680.*size,.0047,.22),c(3340.*size,.0031,.15),d(6170.*size,.0017,.065);
        Low edge(10500.);Band crease(3800.*size,.65),skin(1200.*size,.75);
        m.source(m.picture.at(at),len,pan,.032*v,Bus::Studio,.055,[&](double t){
            double n=r.noise(),sh=std::exp(-t/.0017)+.21*std::exp(-sq((t-.0033)/.0012));
            double y=a()+b()+c()+d()+.66*edge(n*sh)+.64*crease(n*sh)+.25*skin(n*sh);
            return y*window(t,len,.00010,.015);
        });
    }
    void fold(double at,double len,double v,double tension=1.,double pan=.12,int flourish=0){
        Random r(hand.bits());uint64_t seed=hand.bits();
        buckle(at,v*.78,tension,pan,seed);
        int bunches=flourish==2?7:flourish==1?5:4;
        for(int cluster=0;cluster<bunches;cluster++){
            double u=(cluster+.35+r.between(-.12,.12))/bunches;
            double centre=len*(.08+.81*u),force=(1.-.72*u)*r.between(.72,1.08);
            int ticks=flourish==2?7:flourish==1?5:4;
            for(int j=0;j<ticks;j++){
                double offset=centre+r.between(-.010,.010)*(len/.25);
                buckle(at+max(.003,offset),v*force*r.between(.20,.47),tension*r.between(.88,1.15),pan+r.between(-.035,.035),seed+cluster*181+j*43+1);
            }
        }
        Random rub(seed+9083);Low film(7600.);Band strain(3200.,.57),lower(1220.,.72);
        m.source(m.picture.at(at+.008),len,pan,.022*v,Bus::Studio,.04,[&](double t){
            double n=rub.noise(),u=t/len;
            double clump=.18+.82*std::pow(std::abs(wave((bunches+.25)*u+.14)),4.);
            double envelope=window(t,len,min(.013,len*.12),min(.07,len*.37))*(1.-.76*u)*clump;
            return (.47*film(n)+.83*strain(n)+.20*lower(n))*envelope;
        });
    }
    void silk(double at,double len,double v,uint64_t seed){
        Random r(seed);Low down(1450.),low(260.);Band weave(800.,.64);
        m.source(m.picture.at(at),len,-.025,.0042*v,Bus::Studio,.035,[&](double t){
            double n=r.noise(),y=down(n);return (y-.80*low(y)+.5*weave(n))*window(t,len,.055,.11)*(.55+.45*sq(wave(5.4*t+.17)));
        });
    }
    void snap(double at,double v){
        Random r(hand.bits());Mode film(486.,.009,.19),edge(1900.,.004,.20),ridge(4970.,.0018,.085);Low sharp(9800.);
        m.source(m.picture.at(at),.14,.08,.062*v,Bus::Studio,.085,[&](double t){
            double n=r.noise();return (film()+edge()+ridge()+.68*sharp(n)*std::exp(-t/.0028))*window(t,.14,.00014,.055);
        });
        buckle(at+.021,v*.43,1.18,.09,hand.bits());buckle(at+.047,v*.21,.91,.08,hand.bits());
    }
    void sweet(double at,double v){
        Random r(hand.bits());Mode body(1370.,.012,.30),edge(3590.,.008,.18),shine(6520.,.0031,.052);Low touch(6200.);
        m.source(m.picture.at(at),.11,.015,.018*v,Bus::Studio,.07,[&](double t){return (body()+edge()+shine()+.30*touch(r.noise())*std::exp(-t/.0018))*window(t,.11,.0001,.035);});
    }
    void bag(double at,double len,double v,uint64_t seed){
        Random r(seed);Low paper(5700.),air(570.);Band fold(1390.,.68),mouth(3370.,.75);
        Mode cavity(106.,.045,.10),body(263.,.024,.10),lip(590.,.010,.10);
        m.source(m.picture.at(at),len,-.18,.051*v,Bus::Studio,.075,[&](double t){
            double n=r.noise();
            double pressure=std::exp(-t/.047)+.73*std::exp(-sq((t-.061)/.013))+.54*std::exp(-sq((t-.134)/.020))+.31*std::exp(-sq((t-.223)/.027));
            double noise=(.60*paper(n)+.63*fold(n)+.30*mouth(n)+.08*air(n))*pressure;
            return (noise+cavity()+body()+lip())*window(t,len,.0011,.09);
        });
        for(int j=0;j<23;j++){
            double u=r.unit(),when=at+.008+len*.83*u,weight=v*(1.-.70*u);
            Random q(seed+j*131);Mode crease(q.between(650.,1350.),.004,.20),corner(q.between(1800.,3400.),.003,.20);Low crack(8400.);
            m.source(m.picture.at(when),.053,-.18,.026*weight,Bus::Studio,.055,[&](double t){return (crease()+corner()+.70*crack(q.noise())*std::exp(-t/.0031))*window(t,.053,.0001,.020);});
            if(j%3==0)buckle(when+.007,v*.24*(1.-.7*u),.72,-.18,seed+j*179);
        }
    }
};

inline void wrapper(Mix&m){
    if(!m.use("wrapper"))return;
    Cellophane c{m};
    c.silk(6.48,.115,.32,30001);
    c.fold(6.58,.29,1.20,1.,.13,1);c.buckle(7.13,.92,1.07,.13,30002);
    c.buckle(8.86,.20,1.18,.11,30003);
    c.fold(14.52,.11,.66,1.05,.13);c.fold(15.,.10,.73,.96,.12);c.fold(15.50,.13,.81,1.08,.12);
    c.fold(16.67,.31,1.45,.88,.12,2);
    // One uncomfortably long squeeze, incrementally dying into the pause.
    c.fold(22.40,.33,1.15,.92,.08,1);c.fold(22.72,.29,.78,.88,.06,1);
    c.fold(23.03,.22,.43,1.05,.08);c.buckle(23.36,.18,1.1,.10,30004);
    c.buckle(25.36,.34,1.22,.12,30005);
    c.silk(34.75,.72,.68,30006);
    // Four bars, wholly unaccompanied: attack, release, rests and swagger.
    c.fold(40.0,.16,1.05,.89,.10);
    c.buckle(40.5,.73,1.22,.12,31001);
    c.fold(41.0,.22,.94,1.02,.12,1);
    c.snap(41.5,.48);
    c.buckle(42.25,.55,1.24,.10,31002);c.buckle(42.292,.26,1.06,.10,31003);
    c.fold(42.5,.23,1.15,.91,.06,1);
    c.fold(43.0,.23,1.19,1.03,-.03,1);
    c.fold(43.5,.105,.81,1.12,-.07);
    c.buckle(43.75,.73,1.25,-.06,31004);
    c.fold(44.,.29,1.20,.87,-.10,2);
    c.fold(44.5,.115,.84,1.16,-.07);
    c.fold(45.,.28,1.29,.98,-.04,2);
    c.fold(45.5,.26,1.34,1.16,.07,1);
    // The orchestra now recognises her vocabulary and races beside it.
    for(int q=0;q<12;q++){
        double at=46.+q/3.;
        if(q%3==0)c.fold(at,.14,.80+q*.024,.94,.10,1);
        else c.buckle(at,.57+q*.017,1.11+.05*(q%2),.11,32000+q*97);
    }
    for(int q=0;q<4;q++)c.fold(50.+q/3.,.15,1.06+.12*q,1.02,.08,1);
    // The primary trill accents match the wrapper rig's odd local frames;
    // secondary alternations fall between, not on a reused crackle loop.
    for(int q=0;q<15;q++){
        double at=51.208333333+q/12.;
        if(at>52.4)break;
        double v=(q%2==0?1.12:.59)*(1.+q*.021);
        if(q%2==0)c.fold(at,q==14?.022:.050,v*.70,.94,.065,0);
        else c.buckle(at,v,1.22,.095,33000+q*151);
    }
    c.snap(ConcertoScore::wrapperSnap,1.15);
    c.sweet(ConcertoScore::sweetLanding,.30);c.sweet(ConcertoScore::sweetTap,.85);
    c.bag(ConcertoScore::bagCrinkle,.47,.91,34001);
    c.bag(ConcertoScore::bagCrump,.63,1.30,34002);
    c.fold(ConcertoScore::finalOffbeat,.095,.62,1.17,.12);
}
