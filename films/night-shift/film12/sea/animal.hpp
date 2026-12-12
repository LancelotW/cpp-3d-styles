#pragma once
#include "contact.hpp"
namespace tide {
using dog::Pose;using dog::Cue;using dog::Move;
inline double gaitAngle(double t,int w){
 return std::atan(Breaker(w,t).slope(runX(t)));
}
inline double tilt(double t){
 if(t<=jump1)return 0.;
 if(t<land1)return key(t,{{jump1,0},{1.47,-.189},{1.73,-.034},{2.369,.648},{2.581,.42},{land1,gaitAngle(land1,1)}});
 if(t<jump2)return gaitAngle(t,1);
 if(t<land2)return key(t,{{jump2,gaitAngle(jump2,1)},{5.47,-.141},{5.82,.419},{6.045,.581},{land2,gaitAngle(land2,2)}});
 if(t<launch)return gaitAngle(t,2);
 return key(t,{{launch,gaitAngle(launch,2)},{7.787,-.092},{8.26,.791},{8.81,1.132},{9.223,.88},
     {9.98,.488},{10.52,.158},{10.893,-.08},{11.275,.022},{11.80,-.365},{12.453,-.795},{13.,-.956}});
}
template<class T> inline void streamline(T&c,double u){if constexpr(requires{c.glide;})c.glide=u;}
inline Pose homeward(const Lens&v){
 double t=v.t;
 if(t>=19.84)return dog::pose(dog::match(4,t-20));
 Cue c=dog::match(4,t-20);
 c.x=v.x;c.y=v.y;c.g=v.g;c.angle=v.angle;c.phase=returnPhase(t);
 double still=smooth(19.36,19.84,t);
 double fret=bump(18.78,.43,t),appeal=bump(19.444,.235,t),quick=1.-smooth(17.37,18.13,t);
 c.pitch=(.066+.19*fret-.133*appeal-.065*quick)*(1.-still);
 c.gaze=(.24+.54*fret-.83*appeal-.63*quick)*(1.-still);
 c.ears=(-.612+.187*quick+.245*sin(9*t)+.738*appeal)*(1.-still);
 c.lift=(.053*quick-.158*fret+.065*appeal)*(1.-still);
 c.wag=.36+.23*quick+.296*appeal;
 if(t<17.26){c.move=Move::Trot;return dog::pose(c);}
 if(t<18.13){
  c.move=Move::Trot;Cue walk=c;walk.move=Move::Walk;
  return dog::blend(c,walk,smooth(17.26,18.13,t));
 }
 c.move=Move::Walk;
 if(t<19.36)return dog::pose(c);
 auto stop=dog::match(4,t-20);stop.x=v.x;stop.y=v.y;stop.g=v.g;
 return dog::blend(c,stop,still);
}
inline Pose animate(const Lens&v){
 double t=v.t;
 if(v.shore)return homeward(v);
 if(t<=.34)return dog::pose(dog::match(3,t));
 Cue c=dog::chase(66.+t);
 c.x=v.x;c.y=v.y;c.g=v.g;
 c.angle=tilt(t)+v.angle;
 double aim=smooth(.34,.72,t);
 P target=c.local(v.ball())-P{.61,-1.11};
 double focus=std::atan2(target.y,max(.001,target.x));
 c.gaze=std::clamp(1.38*focus,-.95,1.)*aim;
 c.pitch=std::clamp(.43*focus,-.42,.48)*aim;
 c.wet=.16*smooth(land1,land1+.15,t)+.23*smooth(land2,land2+.12,t)+.61*smooth(sink-.13,sink+.21,t);
 c.ears=.26*bump(.881,.19,t)+.17*bump(3.5,.20,t)-.36*bump(7.73,.29,t);
 if(t>=launch-.082){
  Cue jump=c;jump.move=Move::Leap;
  jump.u=.129+.324*smooth(launch-.062,8.446,t);
  jump.pitch=c.pitch*.49+.088;
  if(t<launch+.12)return dog::blend(c,jump,smooth(launch-.082,launch+.12,t));
  if(t<8.656)return dog::pose(jump);
  c.move=Move::Swim;
  c.phase=1.67*(t-sink)+.122+sin(3.89*t)*.035;
  c.mouth=.095+.45*bump(10.96,.32,t)+.62*smooth(11.96,12.56,t);
  c.tongue=0;
  c.ears=-.53+.16*sin(tau*c.phase);
  c.wag=.32;
  double drift=1.-.65*smooth(9.28,9.967,t)+.48*rise(10.37,10.715,10.928,11.37,t)+.316*smooth(11.93,12.447,t);
  streamline(c,drift);
  c.blink=.91*rise(8.699,8.79,8.96,9.15,t)+.94*bump(11.251,.068,t)+.76*smooth(12.18,12.47,t);
  c.carry=smooth(touch,grip,t);
  c.lookAt(mix(v.ball(),c.at({1.44,-1.18}),c.carry));c.gaze=0;c.pitch=-.02;
  if(t<9.244)return dog::blend(jump,c,smooth(8.656,9.244,t));
  return dog::pose(c);
 }
 for(auto span:{std::pair{jump1,land1},std::pair{jump2,land2}}){
  double a=span.first,b=span.second;
  if(t<a-.089||t>b+.072)continue;
  Cue leap=c;leap.move=Move::Leap;
  leap.u=.164+.798*ramp(a-.08,b+.036,t);
  leap.pitch*=.58;
  return dog::blend(c,leap,rise(a-.089,a+.10,b-.119,b+.072,t));
 }
 double duck=.55*bump(3.097,.138,t)+.34*bump(6.575,.177,t);
 if(duck>.002){c.move=Move::Duck;c.u=duck;}
 if(t>land1){
  int draw=t<jump2?1:2;
  auto proto=dog::pose(c);
  for(int i=0;i<4;i++){
   P pad=v.inv(proto.paw[i]);
   double surface=ground(draw,pad.x,t);
   double weight=1-smooth(.011,.29,-c.local(proto.paw[i]).y);
   P goal=v.map({pad.x,surface});
   c.pad[i]=(c.local(goal)-c.local(proto.paw[i]))*weight;
  }
 }
 return dog::pose(c);
}
inline Pose actor(const Lens&v){
 auto p=animate(v);
 return v.shore?ashore(v,p):runner(v,p);
}
inline void ruby(P p,double r,double t,bool soaked=false){
 // The signal colour belongs to one object only. A narrow shaving of
 // persimmon marks its rounded side without disturbing the sun at the cut.
 at(p,.071*sin(5*t),r);
 disk({0,0},1.039,0xb12a22);
 disk({-.004,-.004},1,dog::red);
 double w=smooth(.25,.785,t);
 if(soaked)w=1.;
 M(-.81,.54);B(-.102,1.1,.727,.628,.87,-.383);
 B(1.084,.269,.537,1.131,-.182,.96);Q(-.533,.935,-.81,.54);fill(0xc42020,.86*w);
 sweep({-.745,-.378},{-.7,-.732},{-.247,-.895},{.151,-.819},.115,0xff8a43,.82*w);
 if(soaked){sweep({-.789,-.31},{-.736,-.56},{-.52,-.727},{-.256,-.75},.082,0xffdb86,.93);disk({-.628,-.426},.061,white,.79);}
 restore();
}
inline P redCentre(const Lens&v,const Pose&p){
 // The snap happens inside the hollow of the surf. The viewer sees its
 // consequence a little later, low in the mirror of the beach.
 if(v.shore)return p.ball;
 return mix(v.ball(),p.ball,smooth(touch,grip,v.t));
}
inline void dogPaint(const Lens&v,const Pose&p){
 dog::paint(plate,p,dog::Style::Block);
 if(v.shore){ruby(p.ball,p.radius,v.t,true);dog::lip(plate,p,dog::Style::Block);}
}
} // tide
