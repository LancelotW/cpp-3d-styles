#pragma once
#include "bench.hpp"
#include "footfalls.hpp"
namespace tide {
// Distances in one standing shoulder height. The travelling wave is a sheet
// in these coordinates and is also the surface used for paw contact.
constexpr double pace=4.25*2.25;
constexpr double jump1=1.25,land1=2.704444444,jump2=5.253333333,land2=6.26;
constexpr double launch=7.475555556,sink=8.80,pearl=8.12,exchange=310./24.;
constexpr double touch=12.508,grip=12.654;
constexpr double R=.1175;inline const double firstBounce=(540+sqrt(540.*540+4.*920.*(792-564-288*R)))/1840.;
inline double shelf(double r){
 return key(r,{{-42,8.72},{-32,7.48},{-26.6,8.36},{-22.4,7.985},{-18.5,8.90},
  {-15.1,9.27},{-12.6,8.66,-.43},{-9.8,6.92,-.762},{-7.1,4.49,-.95},
  {-4.22,2.061,-.718},{-2,.702,-.448},{-.4,.115,-.237},
  {.87,-.041,.012},{2.17,.219,.38},{3.78,1.325,1.088},{4.579,2.612,2.26},{4.88,3.88,5.88}});
}
struct Breaker{
 int order;double t,px,py,wide,high,twist;
 Breaker(int i,double t):order(i),t(t){
  if(i==1){
   px=47.52+.32*(t-5.2)+.195*sin(2.8*t-.43);
   high=.59+.403*ease(1.7,5.24,t)-.31*ease(5.41,6.83,t);
   py=.12+8.41*(1-high)+.117*sin(2.9*t);
   wide=1.;twist=.18+.81*smooth(4.5,5.81,t);
  }else{
   px=69.33+.23*(t-7.4)+.134*cos(3.118*t);
   high=.483+.235*ease(5.29,7.54,t)-.212*ease(7.91,8.85,t);
   py=.082+5.99*(.756-high)+.18*sin(2.98*t-.43);
   wide=.752;twist=.37+.74*smooth(6.76,8.2,t);
   double k=smooth(7.51,8.57,t);px+=.91*k;py+=1.037*k;
  }
 }
 double bend(double r)const{
  double f=smooth(-7,-17,r),lead=smooth(-2,4.7,r);
  return (.052+.117*f)*sin(1.28*r-3.1*t+.9*order)
    +(.077+.151*f)*sin(.668*r-t*1.617)
    +.027*sin(2.29*r-5.061*t)+lead*(twist-.59)*(.39+.872*lead)
    +double(order==2)*(.572*cos(r*.49+t*.57)*smooth(1,-8,r)-.13*lead
          +sboil(r));
 }
 double sboil(double r)const{
  if(order!=2||t<7.43)return 0.;
  double rush=smooth(7.43,8.391,t);
  return rush*smooth(-2.39,2.63,r)*1.42+sq(rush)*smooth(.71,4.86,r)*3.067;
 }
 double top(double r)const{return shelf(r)+bend(r)+(order==1?7.8*smooth(-21,-32,r):12.1*smooth(-16.3,-28.8,r));}
 double y(double x)const{return py+high*top((x-px)/wide);}
 double slope(double x)const{return (y(x+.022)-y(x-.022))/.044;}
 P p(double r,double h)const{return {px+r*wide,py+h*high};}
 P edge(double r)const{return p(r,top(r));}
};
inline double ground(int track,double x,double t){
 return track==0?0.:Breaker(track,t).y(x);
}
inline double water(double x,double t){
 return 10.12+.153*sin(1.17*x-3.1*t)+.071*sin(2.74*x-4.97*t+.13)+.068*cos(.83*x+2.78*t);
}
inline int stage(double t){return t<jump1?0:t<jump2?1:2;}
// Stride is measured along the slope. Integrate the horizontal component
// instead of speeding the feet up on the long steep climb.
struct Rail{
 static constexpr int hz=192;
 std::array<double,10*hz+1> X{};
 Rail(){
  double x=0.;
  for(size_t i=0;i<X.size();i++){
   double t=(i+.5)/hz;X[i]=x;double rate=pace;
   if((t>=land1&&t<jump2)||(t>=land2&&t<launch)){
    Breaker w(t<jump2?1:2,t);
    rate/=sqrt(1+sq(w.slope(x+.5*pace/hz)));
   }
   x+=rate/hz;
  }
 }
 double operator()(double t)const{
  if(t<=land1)return t*pace;
  double q=std::clamp(t*hz,0.,double(10*hz)-.001);int k=int(q);
  return mix(X[k],X[k+1],q-k);
 }
};
inline double runX(double t){static const Rail rail;return rail(t);}
inline double arc(double t,double a,double b,double y0,double y1,double gravity){
 return mix(y0,y1,(t-a)/(b-a))-(.5*gravity*(t-a))*(b-t);
}
inline double forwardY(double t){
 if(t<jump1)return 0.;
 if(t<land1)return arc(t,jump1,land1,0.,ground(1,runX(land1),land1),15.28);
 if(t<jump2)return ground(1,runX(t),t);
 if(t<land2)return arc(t,jump2,land2,ground(1,runX(jump2),jump2),ground(2,runX(land2),land2),20.21);
 if(t<launch)return ground(2,runX(t),t);
 return arc(t,launch,sink,ground(2,runX(launch),launch),water(runX(sink)+1.36,sink)-.29,22.36);
}
inline double approach(double t){
 return key(t,{{0,508./288.,245./288.},{.39,(508.+.39*245)/288.,245./288.},{.85,2.58},
  {1.48,2.864},{2.34,3.4},{2.98,2.351},{3.59,2.71},{4.196,3.19},{4.635,2.56},
  {5.19,3.91},{5.784,4.07},{6.3,2.35},{6.71,2.13},{7.01,2.618},{7.74,3.727},{pearl,4.75,1.82}});
}
inline const double taps[]={firstBounce,2.376,3.177,3.857,4.472,4.957,5.966,6.524,6.991,7.325,pearl};
inline double ballLevel(int j){
 double t=taps[j],x=runX(t)+approach(t);
 if(j==0)return -R;
 if(j==10)return water(x,t)-R*.922;
 Breaker w(j<6?1:2,t);
 // Compress the white cap very slightly. The radius is measured normal
 // to the running surface, including on the steep climb up the face.
 double normal=sqrt(1.+sq(w.slope(x)));
 return w.y(x)-R*.922*normal;
}
inline P ballPath(double t){
 if(t<firstBounce)return {runX(t)+approach(t),(-228.-540.*t+920.*t*t)/288.};
 if(t<pearl){
  int j=1;while(j<10&&t>=taps[j])j++;
  double g[]={0,14.8,18.21,19.46,20.39,22.29,23.3,24.1,25.18,32.21,50.18};
  double x=runX(t)+approach(t);
  return {x,arc(t,taps[j-1],taps[j],ballLevel(j-1),ballLevel(j),g[j])};
 }
 double x0=runX(pearl)+approach(pearl),x1=runX(sink);
 return {key(t,{{pearl,x0,9.3},{sink,x1+3.685,5.79},{9.5,x1+7.25},{10.16,x1+9.92},
           {10.86,x1+11.15},{11.39,x1+12.87},{11.93,x1+14.48},{12.63,x1+15.76}}),
  key(t,{{pearl,ballLevel(10),10.8},{sink,14.33,4.81},{9.72,17.9,2.74},{10.47,19.08,.49},
         {10.77,19.02,-.68},{11.41,17.87,-3.41},{11.98,14.89,-6.61},{12.86,7.3,-8.28}})};
}
inline P diver(double t){
 if(t<=sink)return {runX(t),forwardY(t)};
 return {runX(sink)+key(t,{{sink,0,pace},{9.25,3.204,5.1},{10.41,8.34},{10.95,9.517},
                    {11.69,11.932},{12.52,14.29},{13.,15.46}})+.60*bump(10.68,.346,t)+1.32*smooth(11.48,12.69,t),
         key(t,{{sink,forwardY(sink),15.14},{9.32,15.698,6.76},{10.19,19.56,2.43},
                {10.75,20.04,0},{11.36,19.42,-2.65},{12.23,14.84,-8.17},{13.,8.5,-7.3}})-.796*smooth(11.61,12.67,t)};
}
struct Lens{
 double t,x,y,g,angle,horizon;
 P follow;bool shore;
 double undertow;
 explicit Lens(double time):t(time),shore(t>=exchange){
  if(shore){
   angle=key(t,{{12.7,-.051},{13.82,.016},{14.93,-.012},{16.36,.005},{17.32,0.},{20.,0}});
   g=key(t,{{12.7,133},{13.63,112},{14.83,121},{15.5,146},{16.35,178},{17.40,238},{18.39,338},{19.32,405},{19.84,423}});
   x=key(t,{{12.7,4150,-1426},{13.71,3158,-687},{14.88,2512,-528},{15.5,2079,-771},{16.27,1472,-732},
      {16.97,1034,-416},{17.66,837},{18.23,871},{19.1,991},{19.81,1010}});
   y=key(t,{{12.7,864},{13.89,693},{14.93,588},{15.56,620},{16.64,672},{17.57,764},{18.94,817},{19.71,820}});
   horizon=key(t,{{12.7,238},{13.69,180},{14.97,246},{16.02,293},{17.67,387},{18.8,446},{20.,479}});
   follow={returnX(t),0.};undertow=0.;return;
  }
  x=key(t,{{0,831},{.379,831},{1.23,666},{1.839,742},{2.232,854},{2.785,823},{3.335,751},{3.88,855},
     {4.88,694},{5.43,814},{5.847,864},{6.56,788},{6.945,825},{7.597,632},{8.23,675},{8.78,731},
     {9.72,806},{10.73,927},{11.275,842},{11.8,758},{12.63,888},{13,870}});
  y=key(t,{{0,792},{.34,792},{1.26,523,-373},{1.741,321},{2.067,379,350},{2.70,678,378},{3.36,784},{3.65,791},
       {4.18,705},{4.9,463},{5.25,442,-146},{5.62,319},{6.26,662,369},{6.795,766},{7.18,677},
       {7.51,417,-529},{7.857,224},{8.14,277,418},{8.8,584,344},{9.78,718},{10.48,743},{11.38,813},{12.28,733},{12.92,557}});
  g=key(t,{{0,288},{.39,288},{.91,248},{1.36,163},{2.029,83},{2.417,93},{2.71,122},{3.39,200},{3.715,207},
       {4.221,152},{4.878,93},{5.395,76.5},{5.87,93},{6.26,146},{6.87,211},{7.145,186},{7.65,109},{8.1,63},
       {8.37,83},{8.805,165},{9.54,236},{10.215,255},{10.937,303},{11.634,198},{12.349,242},{13.,285}});
  angle=key(t,{{0,0},{.378,0},{1.2,-.019},{1.89,.063},{2.86,.014},{3.86,-.05},{4.76,.047},{5.39,.021},{6.25,-.094},
        {6.85,.034},{7.693,.088},{8.79,-.051},{9.46,-.155},{10.71,.087},{11.41,.046},{12.418,-.119},{13.,0.}});
  horizon=key(t,{{0,595},{.44,572},{1.36,379},{2.334,181},{3.133,417},{3.68,523},{4.35,415},
      {5.13,637},{5.716,528},{6.37,364},{6.927,583},{7.72,431},{8.295,186},{8.91,-223},{9.46,-641}});
  follow=diver(t);undertow=smooth(8.707,9.28,t);
 }
 P map(P p)const{return P{x,y}+dog::rotate(p-follow,angle)*g;}
 P inv(P p)const{return follow+dog::rotate(p-P{x,y},-angle)/g;}
 P drift(P p,double a)const{return dog::rotate(p-P{960,horizon},angle*a)+P{960,horizon};}
 void begin()const{at({x,y},angle,g);move(-follow.x,-follow.y);}
 void sky(double z=.54)const{at({960,horizon},z*angle);move(-960,-horizon);}
 P ball()const{return map(ballPath(t));}
};
} // tide
