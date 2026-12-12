#pragma once
#include "cranes.h"
#include "motion.h"
namespace edition::wood {
inline constexpr double bridge=1./.93;
inline double pulse(double u,double t,double width){
 double x=(u-t)/width;return std::exp(-x*x);
}
inline double quint(double x){x=lim(x);return x*x*x*(10+x*(6*x-15));}
inline double driftin(double a,double b,double x){return quint((x-a)/(b-a));}
inline View plan(const char* s,double f,int n,int w,int h){
 View v(s,f,n,w,h);double t=v.t,u=v.u;
 if(std::strlen(s)==1){v.print=true;v.z=1;v.only=s[0]=='B';return v;}
 v.time=t;v.live=1;
 if(v.on("alone")){
  v.only=true;v.time=t+5.8;
  // Look across the unoccupied water in front of the animal. The third step
  // slows, and the long upward tilt waits for the call.
  Pt b=cranes::body(s,std::max(0.,f-4.),0);
  double move=sm(.25,4.48,t),up=sm(3.36,5.34,t),out=sm(5.99,8.57,t);
  v.x=mix(961.,b.x-171.,.74+.26*move)-39*up-27*out;
  v.y=654.-34.*move-142*up+52*out-17*sin(t*.78);
  v.z=1.08+.375*sm(.0,3.45,t)-.181*up-.106*out;
  v.roll=-.0068*sin(u*pi)+.006*pulse(t,4.37,.82);
 }else if(v.on("stain")){
  v.live=sm(.1,2.3,t);v.time=t*sm(0,2.42,t);
  double advance=driftin(.0,3.74,t),release=driftin(3.57,6.21,t);
  Pt e=cranes::eye(s,std::max(0.,f-2.2),1),b=cranes::bill(s,std::max(0.,f-2.2),1);
  double focus=sm(.52,3.39,t),focusY=sm(.14,3.1,t);
  v.z=(bridge+(5.17-bridge)*advance)*std::exp(-1.408*release);
  v.x=mix(900.,mix(mix(e.x,b.x,.236),993.,release),sm(0,2.22,t));
  v.y=mix(600.,e.y+mix(108.,435.,release)/v.z,focusY);
  v.roll=.0102*sin(focus*pi)-.005*release;
  if(f<=0){v.shot="C";v.x=900;v.y=600;v.roll=0;v.z=bridge;}
 }else if(v.on("answer")){
  v.time=6.97+t;
  Pt e=cranes::eye(s,std::max(0.,f-2.35),0),b=cranes::bill(s,std::max(0.,f-2.35),0);
  Pt other=cranes::eye(s,f,1);
  double ease=driftin(2.80,6.61,t),notice=sm(1.83,2.67,t);
  v.z=4.66+.74*sm(-.5,2.09,t)-.83*sm(1.95,3.41,t)-1.92*ease;
  v.x=mix(mix(e.x,b.x,.333),mix(e.x,other.x,.51),ease*.86)+12*notice;
  v.y=e.y+29+20*sm(1.7,3.9,t)+21*ease;
  v.roll=-.0082+.013*notice-.0032*ease;
  // Let us *see* the little one call. Cut on the open bill, to a completely still face.
  if(f<53.){
   const double push=driftin(-1.,3.52,t);
   v.z=1.85+.29*push;
   v.x=738.+18.*push; v.y=388.-44.*push;
   v.roll=-.0047+.002*push;
  }
 }else if(v.on("invitation")){
  v.time=t+14.;
  double a=pulse(t,2.37,1.36),b=pulse(t,5.10,1.19),close=sm(0,5.91,t),recover=sm(5.49,8.12,t);
  v.x=873-23*a+57*b+27*close;
  v.y=579+49*a+43*b+29*close-28*recover;
  v.z=1.191+.195*close+.047*a+.054*b-.194*recover;
  v.roll=.0047*sin(t*.89);
 }else if(v.on("dance")){
  v.time=t+22.;
  double one=sm(.04,2.37,t)-sm(4.10,6.04,t);
  double two=sm(5.97,7.67,t)-sm(9.31,10.90,t);
  double three=sm(10.24,11.99,t);
  v.z=1.086-.246*one-.239*two-.251*three-.06*pulse(t,6.33,.72);
  v.x=900-29*sin(.96*t)+33*three-21*pulse(t,6.38,.66);
  v.y=551-151*one-133*two-215*three+11*pulse(t,4.72,.19)+8*pulse(t,10.08,.16);
  v.roll=.013*sin(t*.93)-.014*three;
 }else if(v.on("air")){
  v.time=t+34;v.flight=true;
  v.x=864+20*sin(.63*t-.19);v.y=536.+51*sin(.57*t+.29);
  v.z=.874+.015*sm(.2,2.32,t)-.108*sm(2.31,5.28,t)+.10*sm(5.77,9.28,t);
  v.roll=.034*sin(t*.79+.32);
 }else if(v.on("settle")){
  double remain=std::max(0.,(n-1)/24.-t);
  double anchor=driftin(1.27,6.59,t),land=sm(.06,1.73,t),draw=sm(-.69,2.78,t);
  v.live=sm(.21,2.64,remain);v.time=-std::max(0.,remain-.21)*sm(.21,1.77,remain);
  v.z=mix(.835+.344*draw,bridge,anchor);
  v.x=900.-(1-anchor)*(34.-26*land+13*sin(t*1.2));
  v.y=mix(369+222*land+16*pulse(t,1.13,.19),600,anchor);
  v.roll=.0097*(1.-anchor)*cos(1.39*t);
  if(remain<=.1667){v.shot="D";v.f=0;v.t=0;v.y=600;v.x=900;v.z=bridge;v.roll=0;v.time=v.live=0;}
 }else{v.time=v.live=0;}
 v.wind=v.live*(.38+.43*sin(v.time*.66)+.13*sin(v.time*1.95+.4)+.18*sin(v.time*.19));
 if(v.on("alone"))v.wind+=.79*pulse(t,7.07,.95);
 if(v.on("dance"))v.wind+=.65*pulse(t,3.27,.79)+.72*pulse(t,7.94,.66);
 return v;
}
} // namespace
