#pragma once
#include "wetbeats.hpp"
namespace choice {
// Keep the road trajectory, the reflection and both shutter states on
// the same performance. The three leaps are seen from opposite sides.
inline pond::Life rehearse(int shot,float t){
 using namespace pond;
 Life a=shot==PIN?visitor(t):score(t);
 if(shot==PIN){
  a.solo=1;
  a.bound=(t-firstLanding+firstDuration)/firstDuration;
  if(a.bound>.84f)a.landingOffset=V(.473f,0,.031f)*(1-hopCoord(a.bound));
  // Tuck under the light, then pick up the landing place. The near eye
  // narrows just ahead of the wrists. Keep the far lid out of phase.
  float gaze=bell(.34f,.57f,.88f,1.11f,a.bound);
  a.eyeLift=-.084f*gaze;
  a.turn+=.079f*gaze;
  a.pitch-=.044f*bell(.38f,.64f,.81f,1.08f,a.bound);
  a.leftBlink+=.21f*bell(.72f,.92f,1.04f,1.18f,a.bound);
  a.rightBlink+=.13f*bell(.78f,.97f,1.07f,1.21f,a.bound);
 }else if(shot==SHELTER){
  float now=t+4;
  float start=wetbeats::amber[0],answer=wetbeats::amber[1];
  float startle=bell(start+.043f,start+.119f,start+.168f,start+.46f,now);
  float look=bell(answer+.094f,answer+.38f,64.19f,64.81f,now);
  float fill=bell(wetbeats::throatFill,wetbeats::catchInThroat,wetbeats::croak,65.72f,now);
  float expel=bell(wetbeats::croak,65.544f,65.59f,wetbeats::release,now);
  // The toad checks its breath at the first wink of amber. On the
  // second wink it raises itself on the planted palms and looks up.
  a.breathe*=1-.68f*startle;
  a.eyeLift=.10f*look+.055f*fill;
  a.turn-=.10f*look;
  a.pitch+=-.052f*startle+.089f*look+.058f*fill-.019f*expel;
  a.bank+=.022f*look;
  a.lift+=-2.45f*startle+2.20f*look+1.58f*fill-.85f*expel;
  a.call+=.198f*fill+.139f*expel;
  a.rightBlink+=.20f*startle;
  a.leftBlink+=.13f*startle;
 }else if(shot==JUMP){
  bool second=t>66.5f;
  auto j=leaps[second?1:0];
  a.solo=second?3:2;
  a.bound=(t-j.a)/(j.b-j.a);
  // Follow White's retreat, then recover the line of the crossing.
  float look=bell(65.83f,66.22f,66.53f,66.98f,t);
  float transfer=bell(66.61f,66.86f,66.94f,67.20f,t);
  float thrust=bell(.035f,.20f,.33f,.63f,a.bound);
  a.yaw+=.153f*look;
  a.pitch+=.12f*look-.036f*transfer+(second?-.067f:.042f)*thrust;
  a.bank+=.044f*transfer-.031f*look;
  a.lift+=2.84f*look-1.92f*transfer;
  a.turn+=.153f*bell(65.72f,65.91f,66.47f,66.82f,t);
  a.eyeLift=.084f*look;
  a.leftBlink+=.71f*pond::blink(t-66.705f,1.82f);
  a.rightBlink+=.78f*pond::blink(t-66.665f,1.90f);
 }
 a.basis();
 return a;
}
}
