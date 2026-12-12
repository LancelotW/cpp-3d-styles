#pragma once
#include <vector>

// The camera, actor, reflections, footprints and sound use these same
// support intervals. Distances on the beach are shoulder heights. In
// the portrait they are millimetres, with the wet sand ending at the slip.
namespace tide {
inline constexpr double home=15.5;
inline constexpr double shoulderMM=368.,homeX=1390.;
inline constexpr double rugEdge=2210.,sandEdge=2546.;
// Integral of the easing function, used to carry the strides through the
// pause at the tide line without slipping a planted foot.
inline double accord(double a,double b,double t){
 if(t<a)return 0;if(t>b)return t-.5*(a+b);
 double u=(t-a)/(b-a);return (b-a)*u*u*u*(1.-.5*u);
}
inline double returnPhase(double t){
 return .387+(t-home)*2.195-(2.195-1.511)*accord(17.24,18.19,t)-.441*accord(18.55,19.34,t)-1.07*accord(19.39,19.78,t);
}
inline double returnX(double t){
 double v0=2.195*2.12,v1=1.511*1.36,v2=1.07*1.36;
 return -(t-home)*v0+(v0-v1)*accord(17.24,18.19,t)+(v1-v2)*accord(18.55,19.34,t)+v2*accord(19.35,19.78,t);
}
inline double portraitX(double x){return homeX+shoulderMM*(x-returnX(20.));}
struct Step{double a,b,x;};
inline double jogBeat(int j,double cycle){
 constexpr double start[]={0.,.5,.49,.99};
 return home+(cycle+start[j]-.387)/2.195;
}
inline Step trotBeat(int j,int k){
 double a=jogBeat(j,k),b=a+.406/2.195;
 return {a,b,returnX(.5*(a+b))-(j<2?.071:-.921)};
}
struct Footing{
 std::vector<Step> path[4];
 Footing(){
  for(int k=-3;k<=4;k++)for(int j=0;j<4;j++){
   Step h=trotBeat(j,k);
   if(h.a<17.139)path[j].push_back(h);
  }
  auto add=[&](int j,double a,double b,double f){path[j].push_back({a,b,f});};
  // The last trot turns into five rather careful steps in each leg.
  // There is a slight check halfway through the exchange of leads.
  double d=returnX(20.);
  add(0,17.146,17.332,-8.161);add(0,17.617,17.885,-10.240);
  add(0,18.212,18.612,-11.811);add(0,18.888,19.332,-13.098);add(0,19.615,24.,d-.102);
  add(1,17.375,17.596,-9.264);add(1,17.894,18.265,-11.105);
  add(1,18.543,18.968,-12.490);add(1,19.312,24.,d+.152);
  add(2,17.370,17.588,-8.244);add(2,18.009,18.389,-10.420);
  add(2,18.728,19.194,-11.873);add(2,19.492,24.,d+1.183);
  add(3,17.141,17.330,-7.149);add(3,17.699,18.018,-9.598);
  add(3,18.394,18.812,-11.210);add(3,19.116,24.,d+.819);
 }
};
inline const Footing& prints(){static const Footing p;return p;}
}
