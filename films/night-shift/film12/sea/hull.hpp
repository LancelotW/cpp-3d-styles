#pragma once
#include "horizon.hpp"
namespace tide {
// Long sea-going hulls with pale square mat sails. The forward yard and the
// spread of each oar have their own small motion against the vessel's roll.
inline void handAtOar(P seat,double a,double scale0,int i){
 at(seat,0,scale0);
 double lean=sin(a);
 P head={3.7*lean,-25+1.3*cos(a)};
 C jacket=(i%3==2?0xcb8041:(i%4==1?0x41778c:0x18415f));
 M(-8,3);Q(-8,-17,head.x-4,head.y+3);L(head.x+4,head.y+4);
 Q(11,-9,9,3);fill(ink);
 M(-5,1);Q(-5,-15,head.x-2,head.y+4);L(head.x+3,head.y+6);L(7,-1);fill(jacket);
 disk(head,4.35,ink);oval(head+P{1.,.1},2.79,3.9,0xd89351);
 P hat=head+P{.7,-3.};
 poly({hat+P{-10,2},hat+P{1,-7},hat+P{9,1},hat+P{4,3},hat+P{-4,3}},ink);
 poly({hat+P{-8,1},hat+P{1,-6},hat+P{8,.3},hat+P{3,1.6}},gold);
 P hand={-8.7+7.1*lean,-14.4+1.4*sin(a-.4)};
 M(head+P{1.8,8.5});Q({-3,-9},hand);stroke(sumi,5);
 sweep(head+P{2,8.6},{3,-13},{-2,-12},hand,3.,jacket);
 restore();
}
inline void fisherman(P pos,double roll,double z,double t,int i,int rig){
 // The graded silhouettes in the distance use exactly the same cuts.
 Rand r(3145+91*i);
 C straw=r.pick({0xd89b50,0xe0b369,0xd7974f,0xf3c775});
 C dark=i%3?0x102b4a:0x253f57;
 C sail=rig==2?0xefcc91:(i%3?0xffedc6:0xf8dfae);
 double wind=2.28*t+i*3.19,reef=.76+.16*sin(wind);
 at(pos,roll,z);
 bool high=z>.363;
 // The wood shadow dissolves under thin runnels of light.
 for(int k=0;k<13;k++){
  double y=r(1.,22.),x=r(-193,53)+cos(3.*wind+.77*k)*7;
  nick({x,y},{x+r(50,163),y+1.14},r(1.,5.),k%3?ink:paper,k%3?.73:.84,2.);
 }
 // Awning sticks on the low afterdeck and a short tiller.
 ray({-122,-32},{-177,-85},3.2,dark);
 ray({-143,-57},{-176,-85},1.51,0xeec57c);
 ray({-180,-86},{-167,-79},3.,dark);
 poly({{-118,-28},{-114,-58},{-54,-55},{-46,-16}},dark);
 poly({{-114,-30},{-110,-54},{-58,-52},{-51,-23}},0x7c5742);
 poly({{-127,-52},{-112,-64},{-48,-60},{-36,-47},{-66,-50}},0x152d49);
 poly({{-123,-53},{-112,-61},{-49,-57},{-42,-51}},straw);
 if(high)for(int m=0;m<5;m++){
  double x=-114+m*13;
  ray({x,-53+(m*.63)},{x-2,-25},3.64,dark);
  ray({x+1.3,-53+(m*.63)},{x-.7,-27},1.04,paper);
 }
 int crew=z>.28?6:3;
 for(int j=0;j<crew;j++){
  double a=6.17*t+.31*j+i;
  double x=-34+23.7*j;
  handAtOar({x,-19+1.31*sin(j*4.)},a,.84+.07*cos(j*71.),i+j);
 }
 // The dark bow rises in a dry curve and meets the end of the main sheet.
 M(-148,-41);Q(-3,-13,143,-46);Q(126,-12,92,-3);Q(-13,6,-122,-6);Q(-125,-21,-154,-37);close();fill(dark);
 M(-136,-33);Q(-4,-12,131,-41);Q(119,-26,108,-20);Q(-37,-4,-126,-21);fill(straw);
 sweep({-137,-32},{-61,-15},{75,-28},{136,-39},3.6,paper);
 sweep({-141,-40},{-63,-23},{103,-29},{146,-49},4.,dark);
 M(-127,-23);Q(-30,-6,112,-22);stroke(ink,1.9);
 sweep({-116,-13},{-32,-9},{63,-13},{110,-19},2.1,0xe8ad58);
 ray({111,-40},{146,-48},5.,dark);
 if(high){
  for(int j=0;j<18;j++){
   double q=j/18.;double x=mix(-126.,123.,q);
   double y=-32+34*q*(1.-q)-6.3*q;
   ray({x,y-1},{x-3,y+10},1.69,0x765437,.84);
   ray({x+1,y},{x-2,y+9},.68,0xffde91);
  }
 }
 for(int j=0;j<crew;j++){
  double a=6.17*t+.31*j+i;
  P h={-38+23.7*j+6.1*sin(a),-31.1+2.35*sin(a-.4)};
  P b=h+P{-36-23.4*sin(a),43.-8*cos(a)};
  ray(h,b,2.64,dark);
  nick(h,b,1.13,straw,.98);
  sweep(mix(h,b,.69),mix(h,b,.93),b,b+P{-4,4},4.2,dark);
  if(b.y>.66)nick(b-P{14.,1.},b+P{42,1},4.,foam,.89);
 }
 if(rig){
  double ht=(rig==2?153:195)*r(.91,1.117);
  double ax=8+.7*sin(wind*1.87);
  P base={ax-13,-25},top={ax+7,-ht-38};
  ray(base,top,6.3,dark);ray(base+P{-.6,0},top,2.,straw);
  ray({-117,-37},top,1.19,ink);ray({132,-43},top,1.4,ink);ray({-76,-34},top,.76,ink);
  P left=top+P{-52.,25.},right=top+P{64.,21.};
  auto canopy=[&](double u,double v){
   double blast=sin(wind*.81+.34+v*.7);
   double belly=sin(pi*v)*(18+8.*blast);
   double ruff=sin(pi*u)*sin(v*11.+.43*wind)*1.62;
   return mix(left,right,u)+P{-.083*ht*v+belly*(.7+.32*u)+u*v*14.2,ht*(.569+.248*reef)*v+ruff+.039*u*v*ht};
  };
  auto seam=[&](double a,double b){
   M(canopy(a,0));L(canopy(b,0));
   for(int k=1;k<=16;k++)L(canopy(b,k/16.));
   for(int k=1;k<=6;k++)L(canopy(mix(b,a,k/6.),1.));
   for(int k=16;k>=0;k--)L(canopy(a,k/16.));close();
  };
  auto warp=[&](double u){follow([&](double b){return canopy(u,b);},18);};
  seam(0,1);fill(sail);
  for(int j=0;j<7;j++){
   seam(j/7.,(j+1)/7.);
   fill(j%3==0?paper:(j%3==1?straw:0xf4c680),j%3==0?.59:.31);
   warp(j/7.);stroke(j%3?0xa77c48:ink,j==0?2.6:.99,j%3?.82:.59);
  }
  if(high){
   for(int j=0;j<15;j++){
    double v0=(j+r.next())/15;
    nick(canopy(r(.06,.33),v0),canopy(r(.44,.97),v0),r(.5,1.8),0xc18b58,.56);
   }
   for(int k=0;k<4;k++){
    double f=.22+.085*k;
    nick(canopy(.022,f),canopy(.126,f+.017),4.14,0xbe8c4f,.63);
   }
  }
  // Small double clasp, repeated in the woven loops above and below.
  if(rig==2){
   P mark=canopy(.62,.31);for(int k=0;k<3;k++){
    at(mark,k*tau/3);M(0,-3);Q(-13,-12,-3,-21);Q(13,-14,0,-3);fill(dark,.96);
    nick({0,-4},{-2,-18},2.,sail,.97);restore();
   }
   disk(mark,2.74,dark);
  }
  seam(0,1);stroke(dark,2.17);
  ray(left-P{11.,0},right+P{12.,-.8},4.91,dark);ray(left,right,1.11,straw);
  ray(top,left,1.76,dark);ray(top,right,1.76,dark);
  ray(canopy(.02,1),{-73,-28},1.52,dark);ray(canopy(.97,1),{123,-42},1.62,dark);
  double k=sin(t*7.1+i);
  M(top+P{1.,2});Q(top+P{-18.,-3+k*4.7},top+P{-41.,6.+8*k});
  L(top+P{-29.,8.+6*k});L(top+P{-42.,12.+9*k});
  Q(top+P{-18.,8+k*5},top+P{1.,12});close();fill(0xd07534);
  nick(top+P{-1,4},top+P{-24.,5.+k*6.},1.7,paper,.91);
 }else{
  ray({97,-29},{119,-99},3.34,dark);
  P p={119,-99}; P q=p+P{-34.,7.+6*sin(wind*2.3)};
  nick(p,q,11.,0xecbd71);nick(p+P{1.,5},q+P{4,5},4.,0x97532a);
 }
 sweep({-204,-3},{-142,-26},{-143,12},{6,-3},8.,foam);
 sweep({-121,3},{-42,1},{72,-8},{129,-15},4.,foam);
 sweep({57,0},{105,-15},{117,2},{158,-6},6.,foam);
 if(high){
  for(int k=0;k<23;k++){
   double q=r(-.3,.94);
   P p={mix(-107,154,q),-sq(q)*13+5*sin(q*13)+r(-5,7)};
   nick(p-P{21,0},p+P{8.,1.},r(.55,2.16),k%4?paper:ink,.78);
  }
 }
 restore();
}
} // tide
