#pragma once
#include "audio.hpp"
#include <initializer_list>

inline double unit(Band &b,double x){return std::sqrt(3./b.a)*b(x);}
struct Foley {
    Mix &m;Random r;
    Foley(Mix &mm,uint64_t seed):m(mm),r(seed){}
    void hit(double at,double level,double pan,std::initializer_list<std::array<double,3>> modes,double press=.0007,double room=.27){
        vector<Mode> body;double len=.09;
        for(auto a:modes){body.emplace_back(a[0]*r.between(.989,1.011),a[2],a[1],r.between(-.26,.26));len=max(len,a[2]*7.4);}
        Low soft(5900.);
        m.source(at,len,pan,level,false,room,[&](double t){double x=0;for(auto &a:body)x+=a();return soft(x)*smooth(t/press)*smooth((len-t)/.021);});
    }
    void relay(double at,double pan,double level){
        hit(at,level,pan,{{1277,.54,.0048},{2641,-.32,.0029},{4889,.14,.0019}},.00025,.17);
        hit(at+.0064,level*.42,pan,{{467,.39,.0086},{1019,-.48,.0053},{2189,.21,.0027}},.00031,.16);
    }
    void rub(double at,double len,double level,double pan,double centre,double rough=.6){
        Random d(r.bits()),movement(r.bits());Band low(centre*.43,.79),middle(centre,.81),high(centre*2.21,.83);
        Low shape(27.),soft(min(5700.,centre*2.8));
        m.source(at,len,pan,level,false,.24,[&](double t){
            const double x=d.noise();
            const double body=.49*unit(low,x)+.38*unit(middle,x)+.093*unit(high,x);
            const double uneven=clamp(1.+rough*shape(movement.noise())*15.,.34,1.57);
            return soft(body)*uneven*window(t,len,min(.013,len*.18),min(.045,len*.39));
        });
    }
    void leafTap(double at,double level,double pan,bool metal=false){
        level*=.69;
        Random d(r.bits());Band body(metal?709.:533.,.74),tip(metal?2117.:1643.,.69),edge(3761.,.78);
        Mode bend(r.between(337.,521.),.006,.11),vein(r.between(1431.,1973.),.0038,.06);
        Low soft(6200.);const double len=r.between(.037,.063),decay=r.between(.0047,.0091);
        m.source(at,len,pan,level,false,.33,[&](double t){
            double x=d.noise();const double grain=.37*unit(body,x)+.45*unit(tip,x)+.14*unit(edge,x);
            return soft(grain*std::exp(-t/decay)+bend()+vein())*smooth(t/.00065)*smooth((len-t)/.011);
        });
        if(metal)hit(at+.002,level*.28,pan,{{237,.33,.023},{619,-.29,.017},{1571,.16,.010}},.0011,.32);
    }
    void flutter(double at,double len,double level,double pan,double travel=.12){
        double t=.0;
        while(t<len){
            const double l=r.between(.016,.041),u=t/max(.01,len);
            rub(at+t,l,level*.52*r.between(.44,1.02)*window(t+.03,len+.06,.035,.12),pan+travel*(u-.5),r.between(781.,1619.),.29);
            t+=r.between(.105,.192);
        }
    }
    void puff(double at,double len,double level,double pan){
        Random d(r.bits());Band low(151.,.81),air(647.,.73);Low soft(1690.);
        m.source(at,len,pan,level,false,.10,[&](double t){
            const double x=d.noise();return soft(.43*unit(low,x)+.24*unit(air,x))*window(t,len,len*.23,len*.49);
        });
    }
};

struct Polisher: Foley {
    explicit Polisher(Mix &m):Foley(m,19640001){}
    double torque(double t)const{
        double factor=1.;for(double cue:{4.65,22.4,28.2,30.15,32.25}){
            const double at=m.picture.hit(cue);factor*=1.-.68*std::exp(-sq((t-at)/.079));
        }return factor;
    }
    void brush(double from,double to,double level,double speedA,double speedB,double panA,double panB){
        const auto &c=m.picture;const double begin=c.hit(from),end=c.hit(to),len=end-begin;
        Random fibre(r.bits());Band cloth(237.,.72),bristle(671.,.75),tip(1739.,.71);
        Low velvet(1720.);double phase=.17;
        const int first=samples(begin),last=min(m.n,samples(end));
        for(int i=first;i<last;i++){
            const double t=(i-first)*dt,u=t/len,speed=speedA+(speedB-speedA)*smooth(u);
            phase+=dt*speed;
            const double x=fibre.noise();
            const double texture=.50*unit(cloth,x)+.30*unit(bristle,x)+.055*unit(tip,x);
            const double pressure=.91+.06*wave(phase)+.03*wave(2*phase+.19);
            const double speedGain=.25+.75*std::sqrt(clamp(speed/4.6));
            const double fade=window(t,len,min(.12,len*.22),min(.16,len*.28));
            const double y=velvet(texture)*level*.82*pressure*speedGain*fade*torque(i*dt);
            const double pan=panA+(panB-panA)*smooth(u);
            const double l=y*std::sqrt(1.-.83*pan),rr=y*std::sqrt(1.+.83*pan);
            m.effects[i].add(l,rr);
            if(i+941<m.n)m.effects[i+941].add(rr*.031,l*.029);
        }
    }
    void rolling(double from,double to,double level,double panA,double panB){
        const auto &c=m.picture;double a=c.hit(from),b=c.hit(to);
        for(double t=a+.02;t<b-.025;t+=r.between(.14,.27)){
            const double u=(t-a)/(b-a),pan=panA+(panB-panA)*smooth(u);
            const double g=level*.43*window(t-a+.05,b-a+.07,.17,.26)*r.between(.62,1.08);
            rub(t,r.between(.071,.129),g,pan,r.between(197.,439.),.36);
            if(r.unit()<.28)hit(t,g*.36,pan,{{83,.41,.024},{173,-.29,.017},{487,.14,.009}},.002,.21);
        }
    }
    void settle(double at,double level,double pan){
        hit(at,level,pan,{{76,.53,.049},{147,-.36,.041},{403,.29,.026},{1319,-.12,.009}},.0017,.31);
        hit(at+.073,level*.35,pan,{{97,.41,.034},{239,-.31,.023},{713,.17,.012}},.0018,.23);
    }
    void capture(double sec,int variant){
        const double at=m.picture.hit(sec),pan=variant==0?.08:variant==1?-.29:variant==2?.28:-.12;
        rub(at-.016,.075,.0075,pan,variant%2?753.:947.,.48);
        leafTap(at+.018,.0087,pan);
        hit(at+.041,.010,pan,{{163,.39,.021},{437,-.34,.017},{1259,.21,.008}},.0013,.24);
    }
    void perform(){
        const auto &c=m.picture;
        brush(0,6.05,.0101,4.6,4.6,-.16,.05);
        brush(6.05,7.35,.0016,1.35,.85,.05,.05);
        rub(c.hit(4.65)-.003,.063,.0062,-.03,531.,.27);
        hit(c.hit(4.65),.042,-.03,{{72,.69,.057},{151,-.38,.043},{317,.31,.026},{1037,-.11,.011}},.0029,.37);
        settle(c.hit(6.05),.009,.05);
        // A short gear train rotates the indicator: individual teeth, no whine.
        rub(c.hit(13.44),.31,.0011,-.06,749.,.22);
        rub(c.hit(13.44)+.43,.25,.0008,-.06,911.,.22);
        for(double t=c.hit(13.44);t<c.hit(14.26);t+=r.between(.085,.127))
            hit(t,.00085*r.between(.63,1.12),-.06,{{421,.43,.006},{1091,-.37,.004},{2617,.17,.002}},.00041,.13);
        relay(c.hit(14.3),-.04,.014);
        rolling(15.56,16.35,.0048,-.05,.11);settle(c.hit(16.35),.011,.11);
        brush(16.8,20.1,.0067,1.3,4.6,.11,-.02);
        brush(20.1,22.4,.0060,4.6,4.6,-.02,.07);
        brush(22.4,23.12,.0014,1.35,.74,.07,.07);capture(22.4,0);
        rolling(17.0,22.4,.0028,.11,.07);
        brush(25.68,26.72,.0055,1.2,4.6,.07,-.24);
        rolling(25.68,26.72,.0041,.07,-.24);
        brush(26.72,28.2,.0100,4.6,4.6,-.24,-.31);
        brush(28.2,30.15,.0089,4.6,4.6,-.31,.29);
        brush(30.15,32.25,.0102,4.6,4.6,.29,-.15);
        brush(32.25,33.45,.0077,4.6,1.0,-.15,0.);
        capture(28.2,1);capture(30.15,2);capture(32.25,3);
        rolling(27.0,33.45,.0034,-.18,.0);settle(c.hit(33.45),.0055,0.);
        rolling(34.1,34.95,.0027,0.,-.07);
        rolling(36.2,36.98,.0037,-.07,.04);
        brush(38.0,40.77,.0024,1.2,2.2,.04,.07);rolling(38.0,40.77,.0015,.04,.07);
        brush(41.05,41.75,.0040,2.35,2.0,.06,.10);
        brush(42.4,43.06,.0046,2.55,2.1,.10,.04);
        brush(43.86,44.46,.0048,2.65,2.2,.04,.09);
        brush(45.15,45.9,.0050,2.75,1.5,.09,.13);
        hit(c.hit(45.75),.0048,.13,{{91,.41,.027},{251,-.32,.018},{729,.14,.008}},.0026,.23);
        brush(48.3,50.3,.0048,4.6,4.6,.07,-.13);
        brush(50.3,52.15,.0042,4.6,.32,-.13,-.16);
        rolling(48.3,52.15,.0025,.07,-.16);relay(c.hit(52.15),-.16,.0037);
        // One insufficient half-turn: three decreasing bristle contacts.
        rub(c.hit(57.55),.126,.0037,-.12,557.,.58);
        rub(c.hit(57.55)+.207,.139,.0026,-.05,639.,.60);
        rub(c.hit(57.55)+.423,.099,.0011,.02,393.,.42);
        relay(c.hit(59.05),-.06,.008);
        rolling(59.25,60.85,.0032,-.12,.02);settle(c.hit(60.85),.0045,.02);
        rolling(61.3,65.79,.0031,.02,.01);
        hit(c.hit(65.5),.024,-.045,{{69,.57,.037},{157,-.39,.029},{443,.26,.014}},.0025,.29);
        hit(c.hit(65.5)+.062,.017,.047,{{73,.53,.031},{173,-.34,.024},{493,.23,.012}},.0024,.29);
        rolling(65.79,66.55,.0026,.01,.02);rolling(66.23,67.2,.0033,.02,-.02);
        settle(c.hit(67.2),.0048,-.02);
        rolling(72.6,73.25,.0031,.015,.07);settle(c.hit(73.25),.0031,.07);
        relay(c.hit(74.15),.06,.014);
    }
};

struct Doors: Foley {
    explicit Doors(Mix &m):Foley(m,19640002){}
    void slide(double begin,double end,bool opening,bool lift=false){
        const auto &c=m.picture;double a=c.hit(begin),b=c.hit(end),len=b-a;
        Random rollers(r.bits());Band wheel(187.,.84),rail(421.,1.17),seal(1083.,.81);Low velvet(1390.);
        m.source(a,len,0.,lift?.0032:.0040,false,.22,[&](double t){
            const double x=rollers.noise();
            const double contact=.65*unit(wheel,x)+.18*unit(rail,x)+.035*unit(seal,x);
            return velvet(contact)*window(t,len,min(.24,len*.27),min(.29,len*.31));
        });
        hit(a,.0041,0.,{{187,.36,.019},{631,-.29,.014},{1439,.17,.007}},.0012,.25);
        hit(b,opening?.0049:.0078,.01,{{83,.38,.041},{239,-.31,.024},{713,.21,.012},{1829,-.11,.005}},.0018,.31);
    }
    void ding(double at){
        // An old, beautifully damped lift bar. Courteous, not an alarm.
        hit(at,.018,.02,{{622.25,.72,.63},{936.,.43,.31},{1480.,-.27,.18},{2353.,.13,.092},{3783.,-.049,.041}},.0019,.29);
        hit(at+.012,.0037,.02,{{173,.44,.020},{487,-.28,.011}},.0012,.19);
    }
    void perform(){
        const auto &c=m.picture;
        slide(8.65,9.7,false);relay(c.hit(20.1),.0,.010);
        slide(20.4,21.6,true);slide(29.3,30.6,false);
        relay(c.hit(45.75),.03,.012);slide(46.1,47.65,true);
        slide(52.85,53.9,false);
        ding(c.hit(62.8));slide(62.8,63.89,true,true);
        slide(67.7,69.45,false,true);
    }
};
