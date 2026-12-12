#pragma once
#include "beads.hpp"
namespace treasury {
using namespace liquid;
using crowns::Marks;
using Point = P Marks::*;
inline Marks courtAt(double t,int side){return crowns::marks(giants::pose(t,side));}

// Water encounters a gilt edge and accumulates there. The weight increases
// faster than the supporting neck can grow. At the break the last thread
// recoils onto the gold and the larger bead carries on without it.
struct Pendant {
    Point pin;
    double on,off,radius;
    P adjust{};
    double length=1.;
    double sway=.07;
    P anchor(const Marks&m)const{return m.*pin+adjust;}
    P direction(double t)const{
        double v=step(on,off,t),phase=3.971*off;
        double angle=sway*(sin(7.34*t+phase)*(.37+.632*v)+.19*sin(20.8*t));
        return vec(.5*pi+angle);
    }
    double scale(double t)const{
        double q=step(on,off-.16*(off-on),t);
        return radius*sqrt(q)*(1.-.118*step(off-.101,off,t));
    }
    double neck(double t)const{
        double fx=step(on,off,t);
        double tip=step(off-min(.31,.21*(off-on)),off,t);
        return scale(t)*(.918+.454*fx+.085*sin(12.713*t+.316*off)+1.173*tip)*length;
    }
    P center(const Marks& m,double t)const{return anchor(m)+direction(t)*neck(t);}
    void draw(const Marks& m,double t,int side,bool star=false)const{
        if(t<on||t>off+.71)return;
        const double delta=t-off;
        auto root=anchor(m);
        double tilt=direction(min(t,off)).x;
        double size=scale(min(t,off));
        if(screen(size)<.361)return;
        if(t<off){
            double stretch=step(off-min(.381,.332*(off-on)),off,t);
            double pinch=step(off-.144,off,t);
            double l=neck(t);
            P end=center(m,t);
            if(!visible(end,l+size))return;
            {
                Place local(root,size,-asin(tilt));
                Opacity low(.43-.181*pinch);
                ellipse({.14,.041},.741-.384*pinch,.217,currentBlack);
                blade({-.74,.083},{-.66,-.118},{.62,.077},.157,ice);
            }
            cabochon(end,size,l+.127*size,-asin(tilt),.49-.447*pinch,1.+.23*stretch,-side,t);
            if(star){
                double gleam=step(off-.96,off-.69,t)*step(off-.394,off-.67,t);
                if(gleam>.01){
                    P v=end+P{-.57,-.44}*size;
                    Opacity fire(.691*gleam);
                    double w=gleam*size;
                    blade(v-P{.2,.76}*w,v,v+P{.2,.76}*w,.071*size,glint);
                    blade(v-P{.544,-.151}*w,v,v+P{.544,-.151}*w,.059*size,pearl);
                }
            }
            return;
        }
        auto cast=courtAt(off,side),earlier=courtAt(off-.008,side);
        P kick=(anchor(cast)-anchor(earlier))/.008;
        kick+=P{tilt*5.,4.5};
        P top=anchor(cast),original=center(cast,off);
        P p=original+kick*delta+P{0,490.5*delta*delta};
        double snap=exp(-19.3*delta);
        double pulse=snap*cos(39.07*delta);
        double shape=1.+.21*pulse;
        if(p.y<2.){
            double r=size*(1.-.09*pulse);
            cabochon(p,r,r*(1.+.343*snap),-asin(tilt)*snap,.049,shape,-side,t);
        }
        if(delta<.209){
            double k=step(.209,.0,delta);
            double tail=neck(off)*k*.68;
            P lo=mix(top,root,.81);
            double r=.185*size*k;
            if(r>.001)cabochon(lo+P{0,tail},r,tail+.16*size,0.,.31,.875,-side,t);
        }
        if(delta>.041&&delta<.487){
            double a=delta-.041;
            double h=size*.19*step(.487,.141,delta);
            drop(top+kick*(a*.29)+P{.19*size,size*.47+483.*a*a},{0,a*963.},h,.76,.76);
        }
    }
};
// A thread of water leaving moving silk retains the velocity of the fibre
// at separation. Sample one short history for all hems and pendants. Both
// position and release velocity are continuous between its entries.
struct Cloth {
    static constexpr int hz=64;
    static constexpr double duration=.64;
    std::array<Marks,45> track;
    Cloth(const Marks& now,double t,int side){
        for(int i=0;i<int(track.size());++i)
            track[i]=i==1?now:courtAt(t-(i-1.)/hz,side);
    }
    P fly(double age,Point pin)const{
        double v=hz*std::clamp(age,0.,duration);
        int j=int(v)+1;double u=v-(j-1.);
        P a=track[j-1].*pin,b=track[j].*pin,c=track[j+1].*pin,d=track[j+2].*pin;
        P first=(c-a)*.5,last=(d-b)*.5;
        P h=(c-b)*3.-first*2.-last;
        P k=(b-c)*2.+first+last;
        P source=b+(first+(h+k*u)*u)*u;
        P speed=(first+(h*2.+k*(3.*u))*u)*(-double(hz));
        return source+speed*(age/(1.+.43*age));
    }
};
// Continuous narrow streams for a shirt sleeve or silk fringe. The comb
// divides into beads in the air, first at the leading broken edge.
inline void comb(const Cloth& cloth,double t,Point pin,P anchor,
                 double start,double release,double r,double height,int id){
    constexpr double gravity=942.;
    if(t<start||t>release+Cloth::duration+.023)return;
    P foot=cloth.track[1].*pin+anchor;
    if(!visible(foot+P{0,96},207.))return;
    double age=t-start;
    double hi=min(age,sqrt(2.*height/gravity));
    double lo=max(0.,t-release);
    double wind=cos(t*15.9+id)*.173-.232;
    auto point=[&](double age){
        double j=age*(32.+4.*sin(id*3.114))+1.44*id;
        double lateral=.328*(1.-exp(-16.4*age))*sin(1.61*t-j);
        return cloth.fly(age,pin)+anchor+
            P{wind+age*(.57*sin(id*.185)-.11),.5*gravity*age}*age+P{lateral,0};
    };
    auto sheet=[&](double s){return point(mix(lo,hi,s));};
    double effect=step(.004,.051,hi-lo);
    auto gauge=[&](double s){
        double age=mix(lo,hi,s);
        double breadth=1.+.254*sin(44.19*(t-age)+id)+.107*sin(74.99*(t-age)+2.*id);
        return effect*r*breadth*pow(.017/(age+.017),.31)*step(.04,-.031,t-age-release)
               *(.07+.93*step(.934,.316,s));
    };
    if(hi>lo+.0004)filament(sheet,gauge,21,.68,.862*effect);
    int count=int((release-start)/.034)+1;
    for(int j=0;j<count;j++){
        Dice d(67391u+17439u*id+8599u*j);
        double u=age-(.034*j+d.f(.0,.021));
        if(u<.0||u>Cloth::duration)continue;
        double q=step(.04,.24,u);
        P drift={d.f(-7.1,6.1)*q,d.f(-4.31,4.27)*q};
        P p=point(u)+drift*u;
        double rad=r*d.f(.56,1.19)*(.32+.68*q)*step(Cloth::duration,.471,u)*step(.0,.017,u);
        drop(p,drift+P{0,gravity*u},rad,.631,.931,.917);
    }
}
inline void wetSilk(const Marks&m,double t,int side){
    bool red=side==RED;
    if(red?(t<163.52||t>167.65):(t<152.23||t>157.45))return;
    // Shards of water sliding round the bead strings, running in pairs down
    // the heavy cuffs, then stretching into a silver comb at the elbow.
    double begin=red?163.38:152.08;
    const Cloth history(m,t,side);
    int roll=0;
    auto wet=[&](Point anchor,double beginAt,double releaseAt,double r,double fall,double dx=.0){
        comb(history,t,anchor,P{dx,-.117},begin+beginAt,begin+releaseAt,r,fall,++roll);
    };
    wet(&Marks::ribbon,.481,1.953,.691,36.3);
    wet(&Marks::ribbon,.563,1.713,.297,46.7,.736*side);
    wet(&Marks::ribbon,1.992,2.306,.383,12.9);
    wet(&Marks::chin,.793,1.692,.466,11.461);
    wet(&Marks::earring,.724,2.131,.538,21.72);
    wet(&Marks::cuff,.674,2.433,.677,32.11);
    wet(&Marks::sleeve,.738,2.137,.48,26.41);
    wet(&Marks::sleeve,1.892,2.837,.54,13.42,-1.117);
    wet(&Marks::finger,.799,1.815,.551,18.19);
    wet(&Marks::wrist,.776,2.051,.336,28.73);
    for(int j=0;j<18;j++){
        const Point a[6]={&Marks::cuff,&Marks::band,&Marks::sleeve,&Marks::earring,&Marks::chin,&Marks::finger};
        Dice g(9831u+1739u*j+(red?93u:0u));
        int k=j%6;
        P adjust{g.f(-1.,1.)*(k==0?1.82:k==2?2.151:.269),-.07};
        double grow=begin+g.f(.396,.773)+.63*(j/6);
        double snap=grow+g.f(.409,.867);
        double radial=g.f(.243,.619)*(k==0||k==2?1.196:1.);
        Pendant q{a[k],grow,snap,radial,adjust,g.f(.927,1.776),.118};
        q.draw(m,t,side);
    }
    // A gold shoe is caught by the very tips of his toes. A bead on its
    // almost circular lip swings free a fraction after the shoe stops.
    if(!red){
        Pendant shoe{&Marks::toe,155.173,156.265,.946,{-.124,-.108},1.29,.146};
        shoe.draw(m,t,side,true);
        Pendant pair{&Marks::toe,154.32,155.037,.534,{.22,-.26},1.33,.203};
        pair.draw(m,t,side);
    }
}
inline P pad(const Marks& r,double t){
    double load=step(187.34,188.07,t),show=step(188.213,188.31,t);
    return r.finger+P{.277+.242*load-.348*show,-.143-.373*load-.044*show};
}
inline void secondDrop(const Marks&r,double t){
    constexpr double touch=187.09,transfer=187.28;
    double form=step(185.123,187.08,t);
    double squeeze=step(186.978,touch,t);
    double stick=step(touch,transfer,t);
    double raise=step(187.393,187.842,t);
    double shake=step(188.184,188.314,t);
    double r0=.729*sqrt(form);
    double width=r0*(1.+.163*squeeze-.204*raise-.034*shake);
    double height=1.-.428*squeeze+.339*raise+.076*shake;
    P origin=r.nose+P{-.406,.297};
    P under=origin+P{-.124+.054*sin(17.11*t),r0*(1.11+.45*form)};
    P p=mix(under,pad(r,t),.73*squeeze+.27*stick);
    P domed=mix(p,pad(r,t),raise);
    // At the contact the bead is squeezed into a low lens on the nail.
    // Its little inverted standard stays in the drop while it rolls over.
    if(raise<.93){
        double ht=(p-origin).len();
        double angle=atan2(-(p-origin).x,(p-origin).y);
        if(t<187.172){
            cabochon(p,width,max(height*.637*width,ht+width*.12),angle,.308,height,BLUE,t);
            return;
        }
        if(t<187.42){
            Opacity lift(step(187.42,187.17,t));
            blade(origin-P{.26,.019},p+P{-.28,.19},p+P{.291,.14},.35,0x73c2b6,0x355752,.086);
        }
    }
    double gyre=.233*sin(23.73*t)*raise-.57*shake;
    cabochon(domed,width,width*height*.989,gyre,.063,height,BLUE,t);
}
struct Flick {
    static constexpr double start=188.30,stop=189.;
    P origin,target;
    Flick():origin(pad(courtAt(start,RED),start)),target(courtAt(stop,BLUE).cheek){}
    // The drawings ease into very fast motion across the unseen part of
    // the river. The visible directions agree with finger and cheek.
    P at(double t)const{
        double raw=sat((t-start)/(stop-start));
        double ease=raw*raw*raw*(10.+raw*(-15.+6.*raw));
        double u=mix(ease,raw,.129+.056*step(.62,.017,raw));
        return mix(origin,target,u)+P{0,-486.*sq(stop-start)*u*(1.-u)};
    }
    void airborne(double t)const{
        double f=(t-start)/(stop-start);
        auto p=at(t);
        if(!visible(p,142.))return;
        P v=(at(t+.00037)-at(t-.00037))/.00074;
        double power=step(0.,.079,f)*step(1.,.947,f);
        P axis=norm(v);double angle=atan2(-axis.x,axis.y);
        // Two detached threads of silver just long enough to read in the
        // air against the hot bank. There is no drawn guide through the sky.
        for(int j=0;j<3;j++){
            double delay=.0097*j;
            if(t-start<=delay)continue;
            double lead=t-delay,dt=min(.044,t-start-delay);
            auto point=[&](double s){return at(lead-s*dt)+axis.perp()*((j-1)*(.294+1.041*s)*power);};
            Opacity fog((j==1?.746:.492)*step(.0,.025,dt));
            swipe(.061,.991,j==1?.326:.161,j==1?0xbde5ce:0x256666,18,point);
            if(j==1)swipe(.02,.821,.097,pearl,13,point);
        }
        for(int j=1;j<=4;j++){
            double wait=j*.0128;
            if(t<start+wait)continue;
            P q=at(t-wait)+P{0,sq(f)*j*.18+.41*sin(2.41*j)};
            drop(q,v,.093+.142*sq(cos(1.289*j)),.901,.969);
        }
        cabochon(p,.701,.76+.913*power,angle,.035,1.+.13*power,BLUE,t);
    }
    void contact(const Marks& m,double t)const{
        double age=t-stop;
        double burst=step(.0,.036,age)*step(.206,.019,age);
        P root=m.cheek;
        // A tiny star on the cheekbone. Its lower edge drains slowly.
        double trickle=step(.115,1.07,age);
        P settled=root+P{.139+.617*trickle+.115*sin(5.1*trickle),.081+2.038*trickle};
        double wet=step(1.11,.012,age);
        {
            Opacity stain(.217*wet);
            ellipse(root+P{.13,.089},1.08+.519*burst,.71+.231*burst,0x285e5b);
            ribbon(root,root+P{.216,.91},settled+P{.173,-.86},settled,0x96d0bc,.426);
        }
        if(burst>.001){
            for(int i=0;i<23;i++){
                Dice d(63201u+i*521u);
                P ray=vec(d.f(-pi,pi)),v=ray*d.f(9.1,52.61);
                double range=d.f(.29,.943);
                P p=root+v*age+P{-.19*age,132.*sq(age)};
                double width=d.f(.077,.226)*burst;
                if(i%2){
                    Opacity shiny(.879*burst);
                    blade(mix(root,p,.372),mix(root,p,.69)-P{.0,.091},p,width*1.18,i%3?ice:filmBlue);
                }
                drop(p,v,width*range,.624,.881);
            }
        }
        double r=.474+.252*exp(-7.11*age)+.091*burst;
        cabochon(settled,r,r*(.864+.49*trickle),-.103,.111,.78+.25*trickle,RED,t);
        if(age>.104){
            Opacity left(.81*step(.112,.313,age));
            disk(root+P{-.083,-.087},.116,waterPearl,0x356960,.039);
            ellipse(root+P{.461,.094},.063,.112,ice);
        }
    }
};
inline void paintWater(const View&v,const Pair& p){
    double t=v.t;
    if(t<152.1||t>=190.||v.shot==Shot::trumpet)return;
    if(t<168.){
        if(t<157.45)wetSilk(crowns::marks(p.blue),t,BLUE);
        if(t>163.38)wetSilk(crowns::marks(p.red),t,RED);
        return;
    }
    if(v.shot!=Shot::dignity)return;
    if(t<183.5){
        auto m=crowns::marks(p.red);
        Pendant primary{&Marks::nose,179.152,182.70,.729,{-.394,.267},1.12,.038};
        primary.draw(m,t,RED,true);
    }else if(t<185.75){
        auto m=crowns::marks(p.blue);
        Pendant reply{&Marks::moustache,182.945,184.643,.476,{-.064,-.069},1.041,.086};
        reply.draw(m,t,BLUE);
    }else if(t<Flick::start)secondDrop(crowns::marks(p.red),t);
    else{
        Flick bead;
        if(t<Flick::stop)bead.airborne(t);
        else bead.contact(crowns::marks(p.blue),t);
    }
}
}
