#pragma once
#include "track.hpp"
namespace tide {
// A fixed set of contact frames. Reconstructing each stance in ground
// coordinates prevents the paws slipping as the camera rolls and the ridge
// grows under them. A foot only advances while that leg is in the air.
inline dog::Pose ashore(const Lens&v,const dog::Pose& p){
 if(v.t<15.06||v.t>=19.84)return p;
 double t=v.t;
 auto model=p.rig;
 for(int k=0;k<4;k++){
  auto&leg=model.leg[k];auto&path=prints().path[k];
  auto prev=path.front();
  if(t<prev.a)continue;
  bool settled=true;
  double x=prev.x,h=0.,u=0.,run=1-smooth(17.24,18.26,t);
  for(auto next:path){
   if(t>=next.a){
    prev=next;x=prev.x;continue;
   }
   if(t>prev.b){
    settled=false;u=ramp(prev.b,next.a,t);
    x=mix(prev.x,next.x,smooth(0.,1.,u));
    h=(k<2?.153:.132)*(.84+.68*run)*(1.-.6*smooth(19.14,19.65,t));
    h*=16.*sq(u*(1-u))*(1.+.148*cos(pi*u));
   }
   break;
  }
  double blend=smooth(17.117,17.368,t);
  // At the instant the last diagonal pair sets down, its support already
  // belongs entirely to the beach, while the shoulders are still trotting.
  for(const Step& mark:path)if(mark.a>=17.131&&mark.a<17.36)
   blend=max(blend,rise(mark.a-.019,mark.a,mark.b,mark.b+.047,t));
  P dest=mix(leg.paw,p.c.local(v.map({x,-h})),blend);
  // The pad knows which of the four steps it is on. The carpus must
  // follow that step too. Interpolating two unrelated gait phases here
  // used to shorten a pastern and snap the hock forward over a fixed toe.
  const bool rear=k>=2;
  const double rest=smooth(19.36,19.84,t),stride=smooth(15.06,15.27,t);
  const double side=(k&1)?-1.:1.;
  const P joint=rear?model.h:model.s;
  P root=joint+P{(rear?.15:.26)*(dest.x-joint.x),.016*(1.-smooth(.0,.11,-dest.y))};
  // Roll the scapula with the reaching wrist just before touchdown.
  // The rib cage and the track of the toe both keep their own motion.
  P arm=dest-root;
  double excess=max(0.,arm.len()-(rear?.957:.804));
  root=root+arm.unit()*(.84*excess*excess/(excess+.018));
  root=mix(root,joint+P{side*.0285+.0005,0.},rest);
  leg.root=mix(leg.root,root,stride);
  double flex=.53*rise(.015,.24,.31,.87,u)-.125*rise(.57,.74,.82,.993,u);
  double angle=rad(dest-root)-(rear?.053:.126)+flex;
  P stand{rear?(k==2?.054:.078):(k==0?.066:.049),rear?.237:.169};
  P prior=leg.paw-leg.ankle;
  double roll=mix(rad(prior),mix(angle,rad(stand),rest),stride);
  double reach=mix(prior.len(),mix(rear?.224:.167,stand.len(),rest),stride);
  leg.paw=dest;leg.ankle=dest-polar(roll,reach);
  double curl=.66*rise(.03,.25,.61,.95,u)-.098*rise(.62,.76,.83,.98,u);
  leg.toe=mix(leg.toe,min(curl,8.65*h),blend);
  if(blend>.5)leg.planted=settled;
  leg.weight=mix(leg.weight,1.-smooth(0.,.044,h),blend);
 }
 return dog::finishPose(p.c,model);
}
inline constexpr double pawDown[]={.205,.085,.644,.525};
inline constexpr double pawUp[]={.375,.253,.821,.697};
inline double pushX(int k,int lap,int deck){
 double phase=.5*(pawDown[k]+pawUp[k]);double u=(lap+phase)/2.25;
 double x=runX(u);
 if(!deck)return x+dog::action::sprint(phase,k).paw.x;
 double m=Breaker(deck,u).slope(x);
 return x+dog::action::sprint(phase,k).paw.x/sqrt(1+m*m);
}
inline dog::Pose runner(const Lens&v,const dog::Pose& p){
 double t=v.t;
 if(t<1.131||t>launch+.06)return p;
 int i=t<jump1+.084?0:t<jump2+.1?1:2;
 if((t>jump1+.084&&t<land1-.083)||(t>jump2+.10&&t<land2-.082))return p;
 auto model=p.rig;
 for(int k=0;k<4;k++){
  int lap=int(std::floor(2.25*t-.5*(pawUp[k]+pawDown[k])+.5));
  double a=(lap+pawDown[k])/2.25,b=(lap+pawUp[k])/2.25;
  if(a<0||a>launch)continue;
  if(i==0&&a>jump1)continue;
  if(i==1&&(a<land1-.018||a>jump2))continue;
  if(i==2&&(a<land2-.018||a>launch))continue;
  auto&leg=model.leg[k];
  double react=rise(a-.052,a,b,b+.064,t);
  if(react<=0)continue;
  double x=pushX(k,lap,i),y=ground(i,x,t);
  P pad=p.c.local(v.map({x,y}));
  P shift=(pad-leg.paw)*react;
  leg.paw=leg.paw+shift;
  leg.ankle=leg.ankle+shift;
  if(t>=a&&t<=b){leg.planted=true;leg.toe=0.;}
 }
 return dog::finishPose(p.c,model);
}
} // tide
