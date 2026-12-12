#pragma once
// The second traveller comes out from below the Gate lens on the last
// rev. Carry that same body through the step up to the long crane move.
namespace choice {
inline pond::procession::Part approach(){
 using namespace pond::procession;
 Part p=littleOne();
 for(int j=p.count-1;j>=0;j--)p.action[j+3]=p.action[j];
 p.action[0]={71.774f,.395f,V(.622f,0,.258f),0};
 p.action[1]={72.488f,.372f,V(.517f,0,.492f),0};
 p.action[2]={73.204f,.376f,V(.603f,0,.472f),0};
 p.count+=3;
 for(int j=0;j<3;j++)p.initial-=p.action[j].delta;
 return p;
}
// Give the procession a leading edge in the left lane. The same paths
// are held back on all three lenses, including the cast shadows, foot
// contacts, riders and water displaced at each touchdown.
inline bool inCohort(const pond::procession::Part& p,int id){
 if(id==1)return true;
 V at=p.initial;
 float front=6.695f-.746f*std::max(0.f,at.x+1.1f)-.44f*std::max(0.f,-at.x-3.4f);
 return at.z>front+.125f*sinf(at.x*4.98f)+.16f*(rnd(p.seed+553)-.5f);
}
// After the first two leaps the first animal waits at the other edge
// of Red's shadow. It makes for the rail as White is drawing level.
inline pond::procession::Part departure(){
 using namespace pond::procession;
 Part p;p.initial=pond::hero(69);p.bearing=-.045f;p.value=1;p.seed=239551;p.count=7;
 p.action[0]={69.87f,.353f,V(.503f,0,.186f),0};
 p.action[1]={71.06f,.383f,V(.547f,0,.165f),0};
 p.action[2]={72.47f,.337f,V(.419f,0,.127f),0};
 p.action[3]={75.79f,.373f,V(.567f,0,.072f),0};
 p.action[4]={77.86f,.294f,V(.320f,0,.008f),0};
 p.action[5]={79.17f,.382f,V(.508f,0,.061f),0};
 p.action[6]={81.28f,.37f,V(.363f,0,.035f),0};
 return p;
}
inline constexpr int lastTraveller=258;
// One performer from the original migration has a natural pause in the
// foreground. Give it the same full-resolution treatment as the first two.
inline pond::Life playing(const pond::procession::Part& path,int id,float t){
 using namespace pond;
 auto a=procession::animate(path,id,t);
 if(id==lastTraveller&&t>89.01f){
  a.rightBlink=pond::blink(t-90.473f,.94f);
  a.leftBlink=pond::blink(t-90.497f,.92f);
  a.pitch+=.026f*pond::bell(90.15f,90.40f,90.56f,90.84f,t);
  a.lift+=.73f*pond::bell(90.06f,90.32f,90.59f,90.92f,t);
  a.basis();
 }
 return a;
}
}
