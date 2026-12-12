#pragma once
#include "animal.hpp"
namespace tide {
// The little blue hook cut out of each drop is used throughout the print.
// Its orientation changes with the flight of the point of water it describes.
inline void drop(P p,double a,double len,double r,C ivory=foam,C edge=ink,double strength=1.){
 if(len<.001 || r<.001 || strength<.01)return;
 at(p,a);
 len=max(len,r);
 auto shape=[&]{
  M(-len,0);B(-len*.32,-.18*r,-.54*r,-1.068*r,0,-r);
  B(1.294*r,-.82*r,1.309*r,.95*r,0,r);
  Q(-.48*r,r,-1.023*r,.55*r);Q(-len*.71,.038*r,-len,0);close();
 };
 shape();stroke(edge,.31*r,strength*.79);shape();fill(ivory,strength);
 if(r>.038){
  M(-len*.473,.19*r);Q(-.33*r,.86*r,.54*r,.28*r);Q(.28*r,1.15*r,-len*.473,.19*r);fill(0x80b5be,.84*strength);
 }
 restore();
}
inline void digit(P p,double angle,double len,double fat,double lift,double down,unsigned seed,double t,int count,C k=foam,double light=1.,int pass=0){
 // A liquid fork. First reserve the entire family of droplets, then cut
 // a blue hooked incision in each side. The ends retain a little weight.
 Rand r(seed);
 at(p,angle,len);
 double dt=r(.034,.072)*sin(4.27*t+.451*seed);
 P a={-.092-r.next()*.05,.017},b={r(.215,.423),-lift+dt},c={r(.758,1.07),down-r(.17,.452)+dt},d={1.,down};
 auto f=[&](double s){return bez(a,b,c,d,s);};
 auto e=[&](double s){return ((b-a)*sq(1.-s)+(c-b)*(2.*s*(1.-s))+(d-c)*sq(s)).unit();};
 double hook=r(.77,.946),end=r(.149,.43);
 auto width=[&](double s){
  return fat*(.67*sq(1.-s)+.19+.16*bump(.27,.126,s)+.14*bump(.549,.071,s)+end*bump(hook,.12,s))*(1.-.30*s);
 };
 auto path=[&](double cut){
  auto q=[&](double s){return f(s)+e(s).perp()*(width(s)+cut);};
  auto o=[&](double s){return f(s)-e(s).perp()*(width(s)+cut);};
  follow(q,19);Q(d+e(1)*(width(1.)+cut)*1.94,o(1.));follow(o,19,1,0,false);
  Q(a-e(0)*fat*.54,q(0));close();
 };
 if(pass==0||pass==1){path(count==0?.015:.009);fill(ink,light*.94);}
 if(pass==0||pass==2){path(0);fill(k,light);}
 if(pass==0||pass==3){
  P h=f(.64),g=e(.64).perp();
  double pad=fat*(count?.35:.22);
  sweep(a+P{.14,fat*.47},b+P{-.07,fat*.67},c+P{-.09,fat*.45},f(.733)+e(.733).perp()*fat*.121,pad,0x77abb1,light*.83);
  if(count){
   sweep(a+P{.082,fat*.269},b+P{-.081,fat*.82},h+g*(fat*.39),h+g*(fat*.151),.101*fat,0x204f76,light*.97);
   sweep({.013,-fat*.17},b-P{0.,fat*.53},f(.39)-e(.39).perp()*fat*.212,f(.53),fat*.14,0x9cc9c5,light*.94);
   P tip=f(.886);P axis=e(.886);
   nick(tip-axis*.05+axis.perp()*(fat*.17),tip+axis*.095,fat*.099,0x75a6ae,light*.97,.024);
  }
 }
 for(int j=0;j<count;j++){
  double u=(j+r(.316,.93))/(count+.117);
  double size=r(.166,.476)*(1.13-.226*u),dir=(j%3==2?1:-1);
  P hand=f(u)+e(u).perp()*(dir*width(u)*.531);
  double bend=dir*r(.47,1.414)+.197*cos(4.82*t+j*2.45);
  double up=dir<0?r(.028,.452):r(.008,.213);
  double sag=r(-.187,.46);
  int fingers=size>.32&&count>2?(r.i(3)):0;
  digit(hand,rad(e(u))+bend,size,r(.112,.174),up,sag,seed*17u+j+907,t,fingers,k,light,pass);
 }
 restore();
}
} // tide
