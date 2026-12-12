#pragma once
#include "homestead.h"
namespace edition::wood::valley {
inline void birdmark(Ctx c,Pt p,double a,double b,double k,double alpha){
 push(c);shift(c,p.x,p.y);scale(c,k,k);CGContextRotateCTM(c,b);
 // Four knife cuts, two for the level neck and feet and two for the beat.
 fill(c,0x203142,.93*alpha);
 blade(c,{-4,0},{-1,-1.52},{6,-.62},1.87,.47);
 cut(c,{-10,.97},{8,-.82},1.03,-.04);
 for(int side:{-1,1}){
  Pt w={-4.+side*4.4,-6.2*a+side*1.89},z={-9.4+side*9.6,-9.*a+side*1.46};
  Pt d=lerp(w,z,.47)+Pt{-.61,-1.21};
  M(c,-2.92,.05);Q(c,w,d);L(c,z);Q(c,w+Pt{.54,2.14},{1.86,-.1});close(c);
 }
 solid(c);
 fill(c,0xf7e4bc,.83*alpha);blade(c,{-4.77,.5},{-1.,-1.6},{1.54,-.53},1.29,.44);solid(c);
 pop(c);
}
inline void skein(Ctx c,const Lens&l){
 Dice r(18427);double t=l.t;
 for(int line=0;line<2;line++)for(int j=0;j<(line==0?18:14);j++){
  double lag=j*.13+.4*line;
  double offset=j*(line==0?102:-96.);
  double z=4270+offset*.47+line*846+r(-79,52);
  double x=-1180+453*t-87*j+line*620+r(-17,17);
  double y=592+942*sm(.89+lag*.16,5.65+lag*.15,t)+j*(line==0?14:-20)+r(-25,22)+36*sin(t*.92+lag);
  Pt p=l(x,y,z);
  double k=l.factor(x,y,z)*r(2.43,3.83);
  double b=.36+std::sin(r(0,6.24)+t*r(4.125,5.135))*.88;
  double vis=sm(1.51,2.79,t)*(.74+.16*std::sin(t+.4*j));
  birdmark(c,p,b,-.08+.1*sin(t*.7+lag),k,vis);
 }
}
}
