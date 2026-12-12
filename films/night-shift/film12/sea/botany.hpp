#pragma once
#include "bench.hpp"
namespace tide {
// Strawberry anemones in a cleft of the rock. The near half of each
// crown unfurls into the current a little before the far side moves.
inline void starburst(P foot,double height,double t,int seed){
 at(foot,0.,height);
 Rand r(seed);
 double sway=.16*sin(3.*t+foot.x*.43);
 M(-.346,.04);Q(-.16,-.05,-.291,-.283);Q(-.32,-.48,.024,-.44);
 B(.348,-.415,.231,-.066,.377,-.013);Q(.01,.071,-.346,.04);fill(0x70555d);
 for(int j=0;j<2;j++){
  if(j){
   oval({.0,-.48},.43,.146,0x70565e,.98);
   oval({.0,-.464},.189,.058,0xe2b785,.97);
  }
  for(int k=0;k<18;k++){
   double a=(k+r(.21,.92))/18.*pi+(j==0?pi:0.);
   double b=cos(a),f=sin(a);
   double l=r(.29,.94)*(j?.73:.97),w=r(.042,.136);
   double u=t*r(2.31,3.51)+.917*k;
   P p={.283*b,-.451+.077*f},q=p+P{.421*b*l+.21*sway,-l*.531};
   P z=p+P{l*.738*b+.246*sway+.19*sin(u),-l*(.889+.141*cos(u))+.27*f};
   P v=mix(z,q,.496)+P{.111*cos(1.21*u),-.322*l};
   C col=r.pick({0xbf835e,0xce8d6a,0xb56b57,0xecad77,0xbe7e5a});
   sweep(p,q,v,z,w*1.19,0x344f5a,.99);
   sweep(p,q,v,z,w,col,.96);
   sweep(mix(p,q,.51),q,v,z,w*.28,0xffda8f,.84);
   oval(z,w*.26,w*.311,0xe7bd7e,.98);
  }
 }
 nick({-.39,-.046},{.44,.023},.107,0x0d3853,.93,.069);
 restore();
}
inline void frond(P a,double length,double t,int seed){
 at(a,0,length);
 for(int i=0;i<6;i++){
  Rand r(9191+i*1586+seed);
  double l=r(.34,1.11),lean=r(-.78,.67),start=r(-.12,.087);
  double stage=t*1.73+seed*.22+i*.37;
  auto stalk=[&](double s){return P{start+lean*l*s+.176*s*sin(stage-s*3.33),-l*s};};
  knife(stalk,24,.017,0x142f49,.91);
  for(int j=0;j<29;j++){
   double z=(j+.34)/29.;
   int side=j%2?1:-1;
   double width=.21*std::pow(sin(z*pi),.481)*r(.67,1.04);
   P b=stalk(z),v=b+P{side*width*.64,-width*.31};
   double u=z*11.6+stage;
   P end=b+P{width*(side*.47+.18*sin(u)),-width*(.72+.12*sin(2.34*u))};
   P h=v+P{-.27*width,-.46*width};
   sweep(b,v,h,end,width*.19,0x175562,.94);
   sweep(b,v,h,end,width*.052,j%3?0x639379:0x99b582,.89);
  }
  knife(stalk,26,.0067,0x6ca185,.94);
 }
 restore();
}
// Slowly moving caustic net on the rock pool. Two neighbouring streaks
// produce a short, bright cusp at their point of intersection.
inline void refracted(double centre,double t){
 for(int j=0;j<9;j++){
  double a=t*2.147-.411*j;
  double d=20.114+j*.228;
  auto braid=[&](double x){
   double h=x*.92-.403*t;
   return P{x+.039*sin(3.16*x+2.894*t),d+.074*sin(3.01*x+a)+.104*cos(1.761*x-.61*a)+.031*sin(4.462*h+a)};
  };
  for(int i=-4;i<=23;i++){
   Rand r(31141+j*779+503*i);
   double x=78.196+i*.813+.71*cos(a*.51)+r(-.18,.26);
   if(abs(x-centre)>9.1)continue;
   double len=r(.34,1.28);
   auto ridge=[&](double s){return braid(x+len*s);};
   double amp=.38+.36*sin(1.111*x+a)+.21*sin(-.596*x+a*2.1);
   double w=r(.008,.024)*(.47+.86*amp),light=.31+.54*amp;
   knife(ridge,23,w*2.74,0x90bf80,.41*light);
   knife(ridge,21,w,0xdae2a2,.59*light);
   if(i%3!=2)continue;
   double u=r(.31,.57),dx=r(-.39,-.11);
   P b=ridge(u),c=b+P{dx,.157+.056*cos(a+x)};
   sweep(b,ridge(u-.091),mix(c,b,.7)+P{dx*.31,-.036},c,w*.81,0xcaded0,.61*light);
  }
 }
}
} // tide
