#pragma once
#include "audio.hpp"

namespace human {
struct Tract {
    double a=1,b=0,c=0,y1=0,y2=0;
    void set(double f,double width){double r=exp(-pi*width*dt);b=2*r*cos(tau*f*dt);c=-r*r;a=1.-b-c;}
    double operator()(double x){double y=a*x+b*y1+c*y2;y2=y1;y1=y;return y;}
};
inline void intake(Mix& m,double at,double len,double strength,bool child,uint64_t seed,double pan=.06){
    Random r(seed);Tract throat,mouth,front;Low soft(2900.),pressure(11.);double previous=0;int counter=0;
    double shape=r.between(-35.,35.);
    m.source(at,len,pan,.0080*strength,Bus::Foley,.028,[&](double t){
        double u=t/len,e=window(t,len,.053,min(.085,len*.29))*(.37+.63*sin(pi*u));
        if((counter++&31)==0){
            throat.set((child?1.22:1.)*(480.+95*sin(pi*u)+shape),260.);
            mouth.set((child?1.19:1.)*(1260.+95*u+shape),390.);
            front.set(child?3060.:2460.,730.);
        }
        double turbulence=.35*soft(r.noise()),tract=front(mouth(throat(turbulence)));
        double radiation=(tract-.96*previous)*9.;previous=tract;
        return radiation*e*(1.+.12*pressure(r.noise())*9.);
    });
}
inline void exhale(Mix& m,double at,double len,double strength,uint64_t seed,double voiced=.48,double pan=.06){
    Random air(seed),fold(seed+839);Tract f1,f2,f3;Band chest(520,.85),mouth(1150,.80),front(2490,.76);
    Low flowDC(24.),airColour(3100.),pressure(7.),wander(3.);double phase=.13,period=1.,force=1.,last=0;int cycle=-1,counter=0;
    double pitchOffset=fold.between(-7.,7.),mouthOffset=fold.between(-35.,35.),frontOffset=fold.between(-70.,70.);
    m.source(at,len,pan,.052*strength,Bus::Foley,.027,[&](double t){
        double u=t/len,opening=smooth((t-.045)/.20);
        if((counter++&31)==0){f1.set(690.-80*u+mouthOffset,180.+150*opening);f2.set(1410.-110*u+frontOffset,250.+190*opening);f3.set(2600.-65*u,360.+200*opening);}
        double f=(147.+pitchOffset-28.*smooth(t/.24))*period+2.5*wander(fold.noise());phase+=f*dt;
        int c=int(phase);if(c!=cycle){cycle=c;period=fold.between(.94,1.06);force=fold.between(.68,1.14);}
        double p=phase-floor(phase),a=.50,b=.68+.06*opening,flow=0;
        if(p<a)flow=.5*(1.-cos(pi*p/a));else if(p<b)flow=.5*(1.+cos(pi*(p-a)/(b-a)));
        double voiceWindow=smooth((t-.018)/.030)*(1.-smooth((t-.070)/.16));
        double source=voiced*(flow-flowDC(flow))*voiceWindow*force;
        double tract=f3(f2(f1(source))),radiation=(tract-.97*last)*9.;last=tract;
        double n=airColour(air.noise());
        double turbulence=.080*(.22*norm(chest,n)+.065*norm(mouth,n)+.008*norm(front,n));
        double envelope=window(t,len,.045,min(.16,len*.28))*(.40+.60*exp(-sq((t-.14)/.24)))*(1.-.34*u);
        return (radiation+turbulence)*envelope*(1.+.11*pressure(air.noise())*8.);
    });
}
}
