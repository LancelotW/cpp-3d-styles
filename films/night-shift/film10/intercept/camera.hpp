#pragma once
#include "clock.hpp"
// Director and wildlife are the original lenses and rigging. The new cast
// uses the same metres, but reconstructs every past tyre and shutter sample
// from the intervention rather than the first cut's parallel stop.
#define drive(...) act(__VA_ARGS__)
#include "../pass/director.hpp"
#undef drive
#include "crossing.hpp"
namespace choice {
using Lens=director::Lens;
inline V coach(const Car& c,V a){
 float sp=sinf(c.pitch),cp=cosf(c.pitch),sr=sinf(c.roll),cr=cosf(c.roll);
 float y=cp*a.y+sp*a.z;
 return c.point(cr*a.x-sr*y,sr*a.x+cr*y,cp*a.z-sp*a.y);
}
inline V wing(const Car& c){return coach(c,V(.926f,.846f,.490f));}
inline constexpr float firstLanding=51.93328f,firstDuration=.337f;
inline pond::Life visitor(float t){
 pond::Life a=pond::score(t);
 if(t<52.48f){
  float dt=t-(firstLanding-firstDuration),k=pond::hopCoord(dt/firstDuration);
  a.p+=V(-.473f*(1-k),4.725f*std::max(0.f,dt*(firstDuration-dt)),-.031f*(1-k));
  a.yaw-=.454f*(1-smooth(firstLanding-.031f,firstLanding+.395f,t));
  pond::leapState(a,dt,firstDuration);
  a.leftBlink+=.48f*pond::blink(t-firstLanding-.043f,2.67f);
  a.rightBlink+=.45f*pond::blink(t-firstLanding-.047f,2.81f);
  a.lift=.50f*(a.breathe-.5f)+3.4f*a.drive-8.5f*a.squat-6.2f*a.thump;
  a.p.x+=.006f*a.thump-.008f*a.squat;
  if(dt>=-.04f&&dt<.127f){a.takeoff=V(.427f,0,2.429f);a.push=dt;a.duration=firstDuration;}
  a.basis();
 }
 return a;
}
inline Lens aim(V p,V look,V target,int w,int h,float lens,float roll=0,float chatter=0,float t=0){
 Lens c;c.w=w;c.h=h;c.p=p;c.focal=w*lens;
 V d=norm(look-p),right=norm(cross(V(0,1,0),d)),up=cross(d,right);
 float x=.00139f*chatter*(sinf(17*t)+.46f*sinf(54.3f*t)+.21f*sinf(131*t));
 float y=.00134f*chatter*(.86f*sinf(21.7f*t+1)+.63f*sinf(47.86f*t)+.19f*sinf(106.4f*t));
 roll+=.00138f*chatter*(1.7f*sinf(13.77f*t)+.8f*sinf(37.2f*t));
 c.f=norm(d+right*x+up*y);c.r=norm(cross(up*cosf(roll)-right*sinf(roll),c.f));c.u=cross(c.f,c.r);
 c.focus=std::max(.038f,dot(target-p,c.f));return c;
}
inline Lens mirrorAt(float t,int w,int h){
 Car r=act(t,1);V p=wing(r)+r.r*.026f;
 V q=p-r.f*5.f+r.r*1.36f-r.u*.143f;
 Lens l=aim(p,q,q,w,h,1.659f,-.011f);
 l.nearZ=.057f;l.aperture=.0013f;l.shutter=.35f;return l;
}
inline Lens compose(int i,float screen,int w,int h){
 float t=roadTime(i,screen),u=fraction(i,screen);
 Car W=act(t,0),R=act(t,1);
 V w0=W.point(0,.62f,0),r0=R.point(0,.62f,0),pair=(w0+r0)*.5f;
 V p,look,target;
 float f=1,roll=0,vib=0,ap=.010f,sec=.87f,ev=1,front=.019f;
 switch(i){
 case PRIZE:{
  // Make the two silhouettes overlap before looking along the clean lane.
  p=R.point(-2.24f+.98f*u,1.175f-.254f*u,4.878f-.303f*u);
  look=R.point(-.062f-.083f*u,.58f-.039f*u,-.377f+.264f*u);
  target=R.point(-.54f,.63f,1.29f);f=.843f+.054f*u;ap=.0065f;vib=.62f;
  roll=-.021f+.029f*u;break;
 }
 case DISCOVER:{
  auto a=visitor(t);V mark=a.p+V(.11f,.044f,0);
  V eye=R.point(.266f,1.037f,.753f);
  float push=velvet((u-.262f)/.634f);
  float zoom=expf(-4.311f*push);
  p=mix(mark,eye,zoom);p.y+=.052f*push;
  V laneAim=R.point(.103f,.368f,8.72f);
  look=p+mix(norm(laneAim-eye),norm(mark-p),smooth(.047f,.69f,u))*10.f;
  target=p+norm(look-p)*mix(7.46f,len(mark-p),smooth(.191f,.517f,u));
  f=.674f+.103f*u+.422f*push;ap=.0074f-.003f*push;sec=.64f;vib=.62f*(1-push);roll=-.008f-.019f*push;
  break;
 }
 case PIN:{
  auto a=visitor(t);float slide=smooth(-.076f,.855f,u),air=sinf(PI*sat(u/.781f));
  p=V(.657f+.465f*slide,.056f-.011f*u,1.894f+.181f*slide);
  look=V(.477f+.408f*slide,.063f+.089f*air,2.439f+.020f*slide);
  target=a.world(pond::eyeSocket(-1)+V(3,0,-5.5f));
  f=.917f+.091f*u;ap=.0041f;front=.0035f;sec=.511f;ev=1.22f;break;
 }
 case WARN:{
  float flare=smooth(.071f,.33f,u);
  p=R.point(.97f+.387f*u,.467f-.141f*flare,-3.679f-.224f*u);
  look=R.point(.153f+.093f*u,.552f-.054f*flare,-2.014f);target=R.point(.52f,.637f,-2.113f);
  f=.754f;ap=.0071f;vib=.61f+.27f*flare;roll=.022f+.037f*u;sec=.822f;break;
 }
 case BLIND:{
  p=coach(W,V(.228f,1.049f,.201f));
  look=p+mix(norm(R.point(.35f,.56f,-1.45f)-p),norm(W.point(.18f,.56f,8.8f)-p),.40f+.465f*smooth(.01f,.92f,u))*5;
  target=R.point(.524f,.64f,-2.094f);
  f=.832f+.048f*u;roll=.014f-.029f*u;ap=.0066f;vib=.91f;sec=.91f;ev=.91f;break;
 }
 case GLASS:{
  auto mirror=wing(R);
  p=coach(R,{.701f+.034f*u,.959f-.024f*u,-.089f+.071f*u});
  look=mirror+R.r*(-.016f+.02f*u)+R.u*(.003f-.004f*u);
  target=mirror;f=1.94f-.093f*u;roll=.009f-.028f*u;ap=.0072f;
  sec=.74f;vib=.36f;front=.015f;ev=1.02f;break;
 }
 case TARGET:{
  // This lens sits on the white car's left tyre track. The animal and
  // that tyre meet at x=.900 exactly, with Red looking in from the right.
  p=V(.864f,.070f,7.78f-.35f*u);
  look=V(.788f,.054f,2.465f);target=V(.92f,.055f,2.46f);
  f=6.95f+.61f*u;front=.011f;ap=.0014f;vib=.016f;sec=.78f;ev=1.132f;break;
 }
 case BARRAGE:{
  float v=smooth(-.24f,1.17f,u),k=(R.station+W.station)*.5f;
  p=track(k-1.262f+.553f*v,6.788f-1.457f*v,8.883f-.664f*v);
  look=track(k-.11f+.186f*v,mix(W.x,R.x,.59f),.454f);
  target=pair;f=.631f+.041f*u;roll=.127f+.066f*v;vib=.28f;sec=.823f;ap=.0105f;ev=1.069f;break;
 }
 case DOORWAY:{
  float a=smooth(-.11f,1.16f,u);
  p=W.point(.255f+.066f*u,.946f-.037f*a,.877f);
  look=p+mix(norm(W.point(.102f,.621f,6.1f)-p),norm(R.point(.70f,.669f,.247f)-p),.748f)*3;
  target=R.point(.84f,.685f,.23f);f=.649f+.168f*u;ap=.0052f;vib=.96f-.39f*u;
  roll=.018f-.052f*u;sec=.854f;ev=.91f;break;
 }
 case BROADSIDE:{
  float v=smooth(-.08f,1.12f,u);
  p=V(-4.009f+.152f*v,.684f-.279f*v,-1.48f+.661f*v);
  look=mix(R.point(.21f,.595f,-.382f),W.point(-.476f,.53f,.719f),.52f);
  target=R.point(.577f,.513f,-1.106f);f=.708f+.095f*u;vib=.344f*(1-v)+.052f;roll=-.016f+.017f*v;ap=.008f;break;
 }
 case SPACE:{
  // See daylight all the way through the slot. Stay outside the glass.
  p=R.point(1.055f-.023f*u,.406f-.069f*u,-3.462f+.252f*u);
  look=R.point(1.146f,.441f-.051f*u,-.089f);
  target=R.point(1.141f,.414f,-.503f);
  f=1.991f+.135f*u;ap=.0113f;vib=.026f;sec=.82f;ev=1.12f;break;
 }
 case SHELTER:{
  // The first two ticks are seen down the length of the sill. Round
  // the shoulder of the animal and end with its breathing reflected.
  float v=velvet((u-.315f)/.586f),a=-1.067f+1.496f*v;
  float d=.618f-.348f*v;
  p=V(.9f+d*sinf(a),.026f-.002f*v,2.46f+d*cosf(a));
  look=V(1.016f-.067f*v,.092f-.034f*v,2.516f-.056f*v);
  target=pond::focus(t);f=.917f-.362f*v;ap=.0036f+.0046f*v;front=.004f;ev=1.166f;sec=.682f;break;
 }
 case REVERSE:{
  float v=smooth(.03f,1.037f,u);
  p=V(-4.134f+.16f*v,3.811f+1.264f*v,5.55f+1.032f*v);
  float a=smooth(.035f,.92f,u),b=smooth(.38f,1.093f,u);
  look=V(1.419f+.133f*a-.98f*b,.623f-.087f*v,-.167f-2.608f*a-.133f*b);
  target=pair;f=.88f-.18f*v;ap=.011f;roll=.010f*v;ev=1.065f;break;
 }
 case JUMP:{
  return director::compose(14,t,w,h);
 }
 case GATE:{
  float v=smooth(.032f,.935f,u);
  p=V(-3.732f+1.491f*v,.576f-.131f*v,5.89f+1.601f*v);
  look=V(-1.702f+1.109f*v,.535f-.025f*v,-1.261f+1.187f*v);
  float stop=.685f*smooth(71.612f,72.245f,t)+.315f*smooth(72.15f,73.41f,t);
  float see=smooth(71.411f,71.979f,t);
  look.y-=.614f*stop+.037f*smooth(72.823f,73.406f,t);
  target=W.point(.034f,.591f,1.28f);f=1.11f-.334f*v;
  ap=.0127f-.0087f*see;sec=.87f-.583f*see;ev=1.041f;roll=-.009f*(1-v);break;
 }
 case PILGRIMS:{
  // Make room for the outstretched toes as the jib starts to lift.
  auto c=director::compose(16,t,w,h);
  float open=smooth(.046f,.202f,u)*smooth(.499f,.286f,u);
  c.focal*=1-.065f*open-.045f*smooth(.43f,1,u);
  return c;
 }
 case GOODNIGHT:{
  float ease=velvet((t-89.01f)/1.045f);
  float iris=velvet((t-89.147f)/.899f);
  p=V(4.246f,.228f,11.67f);
  look=V(.444f,.539f-.421f*ease,.792f);
  f=1.309f+.027f*smooth(.0f,.9f,u)+.016f*ease;
  float far=dot(V(.69f,.66f,1.47f)-p,norm(look-p));
  float near=1.674f-.055f*smooth(90.947f,91.463f,t);
  target=p+norm(look-p)/mix(1.f/far,1.f/near,iris);
  ap=.0067f+.0214f*iris;sec=.575f-.215f*ease;
  ev=1.078f+.102f*smooth(86.37f,90.12f,t);break;
 }
 default:break;
 }
 Lens c=aim(p,look,target,w,h,f,roll,vib,t);c.nearZ=front;c.aperture=ap;c.exposure=ev;c.shutter=sec;
 if(i<SHELTER)c.shutter*=std::min(1.f,factor(i));
 return c;
}
inline Lens lensAt(float screen,int w,int h){return compose(which(screen),screen,w,h);}
}
#include "calibrate.hpp"
namespace choice {
inline Lens block(Scene& s,int i,float screen,bool reflected){
 s.time=roadTime(i,screen);s.u=fraction(i,screen);s.t=s.time-cuts[i].road;
 s.shot=reflected?"skid":cuts[i].setup;
 auto now=reflected?mirrorAt(s.time,s.w,s.h):compose(i,screen,s.w,s.h);
 auto prev=reflected?mirrorAt(s.time-1.f/48.f,s.w,s.h):compose(i,screen-1.f/(48*factor(i)),s.w,s.h);
 if(!reflected){now=trial.tune(now,s.time);prev=trial.tune(prev,s.time-1.f/48.f);}
 s.cam=now;s.prevCam=prev;
 for(int j=0;j<2;j++){s.car[j]=act(s.time,j);s.prevCar[j]=act(s.time-1.f/48.f,j);}
 return now;
}
}
