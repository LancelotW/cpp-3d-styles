#pragma once
#include "figures.hpp"
namespace muster {
using namespace ford;

struct Trumpet {
    P root{};
    double angle=0, roll=0,wet=0,drag=0,tremble=0;
    // A soaked tassel doesn't mean the bell is already full. The extra
    // lead-in pours into an empty bell and settles at the old waterline.
    double intake=1.;
    struct Section {
        P c,n,t;
        double w,yaw;
        P at(double v)const {return c+n*(w*v);}
        P around(double a)const{return c+n*(w*sin(a))-t*(w*yaw*cos(a));}
    };
    Section section(double x,double swell=0.)const {
        double q=max(0.,(x-37)/49.),g=cos(roll),k=sin(roll);
        double h=5.1*sq(sin(pi*q))-13.7*sq(sq(q)),m=5.1*pi*sin(tau*q)/49.-54.8*q*q*q/49.;
        double dx=1.+.16*m*k,dy=m*g;
        P t=norm({dx,dy});
        double r=1.03+x*.0198+.49*q+1.1*q*q+3.7*pow(q,4.35)+7.42*pow(q,10.7);
        return {{x+.16*k*h,h*g},t.perp(),t,r+swell,min(.95,.24+abs(m*k)*.70/sqrt(1+m*m))};
    }
    P mouth(P q)const {return root+spin(q,angle);}
    P tube(double x)const {return mouth(section(x).c);}
    P fall()const {
        Section s=section(86.);
        // The stream adheres to the lowest bit of the lip.
        P yn=spin(s.n,angle),yt=spin(s.t,angle);
        double theta=atan2(yn.y,-s.yaw*yt.y);
        return mouth(s.around(theta)+P{.44,.11});
    }
};
struct Call{
    Stance p;
    Thought face;
    Trumpet bug;
    Reach arm[2];
    double note=0,finalPuff=0,pour=0;
};
inline Call herald(double t) {
    Call s{}; s.p=walk(t,11,bugler.travel(t),step(40.2,38.2,t));
    Stance& p=s.p; Thought& e=s.face;Trumpet& h=s.bug;
    double walk=p.gait,beat=tau*p.cycle;
    const double wet=step(163.7,164.2,t);
    const double up=window(t,8.93,9.88,11.73,12.57),
       battle=window(t,41.01,42.11,44.17,45.4), lift=window(t,169.71,171.19,173.25,173.86);
    double play=max({up,battle,lift}), armUp=play+step(173.25,173.86,t)*step(177.8,176.31,t);
    double note=window(t,9.93,10.09,11.31,11.6)+window(t,42.07,42.19,44.,44.32);
    double puff=window(t,171.24,171.53,172.22,172.72),puff2=bell(t,172.91,173.115,173.34);
    double flutter=window(t,171.49,171.61,172.44,172.58)*(sin(46.*t)+.51*sin(69*t+.63));
    double pour=step(173.36,174.03,t)-step(175.57,176.42,t);
    double peek=step(172.27,172.74,t)-step(172.871,173.027,t),
        shame=step(175.36,175.74,t)-step(176.21,176.58,t);
    double eyeDown=step(173.43,173.84,t)-step(175.27,175.65,t)+.72*peek;
    s.note=note+puff;s.finalPuff=puff2;s.pour=pour;
    // Shoulders precede the intake of breath by a fraction of a beat.
    double expand=bell(t,171.,171.27,171.7)+bell(t,172.81,173.04,173.15)+.64*bell(t,9.52,9.85,10.13);
    p.twist+=-.076*play+.118*pour+.029*shame-.033*expand+.009*kick(t,173.35,13.2,5.);
    p.hip.x+=-1.13*play+1.07*pour;
    p.head+=-.106*play+.267*eyeDown+.049*peek+.212*shame-.111*puff2-.04*note-.019*flutter;
    p.head+=-.045*bell(t,175.66,175.94,176.42)+.053*kick(t,174.06,18,6)+.236*step(176.44,177.54,t);
    p.dip+=-1.62*expand-.811*play+1.17*pour+2.47*shame+.182*flutter;
    e.wet=wet;e.proud=1.-.74*step(171.63,172.41,t)-.26*step(175.36,176.41,t);
    e.brow=-.33*puff+1.07*peek+.18*puff2+.39*pour+.78*bell(t,175.19,175.38,175.66)-.61*shame;
    e.wind=sat(.72*note+puff+.16*flutter+1.1*puff2);
    e.glance=min(1.,eyeDown+.62*shame)-.344*play;
    e.gaze=.62-.32*e.glance+.22*bell(t,174.04,174.36,174.62);
    e.wag=.133*walk*cos(2.*beat+.26)+.123*kick(t,173.14,21,5)+.08*flutter+.08*kick(t,175.35,16,5);
    e.awake=(t<170?blinker(t,11):1.-max({bell(t,171.37,171.46,171.56),bell(t,172.66,172.73,172.88),
      .83*bell(t,173.07,173.15,173.23),bell(t,175.34,175.43,175.54),bell(t,176.68,176.76,176.89)}));
    e.awake*=1.-.62*puff-.57*shame;
    e.smile=.49*step(176.17,177.33,t);
    h.wet=wet;h.tremble=flutter;
    P rest=p.body({3.71,-25.21+1.77*walk*sin(2*beat)});
    if(t>176.3)rest=p.body({-7.62,-36.41+1.1*p.breathe});
    P at=p.mouth(e);
    // The first short attempt gets no further than the bell. Only after
    // his second breath does he take it off his lip and turn it over.
    P inspect=at+P{4.68*peek,3.41*peek};
    P empty={9.16+p.hip.x,-141.63+3.43*pour+1.29*shame+.36*sin(t*3.8)};
    double dropIt=step(173.28,173.87,t);
    h.root=mix(rest,mix(inspect,empty,dropIt),sat(armUp));
    // Macroscopic clearance for two things he only just noticed.
    // First the man's rising head, then the shield full of water.
    h.root+=P{-5.82,-.87}*bell(t,173.51,173.827,174.031);
    h.root+=P{-1.67,-.44}*bell(t,175.73,175.949,176.226);
    h.root+=P{-20.44,-2.81}*bell(t,176.577,177.218,177.969);
    h.angle=mix(-.844+.025*walk*cos(beat),-.037-.067*note-.043*puff-.045*puff2+.041*peek,play);
    h.angle+=.014*flutter+.014*kick(t,171.6,27,5);
    if(t>176.3)h.angle=1.147+.021*p.breathe;
    if(t>173.25)h.angle=mix(h.angle,
        -.071+.222*pour+.038*kick(t,174.06,21,6)+.067*bell(t,175.04,175.145,175.23)-.076*shame,
        step(173.25,173.47,t)*step(177.8,176.31,t));
    h.roll=pi*step(173.44,174.1,t)-pi*step(175.57,176.54,t);
    h.drag=.14*walk*sin(2*beat)+.36*kick(t,173.74,12.,3.3)+.19*kick(t,175.16,18.,5.);
    s.arm[0]=reach(p,false,h.tube(45.23),h.angle+.24*sin(h.roll));
    s.arm[1]=reach(p,true,h.tube(16.43),h.angle-.11*sin(h.roll));
    return s;
}
// Narrow gold bands follow the perspective of each turned section.
inline Stroke circle(const Trumpet::Section& s,double a,double b,int n=16) {
    Stroke h;for(int i=0;i<=n;++i)h.L(s.around(mix(a,b,i/double(n))));return h;
}
inline void turnBand(const Trumpet& h,double x,double w,C base,bool rich){
    auto a=h.section(x,w*.47);
    auto m=circle(a,-pi*.5,pi*.5,12);
    pen(m,0x542720,w*1.31);pen(m,base,w);
    if(rich){
        auto q=circle(a,-1.41,.11,8);
        pen(q,electrum,w*.4);
        if(w>1.08)pen(circle(a,-.93,-.58,4),0xfffff0c1,w*.43);
    }
}
inline void silkenCord(const Trumpet& h,int d){
    P a=h.section(26.4).at(.88),b=h.section(60.).at(.91);
    P down=spin({0,1},-h.angle);
    P mid=mix(a,b,.46)+down*15.16+down.perp()*(h.drag*9.);
    P left=mix(a,mid,.5)+down*2.61,right=mix(mid,b,.5)+down*6.04;
    Stroke cord(a);cord.Q(left,mid).Q(right,b);
    pen(cord,walnut,1.49);pen(cord,madder,1.03);
    pen(cord,0xeeae4f,.32);
    if(d>=1){
        for(int j=0;j<16;j++){
            P f=cord.p[j],next=cord.p[j+1],v=norm(next-f);
            for(int i=0;i<3;i++){
                P n=mix(f,next,(i+.5)/3.);
                line(n-(v.perp()+v*.4)*.5,n+(v.perp()+v*.4)*.52,
                    (j+i)%2?0xfcc35a:0xd76627,.162);
            }
        }
        boss(a,1.75,gilt,tea,true);boss(b,2.,gilt,tea,true);
        for(int k:{4,11,13,8})boss(cord.p[k],k==8?2.19:.67,gold,walnut,d>=2);
    }
    tassel(mid+down*2.32,10.61,h.wet>.5?0x8e272c:sindur,-h.angle+.39*h.drag,d>=2,93);
}

inline void instrument(const Trumpet& h,int d){
    Place move(h.root,1.,h.angle);
    if(!bounds(-7,-38,111,57))return;
    silkenCord(h,d);
    int N=d>=2?47:21;
    double sweep=.138*sin(h.roll),vibe=.021*sin(timeL*2.3);
    auto rail=[&](double a,double b,double low,double high,double variance,C paintColor){
        Stroke shape;shape.p.reserve(2*N+2);
        for(int k=0;k<=N;k++){
            double u=k/double(N),q=mix(a,b,u);
            shape.L(h.section(q).at(low+variance*sin(2.87*u+vibe)));
        }
        for(int k=N;k>=0;k--){
            double u=k/double(N),q=mix(a,b,u);
            shape.L(h.section(q).at(high+variance*sin(3.11*u+vibe+.317)));
        }
        paint(shape,paintColor);
    };
    Stroke tube;
    for(int i=0;i<=N;i++)tube.L(h.section(1+85.*i/N).at(-1));
    for(int i=N;i>=0;i--)tube.L(h.section(1+85.*i/N).at(1));
    paint(tube,0xafd29842,walnut,.486);
    {
        Clip inside(tube);
        rail(1,86,.33,1,.096,0xb2874822);
        rail(1,86,.18,.57,-.16,0xb7bd6a2b);
        rail(1,86,.751,1.07,.117,0xbae2a23d);
        rail(1,86,-1.07,-.614,.082,0xbbf3cd60);
        rail(1,86,-.62,-.54,.13,0xc7925826);
        rail(1,86,-.52,-.21,.117,0xbef3ca66);
        rail(51,86,-.41+sweep,-.23+sweep,.157,0xdff9e498);
        rail(71,86,.55,.67,-.149,0xb2743424);
        rail(72,86,-1.05,-.74,.16,0xabbb7636);
        rail(73,86,.74,.77,.152,0x5c629988);
        rail(79,86,-.34,-.01,.1,0xb2d49a4d);
        if(d>=2){
            Dice penKnife(1808);
            for(int i=0;i<127;i++){
                double x=penKnife.f(1,83.),z=penKnife.f(-.94,.94);
                auto ring=h.section(x);P p=ring.at(z);
                jet(p,p+ring.t*penKnife.f(.45,1.5),p+ring.t*penKnife.f(1.36,3.)+ring.n*penKnife.f(-.34,.44),
                    penKnife.p(.52)?0xb8ffdc81:0x8b9f5c27,penKnife.f(.06,.24),.035,4);
            }
            for(int i=0;i<11;i++){
                auto start=h.section(82.62);
                double q=(i+.5)/11.;
                P a0=start.around(mix(-1.42,1.42,q));
                P b=h.section(75.91+1.36*(i%2)).around(mix(-1.42,1.42,q));
                blade(a0,mix(a0,b,.53)+P{0,.43},b,1.4,0x8c7b391f);
                blade(a0+start.n*.19,mix(a0,b,.53)+P{0,.11},b+start.t*.48,.77,0xffe5ac49);
                disk(mix(a0,b,.44),.31,i%2?0x944329:jade);
            }
        }
    }
    pen(tube,walnut,.447);
    for(double x:{4.,7.,25.9,27.7,35.2,38.9,54.41,59.6,61.7,68.7,71.1,78.62,81.07,84.65}){
        bool wide=x==35.2||x==59.6||x==68.7||x==78.62;
        turnBand(h,x,wide?1.73:.73,wide?warmGold:leaf,d>=1);
        if(d>=1&&wide){
            auto z=h.section(x,1.05);
            for(int k=0;k<8;k++) {
                P q=z.around(-1.28+.371*k);disk(q,.34,k%2?murex:jade,tea,.12);
            }
        }
    }
    // Embossed chased bell, charcoal-red interior. Its waterline and rim
    // remain physically attached to the rolled instrument.
    auto r=h.section(86.);
    Stroke front=circle(r,-pi,pi,38);
    paint(front,0xc2b76d33,walnut,.51);
    auto inner=h.section(86.,-1.87);
    paint(circle(inner,-pi,pi,36),0x673321,0x6c321c,.316);
    {
        Clip clip(circle(inner,-pi,pi,36));
        paint(circle(h.section(84.6,-3.7),-pi,pi,31),0x371e20);
        for(int i=0;i<8;i++){
            pen(circle(inner,1.39+.1*i,3.46-.17*i,18),i%2?0xc2cb7939:0x8cab5626,.26+i*.233);
        }
        if(h.wet>.3&&h.intake>.001&&h.roll<3.04&&timeL<174.11){
            double glug=std::clamp(h.tremble,-1.,1.);
            P level=r.c+spin(P{0,4.83+1.51*glug+.94*sin(timeL*7.43)+9.2*step(2.13,3.04,h.roll)+14.*(1.-h.intake)},-h.angle);
            P east=spin({28,0},-h.angle),south=east.perp()*1.3;
            Stroke surface(level-east);surface.Q(level+P{.92,5.3*glug},level+east);
            surface.L(level+east+south).L(level-east+south);
            paint(surface,0x499a91,0x9aedda,.57);
            jet(level-east*.29,level+P{.39,-1.77},level+east*.36,pale,.78,.22);
        }
    }
    if(d>=1) {
        pen(circle(r,-2.27,.37),0xfff7c061,1.58);
        pen(circle(r,-1.5,-.25),glint,.71);
        pen(circle(r,.17,1.3),0xb5a65c2a,1.32);
        for(int i=0;i<33;i++){
            P m=h.section(86.,-.62).around(tau*i/33.);
            disk(m,.276,i%2?0x784324:glint);
        }
    }
    pen(front,walnut,.411);
    turnBand(h,1.43,1.23,gilt,true);
    paint({{-.41,-1.27},{1.2,-1.49},{2.18,-.63},{2.33,.91},{.43,1.41},{-.41,.97}},warmGold,walnut,.238);
    line({.31,-.87},{1.32,-1.13},glint,.21);
}
} // namespace muster

namespace muster {
inline void trumpeter(const Call& h,int d){
    auto a=livery(11,RED); const Stance& p=h.p;
    if(bounds(-71,-118,68,14)){
        oneLeg(a,p,0,d);oneLeg(a,p,1,d);jama(a,p,d);
    }
    sleeve(a,h.arm[0],d);grip(a,h.arm[0],d,false);
    torso(a,p,d);
    {Place face(p.ear(),1.,p.head);portrait(a,h.face,d);}
    sleeve(a,h.arm[1],d);grip(a,h.arm[1],d,false);
    instrument(h.bug,d);
    grip(a,h.arm[0],d,true);grip(a,h.arm[1],d,true);
}
} // namespace muster
