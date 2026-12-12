#pragma once
#include "instruments.hpp"

// Ten seconds borrowed from the absence in the original elegy. This is a
// single, almost unheld G, heard as an instrumental afterimage. The eye is
// never given a voice, breath, heartbeat, wet blink or synchronized impact.
constexpr double INSERT_AT=17., INSERT_LENGTH=10., RECUT_FILM=196.;

inline void eyeWater(Track&out,double at,double length,double peak,double pan,
                     double colour,uint64_t seed,double scale){
 Random r(seed);Band mass(29.3*colour,.62),roll(73.1*colour,.68),shear(146.3*colour,.63);
 Low bottom(16.),top(310.*colour),motion(1.3);
 Track raw(frames(length*scale));double maximum=0;
 for(int i=0;i<int(raw.size());i++){
  double t=i*DT/scale,u=t/length,n=r.noise();
  double y=.67*mass(n)+.39*roll(n)+.11*shear(n);y-=bottom(y);
  double e=window(t,length,std::min(.70,length*.35),std::min(.92,length*.45));
  e*=.22+.78*exp(-sq((u-.52)/.30));e*=clamp(.86+4.8*motion(r.noise()),.58,1.13);
  y=top(y)*e;double p=pan*(1-1.25*smooth(u));
  raw[i]={float(y*sqrt(1-.82*p)),float(y*sqrt(1+.82*p))};
  maximum=std::max(maximum,std::max(double(std::abs(raw[i].l)),double(std::abs(raw[i].r))));
 }
 double level=peak/std::max(maximum,1e-20);int first=frames(at*scale);
 for(int j=0;j<int(raw.size())&&first+j<int(out.size());j++)
  if(first+j>=0)out[first+j].add(raw[j].l*level,raw[j].r*level);
}

inline Track lastEye(double scale,const std::string&stem){
 const int count=frames(INSERT_LENGTH*scale);Track bow(count),send(count),water(count);
 bool useBow=stem.empty()||stem=="bow"||stem=="music";
 bool useWater=stem.empty()||stem=="water"||stem=="effects";
 if(useBow){
  BowedString string(0x1500e1e);
  Low shadow(4700.);
  const double at=.72,length=6.55,velocity=.14,level=.065*pow(velocity,.90);
  const double pan=-.10,L=sqrt(1-.82*pan),R=sqrt(1+.82*pan);
  int first=frames(at*scale),n=frames(length*scale);
  for(int j=0;j<n&&first+j<count;j++){
   double t=j*DT/scale,local=at+t;
   double e=window(t,length,.91,2.00)*(.63+.37*sin(PI*t/length));
   // One bow losing purchase, not an accented note for every visible reflex.
   e*=1.-.21*rise(4.03,4.48,local)*(1.-rise(5.02,5.34,local));
   e*=1.-.33*rise(5.38,6.82,local);
   double y=string.tick(pitch(43),e,velocity)*level;
   double z=shadow(y),l=L*y,r=R*z;
   bow[first+j].add(l,r);send[first+j].add(.36*l,.36*r);
  }
  room(bow,send,2.70,.63);
 }
 if(useWater){
  eyeWater(water,.10,3.80,.00120,-.08,.78,0x150e1001,scale);
  eyeWater(water,7.38,2.62,.00102,.06,.71,0x150e1002,scale);
 }
 Low bowL(12.),bowR(12.),waterL(14.),waterR(14.);
 const double print=gain(15.5);
 for(int i=0;i<count;i++){
  double t=i*DT/scale;
  double l=bow[i].l-bowL(bow[i].l),r=bow[i].r-bowR(bow[i].r);
  // The last visible contraction at 7.84 does not receive an accent. The
  // instrumental room has gone by then; the water carries the final slip.
  double release=1.-rise(6.70,7.84,t);
  l*=release;r*=release;
  l+=water[i].l-waterL(water[i].l);r+=water[i].r-waterR(water[i].r);
  double edge=smooth(t/.030)*smooth((INSERT_LENGTH-t)/.090);
  bow[i]={float(l*print*edge),float(r*print*edge)};
 }
 return bow;
}
