#pragma once
#include "straits.hpp"
namespace tide {
// Distant spring light, the narrow straits and the two peaks of an old
// caldera. Fine seams of snow follow the watersheds down its southern face.
inline void crater(P a,double z){
 at(a,0,z);
 Rand r(164383);
 auto profile=[](){
  M(-827,14);Q(-739,-15,-627,-35);L(-589,-41);Q(-449,-92,-391,-117);
  L(-375,-123);L(-352,-132);L(-324,-147);L(-308,-158);
  B(-243,-183,-207,-222,-164,-248);L(-154,-253);L(-147,-261);
  L(-132,-266);L(-100,-292);L(-93,-297);L(-71,-299);L(-48,-310);
  L(-38,-307);L(-22,-321);L(6,-312);L(23,-318);L(37,-313);
  L(51,-296);L(73,-296);L(90,-302);L(119,-277);L(132,-273);
  B(207,-205,265,-177,338,-148);L(391,-120);
  Q(523,-66,614,-45);Q(731,-22,834,12);close();
 };
 save();profile();clip();
 wash(-325,8,0x5d7392,0xb0b7b1);
 M(-832,6);L(-376,-130);L(-188,-229);L(-30,-337);Q(80,-244,209,-197);
 L(48,-239);L(165,-133);L(71,-154);L(312,-58);L(476,19);fill(0x768bab,.76);
 M(-783,20);L(-101,-312);L(-3,-334);L(-66,-219);L(-283,-131);
 L(-176,-191);L(-414,-72);L(-233,-117);L(-491,2);fill(0xa0acb5);
 for(int i=0;i<136;i++){
  double d=r(-.84,.955),x=d*91,y=-312+r(-9,37),spread=r(.72,1.32);
  P p={x,y};double span=r(93,371);
  P e={p.x+span*(d*2.09+.42)*spread,p.y+span};
  P h={mix(p.x,e.x,.31)+r(-39,37),mix(y,e.y,.51)},j={mix(p.x,e.x,.74),mix(y,e.y,.81)+r(-23,21)};
  sweep(p,h,j,e,i%4?r(.7,4):r(5,19),r.pick({0x556987,0xb4c1bd,0x687c9b,0x59758d,0x768dae}),r(.33,.84));
 }
 M(-486,-311);L(0,-404);L(479,-329);L(408,-164);L(304,-177);
 L(242,-170);L(165,-219);L(179,-196);L(111,-246);L(138,-220);
 L(93,-251);L(98,-231);L(65,-261);L(51,-263);L(68,-244);
 L(47,-251);L(63,-219);L(30,-253);L(32,-235);L(11,-251);L(21,-226);
 L(-1,-245);L(-20,-236);L(-22,-220);L(-35,-230);L(-51,-211);
 L(-58,-223);L(-75,-215);L(-52,-244);L(-93,-219);L(-88,-236);
 L(-157,-188);L(-138,-211);L(-207,-188);L(-254,-144);L(-277,-151);
 L(-389,-108);fill(0xfff5db);
 for(int i=0;i<87;i++){
  double d=r(-1.06,1.1),x=78*d,side=d>.07?1:-1;
  P p={x,r(-308,-271)};
  double span=r(119,309),slant=d*2+.35;
  P e={x+slant*span,-291+span*r(.51,.97)};
  P h={x+side*r(11,56),p.y+48},h2={mix(x,e.x,.47)+r(-21,19),mix(p.y,e.y,.68)};
  if(i%5==0){p.y+=37;h.y+=38;}
  auto k=r.pick({0xe7e7ce,0xfff6db,0xc4d0c8,0xeee8d3});
  if(i%3==0){k=i%2?0x617297:0x8099aa;p.y+=5;}
  double u=r(.43,1.0);
  sweep(p,mix(p,h,u),mix(h,h2,u),bez(p,h,h2,e,u),r(.92,7.29),k,r(.61,.94));
 }
 poly({{-78,-316},{-40,-327},{3,-317},{33,-331},{82,-312},{59,-300},{21,-305},{-13,-293},{-37,-304}},0x687997);
 poly({{-67,-305},{-29,-323},{9,-310},{24,-316},{44,-315},{12,-308},{-14,-302},{-24,-303}},white);
 wash(-140,3,0xd9d2ba,0xd5c4ab,0,.56);
 restore();profile();stroke(0x415d7d,1.89,.91);
 for(int j=0;j<3;j++){
  double h=j*24-91;
  P p={-655.+83*j,h};P e={570.-105*j,h+8};
  sweep(p,{-329,h-6},{163,h+9},e,j?8:4,0xffe7be,.71);
  nick({-210,h+8},{138,h+13},2.1,0xf7d1a1,.86);
 }
 restore();
}
inline void haze(P a,double span,double h,C col,double op,int seed){
 Rand r(seed);
 at(a);
 double rise=r(-.028,.017);
 M(0,0);double x=0;
 for(int i=0;i<15;i++){
  double x1=span*(i+1)/15.;
  double y=rise*x1;
  double t=h*(.34+.66*sq(sin(i*.71)));
  Q(x+r(-.05,.46)*span/15.,y-t,x1,y-r(-.18,.29)*t);x=x1;
 }
 Q(span*.33,h*.46,0,0);fill(col,op);
 for(int i=0;i<7;i++){
  double a0=r(-.12,.81)*span,v=r(-.25,.71)*h;
  P p={a0,v+rise*a0};P q=p+P{r(.11,.81)*span,r(-4,4)};
  nick(p,q,r(.76,3.21),col,op,r(-4,4));
 }
 restore();
}
inline void flight(P p,double z,double phase,bool light=false){
 // Plovers, their wings briefly turned edge-on as they beat into the wind.
 double down=sin(phase),reach=.77+.21*cos(phase*2.);
 at(p,-.067+.076*sin(phase),z);
 C dark=light?paper:0x273e59;
 M(-19,8);Q(-28,1,-76*reach,down*45-6);Q(-41*reach,down*53-12,-9,0);
 Q(4,-6,18,0);L(37,7);L(20,8);Q(2,14,-12,11);L(-37,15);fill(dark);
 M(-9,5);Q(10,-5,19,down*40-7);Q(42,down*69-10,63*reach,down*45-16);
 B(36,down*55-5,21,11,-2,9);fill(dark);
 if(!light)sweep({-24,8},{-6,3},{9,6},{18,4},5.4,white);
 restore();
}
inline void air(const Lens&v){
 double h=v.horizon,t=v.t;
 v.sky(.58);
 box(-600,-1600,3420,3650,0xf9d1a1);
 wash(h-477,h+5,0xfbf3d7,v.shore?0xffbd82:0xf7be8c);
 wash(h-827,h-191,v.shore?0x49799a:0x4ea2b2,0xffead0,1.,.06);
 double lifting=v.shore?42:0.;
 wash(-80+lifting,147+lifting,v.shore?0x1c5277:0x17466e,0x2b6c8c,.94,0.);
 double dx=v.shore?(.83*(v.x-1580)-v.follow.x*58)*.13:-v.follow.x*7.93;
 for(int i=-1;i<=8;i++){
  Rand r(unsigned((i+3)*1135));
  double x=i*627.+dx+t*11;
  double y=h-94-r(0,321);
  haze({x,y},r(332,921),r(8,34),i%3?0xfff4d4:0xffddac,i%3?.64:.54,i+44);
  haze({x+272,y+15},r(178,306),r(3,19),0xffe9c1,.94,736+i);
 }
 for(int i=0;i<32;i++){
  double x=-540+i*128.7+dx-t*8;
  double y=h-92-7.*(i%5)+11*sin(i*.77);
  nick({x,y},{x+171.,y+2.1},2.+(i%6)*.4,0xfad09a,.93,2.26);
 }
 // A long pale plane immediately above the sea makes the ball the sun.
 if(!v.shore&&t<1.16){
  P sun=v.ball();sun=dog::rotate(sun-P{960,h},-v.angle*.58)+P{960,h};
  double expose=1.-smooth(.42,1.1,t);
  for(int j=6;j>=1;j--)oval(sun,46+j*33,35+j*21,0xffe391,.059*expose);
  for(int i=0;i<9;i++){
   double v0=42+i*13;
   double x=sun.x-148+21*sin(i*3.39);
   nick({x,sun.y+v0},{sun.x+218+83*cos(i*2.44),sun.y+v0-3},i%2?2:5,0xffdd93,expose*.69);
  }
 }
 double room=v.shore?.59+.09*smooth(15.4,19,t):.739+.23*v.g/288.;
 double x0=v.shore?345+(v.x-1080)*.071+v.follow.x*10.:466-v.follow.x*6.57+(v.x-800)*.077;
 double z=min(room,max(.32,(h+(v.shore?-19.:45.))/327.));
 if(h>32)crater({x0,h+5},z);
 if(h>59){
  haze({x0-762,h-136*z},897*z,16*z,paper,.7,4311);
  haze({x0-271,h-78*z},939*z,14*z,0xffe9bd,.82,37);
  haze({x0+74,h-94*z},317*z,6*z,0xfbcc95,.88,842);
 }
 straits(v,dx,h);
 // Moving black pinpricks, then the two wings are legible as they pass.
 if(!v.shore&&t<8.66){
  for(int i=0;i<15;i++){
   double x=1930-131*t-v.follow.x*14+i*63.;
   double a=h-213+44*sin(i*.44)+12*sin(t*3.1+.21*i);
   double z0=.055+(i%4)*.021;
   flight({x,a-i*6.1},z0,11.24*t+.78*i);
  }
 }
 restore();
}
} // tide
