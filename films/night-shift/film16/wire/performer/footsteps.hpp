#pragma once
#include "score.h"
namespace wire::artist {
// Gait is solved in two spaces. The clock knows the immutable X marks and
// vertical impulse of each step. That pressure moves the cable. Only then
// does the dancer solve his legs on the true, moving support.
template<size_t N> void Beat::traverse(double t,const Walk<N>& walk){
 const auto& r=walk.marks;
 const int n=int(N)+2;
 int j=2;while(j<n&&r[j].t<=t)j++;
 bool begin=j==2, end=j==n,opening=begin&&walk.start<5;
 int index=walk.index(j), planted=1-index;
 const auto back=r[j-2], on=r[j-1];
 Landing to=end?on:r[j];
 int d=walk.facing;
 if(end)to.t+=.946;
 const double dt=to.t-on.t;
 double a=sat((t-on.t)/dt),lift=end?to.t:walk.toeOff(j);
 auto& lead=shoe[planted];auto& free=shoe[index];
 double q=end?0.:sat((t-lift)/(to.t-lift));
 double ride=sq(sin(pi*q));
 double arc=ride*(1.42-.42*ride);
 double w=sin(pi*a),sign=planted==right?1.:-1.;
 double reach=std::abs(to.x-on.x);
 double yielding=smooth(.012,.175,a);
 double into=begin?.5+.5*weight(on.t-.363,lift-.068,t):end?.5*weight(.0,.31,a):weight(.0,.232,a);
 double pulse=sq(sin(pi*sat(q*1.19)));
 // A hand's corrective twist dies away through each foot transfer.
 // An alternating bare sine would stop and reverse in a single exposure.
 double twist=1.29903810568*sin(a*tau)*w;
 double sideLoad=w*sign;
 if(opening)into=.682+.318*weight(2.57,lift-.014,t)+.029*beat(1.846,.116,t)-.015*beat(2.209,.242,t);
 if(end)into+=.068*beat(.448,.195,a)*(1.-a)*smooth(0,.3,a);
 double yaw0=d>0?0.:pi;
 yaw=yaw0;
 lead.x=on.x;lead.yaw=yaw0;lead.weight=into;
 lead.tip=begin?0.:-.078*(1.-yielding);
 lead.roll=begin?0.:.014*sign*sin(pi*yielding);
 lead.rock=.104;lead.curl=begin?0.:.047*(1.-yielding);
 // The grade is felt in the ankle. On the quicker uphill passage the
 // heel unwinds early and he points through the ball a little longer.
 double climb=push(84.18,91.12,103.41,110.64,t);
 double under=begin?weight(on.t-.081,lift-.014,t):weight(.061-.03*climb,.29-.044*climb,a);
 double through=weight(.049+.062*climb,.773,q);
 double rocker=under*(1.-through);
 if(end)rocker=0.;
 double lift0=(.061+.005*drift(t*.43)+.067*(reach-.409))*(1.+.069*sign);
 double x=begin?s4(q-(opening?.024:.009)*ride):(.72*s4(q)+.28*smooth(0,1,q));
 double lateral=(.1186+.009*drift(t+.7*planted))*arc+.018*sq(sin(tau*q));
 // The ball finds the cable while the heel is still just proud.
 free.x=mix(back.x,to.x,x);
 free.z=-sign*d*lateral;
 free.air=std::max(0.,lift0*arc*(1.083-.225*q));
 free.yaw=yaw0+sign*(.116+.026*drift(t*.29))*arc;
 free.roll=sign*(-.061*pulse+.029*ride);
 free.rock=.104;
 free.tip=-(.269+.082*climb)*rocker-.078*weight(.57,1.,q)+.102*pulse*weight(.12,.64,q);
 free.curl=(.194+.071*climb)*rocker+.047*weight(.55,1.,q);
 free.weight=1.-into;
 if(opening){
   // An involuntary halt in the heel, then his decision.
   lead.rock=.076;
   lead.tip-=.031*beat(1.79,.164,t)+.048*beat(2.247,.141,t)+.011*weight(3.14,3.64,t)*(1.-weight(3.75,4.37,t));
   lead.curl=.95*std::abs(lead.tip);
   lead.roll+=.023*beat(1.85,.174,t)-.021*beat(2.217,.158,t);
 }
 // Centre of mass has a much gentler trajectory than pressure. During
 // double contact it travels between both feet. The centre of pressure
 // moves from ball to ball a fraction later, holding the cable instead.
 double first=(on.x+back.x)*.5,next=(on.x+to.x)*.5;
 cx=mix(first,next,a-.037*sin(tau*a));
 cx-=d*.017;
 if(begin){
   const double start0=opening?on.t-.641:(d>0?76.996:121.461);
   cx=first-.017*d+(.051*d)*weight(start0,on.t+.206,t)+
       (next-first-.051*d)*(.595*a+.405*weight(.015,.987,a));
   if(opening)cx+=.067*(1.-weight(2.691,4.421,t))+.013*beat(1.848,.192,t);
 }
 if(end)cx=first-.017*d+.014*d*w*w;
 else{
   // Join the speed, not just the mark, at each crossing of the legs.
   // Keep his characteristic hesitation at the start of each passage.
   auto v=[&](int k){
      if(k<2||k>=n)return 0.;
      double h=(r[k].x-r[k-2].x)*.5/(r[k].t-r[k-1].t);
      return k==2?.595*(h-.051*d/(r[k].t-r[k-1].t)):(1.-.037*tau)*h;
   };
   double here=v(j);
   double v0=begin?0.:.5*(v(j-1)+here);
   double v1=j+1==n?0.:.5*(here+v(j+1));
   auto easeEnd=[](double u){return u*sq(sq(1.-u));};
   cx+=dt*((v0-here)*easeEnd(a)-(v1-here)*easeEnd(1.-a));
 }

 cz=d*sideLoad*.014;
 if(begin)cz+=sign*d*.018*weight(on.t-.533,on.t+.147,t)*(1.-weight(.0,.67,a));
 double travelToe=end?.016*weight(.011,.71,a):.084*weight(.112,.94,a)-.029*push(.039,.164,.322,.737,a);
 if(begin)travelToe+=.042*weight(on.t-.251,on.t+.277,t)*(1.-weight(.056,.84,a));
 pressure=mix(back.x+d*(.084-.068*(end?weight(.0,.693,a):0.)),on.x+d*travelToe,into);
 if(begin&&!opening)pressure-=.026*d*(1.-weight(on.t-.298,on.t+.128,t));
 if(opening)pressure+=.021*beat(1.801,.142,t)-.013*beat(2.165,.146,t);
 // Small enough to sense the loaded wire rebound, never a trampoline.
 double speed=std::min(1.5,reach/(dt*.49));
 double swing=.5-.5*cos(tau*a);
 force+=.0142*speed*(.643*sin(tau*a)+.636*sin(2*tau*a))*w;
 side=sign*(.0126*speed-.0019*twist)*swing;
 pace=speed*smooth(0.,.062, t-on.t);
 if(end)pace=0.;
 double cadence=begin?smooth(.0,.142,a):end?smooth(1.,.07,a):1.;
 cycle=a;stride=sign*w*cadence;stance=sign*(1.-2*weight(.75,1,a));
 strideRise=w*w*cadence;catchup=free.air;lilt=sign*twist*cadence;
 osc=sideLoad*(1.-.44*pulse)*cadence;
}
inline void Beat::bow(double t){
 const double adapt=push(53.78,55.32,76.14,76.996,t);
 const double rock=push(60.97,62.817,65.21,66.917,t),up=push(71.39,73.316,75.5,76.895,t);
 const double settle=weight(62.067,66.633,t)-weight(71.45,75.766,t);
 const double slide=weight(62.898,65.093,t)-weight(73.14,75.265,t);
 const double ease=weight(62.165,65.28,t)-weight(72.899,75.544,t);
 const double press=push(65.614,66.882,71.492,72.988,t);
 const double lift=push(62.819,63.559,64.243,65.229,t)+push(73.019,73.736,74.329,75.342,t);
 const double strength=push(62.88,64.521,65.138,66.429,t)+push(72.141,73.287,75.039,75.934,t);
 double front=.5+.5*(rock+up)-.126*press;
 const double ready=push(59.35,61.223,61.926,62.851,t);
 front=sat(front+.019*ready);
 auto& free=shoe[left];auto& planted=shoe[right];
 planted.x=pauseFront;planted.rock=mix(.104,.065,adapt);planted.weight=front;
 free.x=mix(pauseRear,backToe-.131,slide);
 free.air=.066*lift;free.z=-.071*lift;
 free.yaw=.083*lift;free.tip=-1.295*ease;free.curl=.29*sin(pi*ease)+.078*ease;free.rock=mix(.104,.131,adapt);
 free.roll=-.026*lift;free.weight=sat(.133*press+.50*(1.-press)*(1.-(rock+up))-.019*ready);
 cx=(pauseFront+pauseRear)*.5-.017+.104*(rock+up)-.197*settle+.008*ready;
 cz=.014*strength-.044*press;
 kneel=settle;lower=slide;knee=push(65.379,66.657,71.476,72.866,t);
 pitch=push(66.926,68.575,69.358,70.971,t);
 heel=press;plie=settle;
 // As the cable receives the knee, it takes over some of the load under
 // the trailing toes. The hinge is on the kneecap, not on the hem.
 double back=mix(free.x+.016,backToe+.267,press);
 pressure=mix(back,planted.x+.016-.065*settle,front);
 force+=adapt*(-.022*beat(62.735,.476,t)+.022*beat(65.867,.61,t)
       +.012*beat(66.656,.151,t)+.025*beat(72.247,.387,t)-.022*beat(74.95,.52,t));
 side=.011*rock-.014*press+.014*up;
}
inline void Beat::about(double t){
 double adapt=push(113.1,113.877,121.059,121.461,t);
 double before=weight(115.189,116.28,t),after=weight(120.393,121.453,t);
 double on=before-after,u=turn(t),phase=u/pi;
 double air=push(116.197,117.275,119.547,120.506,t);
 pivot=phase;yaw=u;
 double arc=sin(u),radius=arc*arc;
 double windup=push(114.625,115.562,116.16,117.202,t);
 double pushOff=push(115.664,116.578,119.904,120.637,t);
 Slipper& hold=shoe[right];Slipper& free=shoe[left];
 double pole=pivotFront+sole_ball;
 hold.rock=mix(.104,sole_ball,adapt);hold.weight=.5+.5*on;
 hold.x=pole-sole_ball*cos(u);hold.z=sole_ball*sin(u);
 hold.tip=-(.289+.116*radius)*pushOff;hold.roll=-.047*arc;
 hold.yaw=u;hold.curl=.194*pushOff;
 free.weight=.5*(1.-on);
 free.x=mix(pivotBack,turnedFront,phase)+.246*radius;
 free.z=-.218*air*arc;
 free.tip=-.207*air-.082*push(119.621,120.488,120.537,120.762,t);
 free.rock=mix(.104,.108,adapt);free.curl=.096*air;
 free.air=.144*air+.026*radius;
 free.yaw=pi*weight(116.107,120.449,t);
 free.roll=-.10*air*arc;
 double standIn=.5*(pivotFront+pivotBack)-.017;
 double standOut=.5*(turnedFront+pivotOut)+.017;
 cx=mix(mix(standIn,pole-.057*arc,before),standOut,after)-.011*windup;
 cz=.048*arc;
 pressure=mix(mix(standIn+.033,pole,before),standOut-.033,after);
 force+=adapt*(-.025*beat(115.788,.354,t)+.027*beat(116.338,.48,t)-.017*beat(119.389,.72,t)+.021*beat(120.543,.373,t));
 side=-.021*windup+.014*arc-.012*adapt*beat(120.71,.439,t);
 plie=.118*windup+.085*air+.093*adapt*beat(120.557,.398,t);
}
inline Beat::Beat(double t){
 if(t<53.78)traverse(t,firstWalk());
 else if(t<76.996)bow(t);
 else if(t<113.1)traverse(t,secondWalk());
 else if(t<121.461)about(t);
 else traverse(t,lastWalk());
 force+=.00216*drift(t*1.481)+.00302*sin(t*2.14)+.011*beat(1.786,.169,t);
 side+=.0052*drift(t*2.788)+.0062*sin(t*1.856+.7);
 stance=shoe[right].weight-shoe[left].weight;
}
}
