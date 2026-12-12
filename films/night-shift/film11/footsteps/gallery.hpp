#pragma once
#include "audio.hpp"
#include "clock.hpp"

#include "breath.hpp"

// The five featured walkers share the 24 fps picture clock. Heel, loading
// of the sole and the last brush of the toe occupy different parts of it.
struct Gallery {
    Mix&m;
    double at(double screen)const{return m.at(screen-MUSEUM_CUT);}
    void foot(double when,double amount,double pan,uint64_t seed,double small=0.,double distance=0.,bool firm=false){
        Random hand(seed),move(seed+571);double shoe=(1.+.36*small)*hand.between(.93,1.08);
        double lag=hand.between(.086,.132)*(1.-.22*small),roll=hand.between(.017,.027);
        double strength=hand.between(.87,1.16),load=0.;
        double send=.75+.85*distance,brite=1.-.59*distance;
        double drag=hand.between(.081,.147)*(1.+.25*small);
        Low sole(firm?3060.:1720.),grain(3710.),under(260.),jolt(70.),leather(2530.-930.*distance);
        Band heel((firm?1228.:597.)*shoe,2.71),welt(2120.*shoe,1.94);
        Band body((firm?176.:121.)*shoe,2.11),arch(363.*shoe,1.63),floor(828.,2.22);
        Mode weight(76.*shoe,.033,.177),rock(239.*shoe,.013,.046),toe(147.*shoe,.015,.041);
        m.source(at(when),m.at(.323),pan,amount*strength,Bus::Museum,send,[&](double actual){
            double t=m.nominal(actual);
            double n=hand.noise(),s=move.noise(),friction=.35+4.4*std::abs(jolt(s));
            double soleIn=exp(-t/(firm?.007:.011)),bodyIn=exp(-t/roll);
            double k=max(0.,t-lag),toeIn=rise(lag,lag+.004,t)*exp(-k/.017);
            double step=bodyIn+.53*toeIn;
            double twist=window(t,.225,.009,.083)*(.29+.71*sq(sin(t*23.1+.217)));
            load*=.58;
            if(hand.unit()<dt*(373.+1551.*step+702.*twist))load+=s;
            double dragGrain=(grain(load)-.76*under(load)+.18*welt(load))*twist*drag;
            double x=(n+.43*load)*(.72*soleIn+.23*toeIn);
            double strike=bodyIn*n;
            double ground=.57*body(strike)+.42*arch(strike)+.39*floor(x);
            double bite=(.35*heel(x)+.37*sole(x))*brite*(firm?1.32:.73);
            double warm=weight()+rock()+(t>lag?toe():0.);
            return window(t,.323,.00123,.047)*leather(warm+ground+bite+dragGrain*friction);
        });
    }
    void settle(double when,double len,double amount,double pan,uint64_t seed){
        Random hand(seed),load(seed+17);Low top(3400.),bottom(290.),motion(19.);Band stone(1390.,.61);double slip=0.;
        m.source(at(when),m.at(len),pan,amount,Bus::Museum,.66,[&](double actual){
            double t=m.nominal(actual),p=clamp(.43+4.*motion(load.noise()),.08,.88);
            slip*=.72;if(hand.unit()<dt*(160.+720.*p))slip+=hand.noise();
            return window(t,len,.009,.043)*p*(top(slip)-.83*bottom(slip)+.15*stone(slip));
        });
    }
    void cloth(double when,double len,double amount,double pan,uint64_t seed,bool light=false){
        Random hand(seed),move(seed+43);Low top(light?4700.:2900.),bottom(light?480.:180.),pressure(11.);
        Band fold(light?1720.:790.,.67);double grain=0;
        m.source(at(when),m.at(len),pan,amount,Bus::Museum,.26,[&](double actual){
            double t=m.nominal(actual),p=clamp(.44+4.4*pressure(move.noise()),.08,.95),n=hand.noise();
            grain*=.68;if(hand.unit()<dt*(240.+1100.*p))grain+=hand.noise();
            double x=top(n)-.78*bottom(n)+.24*fold(grain);
            return x*p*window(t,len,.035,min(.14,len*.28))*(.34+.66*sq(sin(pi*t/len)))*.61;
        });
    }
    void breath(double when,double len,double amount,double pan,uint64_t seed,bool inhale=false){
        Random hand(seed),shape(seed+61);Low top(inhale?2850.:2460.),bottom(210.),pressure(14.);
        Band chest(510.,.62),mouth(inhale?1360.:1010.,.64),nose(2110.,.8);
        m.source(at(when),m.at(len),pan,amount,Bus::Museum,.22,[&](double actual){
            double t=m.nominal(actual),q=t/len,n=hand.noise(),p=.62+2.1*pressure(shape.noise());
            double contour=window(t,len,.058,.11)*(.34+.66*pow(sin(pi*q),1.4));
            return contour*p*(.20*(top(n)-.82*bottom(n))+.32*chest(n)+.36*mouth(n)+.06*nose(n));
        });
    }
    void squeak(double when){
        // Preserve the original rubber material, with its new physical spot.
        Random hand(0x11c41d);Low top(3300.),pressure(340.);Band rubber(1780.,1.3);double phase=0,rough=0;
        m.source(at(when),m.at(.121),.22,.00076,Bus::Museum,.84,[&](double actual){
            double t=m.nominal(actual),q=t/.121,jitter=pressure(hand.noise());
            double pitch=1230.-110*smooth(q)+810*jitter+91*sin(t*347);phase+=pitch*dt;
            rough=.38*rough+.62*hand.noise();double traction=.33+.67*sq(sin(t*193+.6));
            double slip=.54*wave(phase)+.23*wave(2*phase+.3)+.06*wave(3*phase)+.48*rough;
            return window(t,.121,.0027,.023)*traction*(top(slip)+.38*rubber(rough));
        });
    }
    void strap(double when,double pan){
        // Webbing takes the moving canvas bag's load; unequal stick/slip
        // grains rather than a pitched electronic chirp.
        Random hand(0x11e264),load(0x11e265);Low top(1800.),bottom(160.),pressure(23.);
        Band fibre(650.,.72),weave(1170.,.59);double grain=0;
        m.source(at(when),m.at(.24),pan,.0024,Bus::Museum,.65,[&](double actual){
            double t=m.nominal(actual),p=clamp(.35+4.5*pressure(load.noise()),.04,.92);
            grain*=.76;if(hand.unit()<dt*(170.+900.*p))grain+=hand.noise();
            double x=top(grain)-.75*bottom(grain)+.35*fibre(grain)+.12*weave(grain);
            return x*p*window(t,.24,.021,.068);
        });
    }
    void air(){
        for(int side=0;side<2;side++){
            Random hand(0x11d001+side),change(0x11d051+side);Low top(740.),ceiling(1120.),bottom(47.),move(1.1);
            Band duct(153.+31*side,.56);
            m.source(0.,m.at(FILM_SECONDS-MUSEUM_CUT),side?-.69:.69,.00097,Bus::Museum,0.,[&](double actual){
                double t=m.nominal(actual),n=hand.noise(),p=.59+2.3*std::abs(move(change.noise()));
                double x=ceiling(top(n))-.90*bottom(n)+.075*duct(n);
                double gate=rise(ROOM_RETURN-MUSEUM_CUT,ROOM_RETURN-MUSEUM_CUT+.48,t)*(1.-rise(13.88,14.,t));
                return x*p*gate;
            });
        }
    }
};

inline void modernGallery(Mix&m){
    if(!m.use("museum"))return;
    Gallery room{m};room.air();
    // Beyond the opening are two adjoining bays. The pair at the right
    // turn towards one another just behind the passing ochre canvas bag.
    auto group=[&](double t,double stop,double level,double pan,double pitch,int n,uint64_t seed){
        breath::cluster(m,t-MUSEUM_CUT,stop-MUSEUM_CUT,level,pan,pitch,n,seed);
    };
    group(87.60,88.72,.00096,-.55,156,6,159);
    group(87.91,89.05,.00064, .13,114,7,277);
    group(88.74,89.91,.00086, .39,208,6,714);
    group(89.46,90.62,.00121,-.51,142,6,301);
    group(90.21,90.98,.00072, .61,176,4,283);
    group(90.85,91.97,.00049,-.39,115,5,921);
    group(91.35,92.67,.00082, .31,202,7,111);
    group(92.62,93.68,.00110, .58,167,6,327);
    group(93.27,94.34,.00091, .47,111,5,839);
    group(94.15,94.94,.00066, .65,169,4,521);
    group(95.67,96.32,.00049,-.39,174,4,421);
    group(96.28,97.04,.00053,-.32,126,6,333);
    group(98.28,99.82,.00033, .45,164,8,417);
    group(99.24,100.31,.00027,-.25,107,6,9219);
    for(int j=0;j<6;j++){
        double t=88.36+j*.587;
        room.foot(t,.00087*(.46+.54*sin(pi*j/5)),.19-.12*j,0x11dea0+j,.18,1,true);
    }
    for(int k=0;k<6;k++){
        double q=k/5.,shape=.55+.45*sin(pi*q);
        room.foot(farAdult[k],.00225*shape*(k%2?.82:1.),-.72+1.20*q,0x11e100+k,0.,.88,true);
    }
    // The nearer bag carrier crosses the first visitor on a different clock.
    for(int k=0;k<6;k++){
        double q=k/5.,shape=.65+.35*sin(pi*q);
        room.foot(canvasBag[k],.00396*shape*(k%2?.79:1.),-.56+1.22*q,0x11e200+k,.07,.39);
    }
    room.strap(92.64,.115);
    room.settle(91.662,.147,.00115,-.38,0x11331);
    room.cloth(92.397,.58,.00125,.11,0x11332);
    room.settle(93.721,.183,.00094,.48,0x11333);
    for(int k=0;k<5;k++){
        double q=k/4.,amount=.0027+.0017*q;
        if(k==4)amount*=.78;
        room.foot(child[k],amount,.72-.48*q,0x11e300+k,.85,.34-.15*q);
    }
    room.squeak(child[4]);
    room.settle(child[4]-.027,.233,.0026,.23,0x11554);
    room.cloth(95.54,.465,.00124,.28,0x11555);
    room.breath(95.755,.49,.00072,.31,0x11556);
    for(int k=0;k<5;k++){
        double q=k/4.,amount=.00264+.00137*q;
        if(k==4)amount*=.84;
        room.foot(companion[k],amount,.78-.44*q,0x11e400+k,0.,.43-.20*q);
    }
    room.cloth(96.48,.43,.00076,.31,0x11e480,true);
    room.settle(96.542,.199,.0010,.25,0x11e481);
    room.breath(96.82,.39,.00064,.24,0x11e482,true);
    // The label is part of the same living room. The final passer moves
    // right to left, diminishing until the last contact is mostly a return.
    for(int k=0;k<6;k++){
        double q=k/5.,amount=.00140*(1.-.86*q);
        room.foot(lastWalker[k],amount,.62-1.26*q,0x11e500+k,.12,.95,true);
    }
}

// Nearby floor and wall paths arrive before the long vault. The plinths,
// arches and neighbouring cases scatter those paths, so each step has one
// contact and one broad return, without a string of separate heel clicks.
struct Diffuse{
    vector<float> v;int i=0;double g;
    Diffuse(int count,double feedback):v(count),g(feedback){}
    double tick(double x){
        double y=v[i]-g*x;
        v[i]=float(x+g*y);
        if(++i==int(v.size()))i=0;
        return y;
    }
};
inline void vault(Track&out,Track&send){
    Diffuse a(173,.63),b(389,.64),c(659,-.56),d(239,.71),e(503,-.62),f(547,.61);
    Low l(4480.),r(4010.);
    for(auto&pair:send){
        double x=pair.l,y=pair.r;
        double u=a.tick(l(x)),v=d.tick(r(y));
        pair={float(b.tick(c.tick(.88*u+.35*v))),float(e.tick(f.tick(.91*v-.29*u)))};
    }
    const int taps[]={685,1129,1753,2657,3229};
    const double gain[]={.271,.224,.162,.114,.078};
    for(int i=0;i<int(send.size());i++)for(int k=0;k<5;k++)
        if(i>=taps[k]){
            const auto&p=send[i-taps[k]];
            out[i].add(gain[k]*(k&1?p.r:p.l),gain[k]*(k&1?p.l:p.r));
        }
    space(out,send,2.06,1.31,true);
}
