#pragma once
#include "ink.hpp"
#include "actor/actor.hpp"
#include "crowd/crowd.h"
namespace plate {
inline V A(actor::Pt a){return {a.x,a.y};}
struct Lens{
 V at;
 double m=1,angle=0;
 double X=0;
 double basePitch=.2,vanish=27,skewX=-.7;
 V right()const{return polar(angle);}
 V down()const{return polar(angle+PI/2);}
 V loc(V q)const{return at+right()*(q.x*m)+down()*(q.y*m);}
 V world(double x,double d=0,double elevation=0)const{
   double k=1./(1.+d/vanish);
   return loc({k*(x-X+d*skewX),-k*(d*basePitch+elevation)});
 }
 void set()const{translate(at.x,at.y);turn(angle);scale(m,m);}
 void draw(const actor::Pose&p,int style=0,Ink c=night)const{
   save();set();if(study||style==1){ink(study?night:c);actor::paint(g,p,1);}else actor::paint(g,p,style);restore();
 }
 void shade(const actor::Pose&p,double stretch=1.76,double depth=.16,Ink shade=bruise,bool contact=true,double compressed=1.)const{
   save();set();skew(compressed,0,stretch,depth,0,0);ink(shade);
   actor::paint(g,p,1);restore();
   if(contact){
    save();set();
    for(int i:{1,0}){
     double z=sat(1-p.clearance[i]*13.);
     if(z>.0){
      auto L=A(p.heel[i]),R=A(p.toe[i]);
      double d=sat((std::abs(L.y)-std::abs(R.y))*6);
      double a=.46*(1.-d);
      double x=lerp(R.x,L.x,a);
      oval({x-.006,.001},(.083+.042*(1-d))*(.24+.76*z),.010,night,.63*z);
      seg({L.x+.018,-.002},{R.x-.015,-.002},.006,night,.72*z);
     }
    }
    restore();
   }
 }
};
inline Lens bowlLens(const actor::Pose& p){
 double t=sec;
 if(scene=="full"){
   double zoom=E(1.52,4.94,t),rush=E(-.58,1.75,t);
   double m=94.+22.*E(-.68,1.31,t)-85.*zoom;
   double x=214.+132.*t+500.*rush+175.*E(1.31,2.26,t)-182.*E(2.31,3.98,t);
   double y=796.+51.*rush-92.*zoom;
   return {{x,y},m,-.038+.052*zoom,p.x,.248+.315*zoom,22,-.815};
 }
 if(scene=="far"){
   double n=E(-.32,3.8,t),r=E(2,10,t);
   double m=32.8+18.3*n+16.8*r;
   double x=250+(p.x*m)*.935-49*r;
   return {{x,667+94*n+32*r},m,-.016+.006*r,p.x,.255+.08*n,29,-.63};
 }
 if(scene=="lift"){
   double hear=E(2.24,3.51,t)*(1-E(3.96,6.87,t)),fine=E(-.8,6.55,t);
   double m=817.+83*fine+38*hear;
   return {{805.+95*fine+61*hear,139.+1.637*m-14*fine+9*sin(.76*t)},m,-.008,p.x,.198,15,-.68};
 }
 double pull=E(5.86,8.96,t);
 double m=207.+205*E(-.36,5.48,t)-174*pull;
 double x=513.+168*E(-1,4.50,t)+602.*E(4.77,7.79,t)+104*pull;
 double y=795.+97.*E(0,4.86,t)-91.*pull;
 return {{x,y},m,-.035+.015*pull,p.x,.206,21,-.815};
}
struct Bowl{
 bool rear=scene=="leaving",far=scene=="far",victory=scene=="full",portrait=scene=="lift",last=scene=="finish";
 double center=0,pitch=1,base=0,rise=1,tilt=0,bend=0,crest=0,depth=0,swivel=0,extent=0,rise2=0;
 double color=1;
 int lo=0,hi=0;
 explicit Bowl(const Lens& L){
   double t=sec;
   if(rear){
    double lift=E(-1,8.8,t);
    center=53.+17*lift;
    pitch=4.98-1.27*lift;
    base=328.-82*lift;
    rise=7.1-.59*lift;
    rise2=.151-.034*lift;
    tilt=-.112+.083*lift;
    bend=224.-107*lift;
    color=E(1.23,6.54,t);
    swivel=111.-53*lift;
   }else if(victory){
    double z=E(1.52,4.94,t);
    pitch=6.68+L.m*.117;
    center=97.+(L.X-8.)*1.45+(1000-L.at.x)/(L.m*.6);
    base=621.+29.*z;
    rise=pitch*(.592+.055*z);
    tilt=-.044+.054*z;
    bend=-39-38*z;
    crest=57+11*z;
    depth=.010;
    swivel=-8+46*z;
    color=0;
   }else if(far){
    double z=E(0,4,t),e=E(2,10,t);
    pitch=10.04+.88*z+1.31*e;
    center=73.2+1.2*z+4.7*e;
    base=592.+15*z+20*e;
    rise=pitch*.733;
    tilt=-.022;
    bend=-26;
    crest=58;
    depth=.0095;
    swivel=15;
   }else if(portrait){
    center=39.3+L.X*1.93+(1000-L.at.x)/(L.m*.535);
    pitch=65.+(L.m-800.)*.11;
    base=911.+(L.m-800.)*.33+6*sin(.76*t);
    rise=.747*pitch;
    tilt=-.019;
    bend=-5;
    crest=21;
    depth=.021;
    swivel=7;
   }else{
    center=79.2+L.X*1.9+(1000-L.at.x)/(L.m*.535);
    pitch=12.31+L.m*.053;
    base=472.-(L.m-220.)*.432;
    rise=.766*pitch;
    tilt=-.034;
    bend=-8;
    crest=24;
    depth=.013;
    swivel=5;
   }
   extent=rear?1290./pitch:1440./pitch*(1+depth*48);
   lo=int(floor((center-extent)/42.))-1;
   hi=int(ceil((center+extent)/42.))+1;
 }
 double shade(double r)const{return rear?E(1.0+r*.064,3.0+r*.064,sec):color;}
 double rung(double r)const{return r+E(21.25,22,r)*(rear?1.89:1.75);}
 crowd::P operator()(double s,double row)const{
   double r=rung(row),d=s-center;
   if(rear){
    double k=1.+r*.0221+.000082*r*r;
    double a=d/342.;
    double q=(d*pitch*(1-.131*a*a))*k+swivel*(r-13.)*.0297;
    double y=base+rise*r+rise2*r*r+tilt*q-bend*sq(q/1000.)/(1+r*.019);
    return {1000.+q,y,2.035*pitch*k*(1-.125*a*a)};
   }
   double pan=1./(1.+depth*r);
   double a=d/280.;
   double arc=1.-.114*a*a;
   double q=pitch*d*pan*arc+swivel*r*.022;
   double shape=sin((s-17.)*.0235)+.26*sin((s-5.)*.047);
   double y=base-rise*r*pan+tilt*q+bend*sq(q*.001)*( .68+.52*pan )-crest*shape*sq(r*.0204);
   double h=2.93*pitch*pan*arc*(1+.051*sq(q*.001));
   return {1000.+q,y,h};
 }
 V p(double s,double r,double elevation=0)const{auto a=(*this)(s,r);return {a.x,a.y-elevation*a.h};}
 // A continuous lip is a single stencil, so there are no hairlines between seats.
 template<class Func>void along(double r,Func fn,double a=-1e6,double b=1e6,double step=3.)const{
   a=max(a,center-extent);b=min(b,center+extent);
   auto l=(*this)(a,r),h=(*this)(b,r);if(l.x>2110||h.x< -110)return;
   for(double s=a;s<=b;s+=step){
    auto q=(*this)(s,r);if(q.x< -150||q.x>2150)continue;fn(s,q);
   }
 }
 vector<V> edge(double r,double up=0)const{
   vector<V> v;
   along(r,[&](double,crowd::P c){v.push_back({c.x,c.y-up*c.h});},-1e6,1e6,pitch>25?1.:2.5);
   return v;
 }
 void strip(double a,double b,Ink c,double u=0,double v=0,double alpha=1)const{
   auto l=edge(a,u),s=edge(b,v);if(l.size()<2||s.size()<2)return;
   l.insert(l.end(),s.rbegin(),s.rend());poly(l,c,alpha);
 }
 void horiz(double r,double up,Ink c,double w,double alpha=1)const{
   auto v=edge(r,up);if(v.size()>=2)line(v,w,c,alpha);
 }
 void panel(double l,double r,double a,double b,Ink c,double h1=0,double h2=0,double alpha=1)const{
   poly({p(l,a,h1),p(r,a,h1),p(r,b,h2),p(l,b,h2)},c,alpha);
 }
};
}
