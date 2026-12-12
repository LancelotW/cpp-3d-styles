#pragma once
#include "pass.hpp"
#include "pond/pond.hpp"
namespace director {
struct Cut {const char* shot;float at,end;};
constexpr Cut cuts[]={
 {"pursuit",0,6},{"bridges",6,11},{"rubber",11,14},{"pines",14,20},{"boxing",20,25},{"breath",25,28},
 {"bend",28,35},{"slit",35,39},{"door",39,42},{"inches",42,44},{"outside",44,50},{"scarlet",50,53},
 {"skid",53,58},{"visitor",58,63},{"jump",63,70},{"again",70,74},{"pilgrims",74,82},{"goodnight",82,92}};
struct Lens: Camera {float aperture=.012f,shutter=1,exposure=1,halation=1;};
inline float interpolate(float a,float b,float s){return mix(a,b,smooth(0,1,s));}
inline Lens compose(int i,float t,int width,int height){
 Lens c;c.w=width;c.h=height;
 float u=(t-cuts[i].at)/(cuts[i].end-cuts[i].at);
 Car w=drive(t,0),r=drive(t,1); V W=w.point(0,.61f),R=r.point(0,.61f),mid=(W+R)*.5f;
 V p,look,focus;float lens=.8f,roll=0,chatter=0;
 switch(i){
  case 0:{ // Cat chase. A trailing arm just outboard of the right exhaust.
   float x=2.46f+.124f*sinf(u*3.4f)+.17f*sinf(u*8.5f),y=.635f+.147f*cosf(u*4.7f),z=-4.47f+.373f*sinf(u*5.9f);
   p=r.point(x,y,z);
   V nearside=r.point(.17f,.65f,-1.56f),leader=w.point(0,.69f,.1f);
   look=p+mix(norm(nearside-p),norm(leader-p),.355f+.033f*sinf(t*2.1f))*4;
   focus=r.point(.24f,.67f,-1.31f);
   lens=.826f-.062f*sinf(u*5.7f);chatter=.75f;roll=-.018f+road(r.station).curve*.69f;
   c.aperture=.0068f;c.shutter=.93f;break;
  }
  case 1:{ // Far viaduct. Keep the valley in register with the car lights.
   Road q=road(route::white(8.54f));p=q.point(96-u*11,65-3*u,48+8*u);
   look=mix(q.point(0,6),mid,.26f);focus=mid;lens=.775f+.042f*u;c.exposure=1.19f;break;
  }
  case 2:{
   p=w.point(1.385f+.09f*cosf(u*3.8f),.338f+.056f*cosf(u*4.23f),-.442f-.099f*u);
   V axle=w.point(.815f,.302f,-1.20f);
   look=p+mix(norm(axle-p),norm(R-p),.55f)*2;
   focus=axle;lens=.788f;roll=-.046f;chatter=.41f;c.aperture=.003f;c.shutter=.78f;
   float j=t-13.10f;
   if(j>0&&j<.6f){p.y+=.015f*sinf(j*115)*expf(-j*3.5f);look.y+=.035f*sinf(j*114+1)*expf(-j*4);}
   break;
  }
  case 3:{
   p=track(route::white(17.68f),3.66f,1.11f);float nearest=smooth(1.92f,.19f,std::abs(t-17.88f));
   look=p+mix(norm(W-p),norm(R-p),mix(.29f,.68f,smooth(17.34f,18.43f,t)))*10;
   focus=mix(W,R,smooth(17.81f,17.92f,t));
   float dw=len(W-p),dr=len(R-p),fade=smooth(17.78f,17.93f,t);
   float d=mix(dw,dr,fade);lens=.425f+2.84f*tanhf(d*.0129f);
   roll=.018f*sinf((t-17.95f)*4)*nearest;chatter=.17f+nearest*.76f;
   c.aperture=.019f;c.shutter=.89f-.29f*nearest;break;
  }
  case 4:{
   float a=smooth(20,22.57f,t),b=smooth(23.05f,25,t);
   p=track(w.station+7.24f+.42f*b,-2.18f+.44f*a-.64f*b,.61f+.192f*cosf(u*4));
   look=mix(w.point(-.06f,.68f,-.15f),r.point(.25f,.59f,.2f),.28f+.155f*a-.17f*b);
   look=mix(look,p+mix(norm(W-p),norm(R-p),.34f+.107f*a-.12f*b)*7,.68f);
   focus=w.point(0,.6f,1.1f);lens=1.06f+.118f*b-.076f*a;roll=.018f*sinf(u*5.1f);chatter=.69f;
   c.aperture=.011f;break;
  }
  case 5:{
   float tilt=smooth(25.46f,26.73f,t);
   p=w.point(-1.07f+.151f*tilt,.394f-.261f*tilt,-2.912f+.139f*tilt);
   look=w.point(-.492f,.535f-.238f*tilt,-2.125f);focus=w.point(-.55f,.58f-.37f*tilt,-2.16f);
   lens=.825f-.067f*tilt;roll=.038f;chatter=.34f;c.nearZ=.011f;c.aperture=.0052f;c.shutter=.91f;c.exposure=.76f;
   break;
  }
  case 6:{
   float k=smooth(.036f,.63f,u),l=smooth(.72f,1.12f,u);
   p=V(-292.f-20.f*k,78.4f-k*28.2f+3*l,-449.7f+8.3f*u);
   V carCenter=mix(W,R,.41f);
   look=mix(V(-334,27,-451),carCenter,.264f+.723f*k-.12f*l);
   focus=mid;lens=.514f+1.064f*k-.229f*l;
   roll=.006f*sinf(u*5);chatter=.18f;c.aperture=.028f;break;
  }
  case 7:{
   p=r.point(.065f,.944f,.804f);
   look=mix(r.point(0,.60f,7.1f),w.point(0,.57f,0),.52f);focus=w.point(0,.65f,-2.1f);
   lens=.623f+.107f*u;chatter=.74f;roll=r.roll*.61f;c.aperture=.006f;
   for(float a:{37.40f,37.66f})if(t>a){
    float j=t-a,move=.014f*expf(-j*14)*sinf(j*81+.27f);
    p.y+=move;
    // First cue is the other car's joint. Only the second throws this lens.
    look.y+=a<37.5f?move:.154f*expf(-j*14)*sinf(j*81);
   }
   break;
  }
  case 8:{
   p=w.point(-.49f+.223f*u,1.716f+.041f*cosf(u*3.1f),-1.34f+1.94f*u);
   look=mix(r.point(-.204f,.88f,.48f),w.point(.79f,1.04f,-.56f+.6f*u),.087f);
   focus=r.point(-.8f,1.04f,.28f);lens=.751f-.029f*u;roll=.025f;chatter=.6f;c.aperture=.006f;c.shutter=.71f;break;
  }
  case 9:{
   float s0=(w.station+r.station)*.5f;
   p=track(s0-1.95f+1.58f*u,(w.x+r.x)*.5f-.012f,.444f-.153f*u);
   look=track(s0+.16f+u,(w.x+r.x)*.5f+.056f*sinf(4.35f*u),.29f-.138f*u);
   focus=p+norm(look-p)*.75f;lens=.455f+.075f*u;roll=-.024f+.034f*u;chatter=.43f;c.aperture=.0036f;c.nearZ=.008f;
   break;
  }
  case 10:{
   Road q=road(route::white(47.19f));p=q.point(-43.8f,11.4f,13.f);
   look=mix(mid,track((w.station+r.station)*.5f+1.7f,.2f,.45f),.46f);focus=mid;
   lens=std::clamp(len(mid-p)*.082f,2.04f,6.21f);roll=-.009f;chatter=.11f;
   c.aperture=.055f;c.shutter=.88f;break;
  }
  case 11:case 15:{
   bool parked=i==15;float q=parked?1:smooth(0,1,u);
   p=r.point(1.19f+.5f*(1-q),.259f+.25f*(1-q),-3.49f-1.11f*(1-q));
   look=r.point(.306f+.094f*q,.461f,-2.06f);focus=r.point(.5f,.47f,-2.14f);
   lens=.585f+.072f*q;chatter=parked?.055f:.59f;roll=.026f;
   c.aperture=.006f;c.shutter=.79f;c.exposure=parked?1.08f:1.f;
   if(parked)for(float event:{70.75f,71.9f}){float j=t-event;if(j>=0)p.y+=.006f*sinf(j*68)*expf(-j*4.9f);}
   break;
  }
  case 12:{
   float q=smooth(53.6f,57.29f,t);
   p=track(r.station+7.32f-.81f*q,-3.12f+.73f*q,.742f-.171f*q);
   look=p+mix(norm(r.point(.08f,.645f,.2f)-p),norm(w.point(.12f,.68f,.28f)-p),.356f+.086f*q)*6;
   focus=r.point(-.49f,.67f,1.19f);lens=.993f+.048f*q;roll=-.027f*(1-q);
   chatter=.71f*(1-q)+.06f;c.aperture=.011f;c.shutter=.86f;break;
  }
  case 13:{
   p=V(1.013f,.024f,2.706f);look=V(.949f,.058f,2.46f);
   focus=pond::focus(t);lens=.555f;c.aperture=.0082f;c.nearZ=.004f;c.exposure=1.15f;c.shutter=.82f;break;
  }
  case 14:{
   float a=smooth(64.64f,65.99f,t),b=smooth(66.67f,68.23f,t),pull=smooth(63.33f,65.12f,t);
   V h=pond::hero(t);p=V(.663f+.654f*a+.537f*b,.017f+.038f*pull+.016f*b,2.879f+.245f*pull+.083f*a+.016f*b);
   look=V(.951f+.543f*a+.565f*b,.079f+.041f*pull+.002f*b,2.463f);
   focus=h+V(.043f,.04f,.013f);lens=.895f-.16f*pull-.035f*b;
   c.aperture=.006f;c.nearZ=.004f;c.exposure=1.12f;c.shutter=.34f;break;
  }
  case 16:{
   // Stand up with the little traveller, then crane back over the entire crossing.
   float e=smooth(.04f,1.f,u),a=powf(e,1.54f),b=smooth(.12f,.98f,u);
   V frog=pond::second(t);
   // The boom operator anticipates the first little bound. A direct
   // lock to the wrist here would yank the lens sideways on touchdown.
   float follow=.064f*smooth(74.97f,75.31f,t)*smooth(75.89f,75.33f,t);
   p=V(-1.516f+5.64f*a,.079f+6.44f*powf(e,1.42f),6.565f+15.17f*a);
   look=mix(V(-1.34f+follow,.057f,6.25f),V(.07f,.14f,7.19f),b);
   float bias=.565f*smooth(.045f,.24f,u)*smooth(.725f,.392f,u);
   look=p+mix(norm(look-p),norm(mid-p),bias)*len(look-p);
   frog.y+=4.72f*std::max(0.f,(t-75.13f)*(75.42f-t));
   focus=mix(frog+V(0,.05f,0),look,smooth(0,.55f,u));lens=.802f+.128f*a-.138f*smooth(.09f,.21f,u)*smooth(.5f,.31f,u);
   c.aperture=.0078f+.007f*a;c.nearZ=.004f;c.exposure=1.14f;c.shutter=.288f+.562f*smooth(.22f,.45f,u);break;
  }
  case 17:{
   p=V(-2.325f,.307f,13.08f);look=V(.03f,.627f,.83f);focus=V(.25f,.66f,1.88f);
   lens=1.938f+.054f*smooth(.04f,.71f,u);c.aperture=.0076f;c.shutter=.575f;c.exposure=1.03f+.26f*smooth(86.43f,90.16f,t);break;
  }
 }
 V dir=norm(look-p),right=norm(cross(V(0,1,0),dir)),up=cross(dir,right);
 float tremor=chatter*.00141f;
 float knock=0;for(float at:{2.47f,23.70f,25.83f,26.82f,52.33f,56.82f,57.58f})if(t>at)knock+=expf(-8*(t-at))*sinf((t-at)*34.f);
 float dx=tremor*(sinf(17*t)+.43f*sinf(54.3f*t)+.2f*sinf(131*t));
 float dy=tremor*(.86f*sinf(21.7f*t+1)+.61f*sinf(47.86f*t)+.19f*sinf(106.4f*t)+knock*5.3f);
 roll+=tremor*(1.7f*sinf(13.77f*t)+.8f*sinf(37.2f*t));
 c.p=p;c.f=norm(dir+right*dx+up*dy);c.r=norm(cross(up*cosf(roll)-right*sinf(roll),c.f));c.u=cross(c.f,c.r);
 c.focal=width*lens;c.focus=std::max(.05f,dot(focus-p,c.f));
 return c;
}
inline int shotId(const std::string& name){for(int i=0;i<(int)std::size(cuts);i++)if(name==cuts[i].shot)return i;return -1;}
inline Car runningBody(float time,int id){
 Car c=drive(time,id);
 auto spring=[](float d,float w,float decay){return d<=0||d>.7f?0.f:expf(-decay*d)*sinf(w*d);};
 // Front and rear axles load a fraction of a second apart. The body is
 // sprung independently of the tyres, which remain on the road plane.
 float dt=time-(id?37.66f:37.40f);
 c.pitch+=.0091f*spring(dt,52,11)-.0074f*spring(dt-.082f,52,11);
 if(!id&&time>12.92f&&time<13.66f){
  float j=time-13.10f;
  for(int i=-2;i<=2;i++){
   float at=j-.0251f*i;
   c.pitch+=.0025f*(spring(at+.0762f,74,21)-spring(at,74,21));
   c.roll+=.00062f*spring(at,84,16);
  }
 }
 return c;
}
inline Lens block(Scene& s,int index,float frame,float total){
 const Cut& cut=cuts[index];s.shot=cut.shot;s.u=frame/total;s.t=(cut.end-cut.at)*s.u;s.time=cut.at+s.t;
 Lens lens=compose(index,s.time,s.w,s.h);s.cam=lens;s.prevCam=compose(index,s.time-1/48.f,s.w,s.h);
 for(int i=0;i<2;i++){s.car[i]=runningBody(s.time,i);s.prevCar[i]=runningBody(s.time-1/48.f,i);}return lens;
}
}
