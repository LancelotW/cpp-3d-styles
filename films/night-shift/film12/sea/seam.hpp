#pragma once
#include "well.hpp"
namespace tide {
inline void straddle(const Lens&v,bool near){
 double t=v.t;
 if(v.shore||t<7.696||t>9.247)return;
 double xa=v.inv({-310,996}).x,xb=v.inv({2230,996}).x;
 v.begin();
 auto f=[&](double x){return P{x,water(x,t)};};
 if(!near){
  auto shore=[&](double x){return f(x)-P{0.,.36+.38*sin(.46*x+t*3.42)+.38*sin(.724*x-t*3.31)+.29*cos(1.33*x-t*4.19)};};
  // Blue just above the surface, where the dry world meets the wet.
  follow(shore,226,xa,xb);L(xb,16.27);L(xa,16.27);close();
  save();clip();wash(8.68,10.36,0x235b87,0x0d4767);
  for(int i=0;i<17;i++){
   double a0=i*.076;
   follow([&](double x){return shore(x)+P{.09*sin(t*4.35+i),a0+.037*cos(x*1.938-t*3.27+i)};},191,xa,xb);
   stroke(i%5?0x458fa0:0xa6d3c1,i%4?.014:.031,.873);
  }
  restore();follow(shore,217,xa,xb);stroke(ink,.027);
  follow([&](double x){return shore(x)+P{0.,.03};},219,xa,xb);stroke(paper,.031);
 }else{
  follow(f,217,xa,xb);stroke(ink,.098,.96);
  follow(f,217,xa,xb);stroke(foam,.057,.99);
  auto line=[&](double s){return f(s)+P{0.,.081+.042*cos(3.244*s-t*6.31)};};
  follow(line,217,xa,xb);stroke(0x4aabb1,.027);
  int i0=int(std::floor(xa*5.)),i1=int(std::ceil(xb*5.));
  for(int j=i0;j<i1;j++){
   Rand r(j*6315+1137);
   double x=(j+r.next())/5.+.18*sin(t*4.1+.327*j);
   P a=f(x),end=f(x+r(.22,.88));
   double h=r(-.097,.154);
   P b=mix(a,end,.58)+P{0.,h};
   C col=r.pick({paper,foam,0xaadfce,0x3b7c98,0x143f64});
   sweep(a,b,b,end,r(.02,.117),col,.89);
   for(int k=0;k<3;k++){
    P o=mix(a,end,r.next())+P{.0,r(-.067,.121)};
    double size=r(.006,.039);
    drop(o,-.24,r(1.3,3.1)*size,size,k?foam:0xadd9cc,ink,.91);
   }
  }
 }
 restore();
}
inline void sprayAtEntry(const Lens&v,bool front){
 double t=v.t;
 if(t<pearl-.1||t>9.347)return;
 for(int i=0;i<2;i++){
  double start=i?sink-.018:pearl;
  if(t<start-.013)continue;
  double age=t-start;
  double x=i?runX(sink)+1.16:ballPath(pearl).x;
  double y=water(x,t);
  double a=i?min(1.,age/.74):age/.72;
  double h=i?1.751:.822;
  v.begin();
  at({x,y},.063);
  if(age>.001){
   double spread=age*(i?5.17:4.176);
   double env=1.-smooth(.38,.79,age);
   ring({0.,0.},spread+.13,env,foam,ink,2.38);
   if(spread>.33)ring({0.,0.},spread-.16,env*.861,0xbbe1d0,ink,1.19);
  }
  restore();
  fountain({x,y},0.,h,a,1651+i*1087,front,0,.139,i?2:1);
  if(i){
   fountain({x-.62,water(x-.62,t)+.011},-.19,1.087,(age-.056)/.66,33571,front,-1,-.36,1);
   fountain({x+.719,water(x+.719,t)+.021},.27,.91,(age-.009)/.57,35719,front,1,.16,1);
  }
  restore();
 }
}
} // tide
