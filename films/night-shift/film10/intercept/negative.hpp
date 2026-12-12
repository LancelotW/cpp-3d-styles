#pragma once
#include "choice.hpp"
#define drive(...) act(__VA_ARGS__)
#include "../pass/forest/forest.hpp"
#include "../pass/garage/garage.hpp"
#include "../pass/water/water.hpp"
#include "../pass/pond/pond.hpp"
#undef drive
#include "camera.hpp"
#include "scuff.hpp"
#include "grazing.hpp"
#define water tar
#include "../pass/light.hpp"
#undef water
namespace photography {
inline V guarded(const Scene& s,const Practical& rig,Film& f,Hit& h,const Fragment& a){
 V color=renderHit(s,rig,f,h,a);
 if(a.object==0&&h.p.x>4.289f&&h.p.z>-5.5f&&h.p.z<7.9f&&h.p.y<1.317f&&s.time>55){
  // Meter the sheet of wet galvanising in the headlights at arm's length.
  // Preserve both bends and the rivets under a very bright cross-light.
  float d=peak(color);
  float mixin=smooth(55,56.4f,s.time)*smooth(4.29f,4.45f,h.p.x)*smooth(7.9f,6.8f,h.p.z)*smooth(-5.5f,-4.f,h.p.z);
  color*=mix(1.f,.0058f+.9942f/(1.f+1.95f*d),mixin);
 }
 return color;
}
}
#define PASS_LIBRARY
#define renderHit guarded
#include "../pass/render.cpp"
#undef renderHit
#undef PASS_LIBRARY
#include "glass.hpp"
#include "viaduct.hpp"
#include "sidewash.hpp"
#include "drop.hpp"
namespace choice {
using namespace photography;
using Submit=void (*)(Scene&,const Tri&);
inline Submit spigot=nullptr;
}
#include "after.hpp"
#include "travellers.hpp"
#include "solo.hpp"
namespace choice {
inline int current=0;
inline void dress(Scene& s,const Tri& f){
 if(s.object==1&&current==BLIND&&f.m.tag==garage::WINDSCREEN)return;
 if(s.object==2&&current==GLASS){
  if(oldShell(s.car[1],f))return;
  if(f.m.tag==garage::SIDEGLASS&&s.car[1].local(f.a).x>.2f)return;
 }
 if(f.m.tag==garage::PARK){
  if(current==GOODNIGHT&&f.m.kind==K_LAMP&&s.object>=1&&s.object<=2){
   const Car& c=s.car[s.object-1];
   if(c.local(f.a).z>1.41f&&c.lights<1){
    Tri m=f;m.m.emit*=parking(c);spigot(s,m);return;
   }
  }
  if(s.object==2&&f.m.kind==K_LAMP&&f.m.emit.z<.09f&&s.time>58){
   Tri m=f;m.m.emit+=V(23.4f,5.773f,.136f)*blink(s.time);spigot(s,m);return;
  }
  if(s.object==1&&f.m.kind==K_GLASS&&s.time>62){
   Tri m=f;m.m.emit+=V(9.2f,8.8f,7.1f)*reverseLamp(s.time);spigot(s,m);return;
  }
 }
 spigot(s,f);
}
inline void lighting(Scene& s,int shot){
 auto &r=s.car[1],&w=s.car[0];
 if(float b=blink(s.time);b>0){
  garage::Coach g(s,r);
  s.object=2;
  for(int h:{-1,1}){
   V a=g.world(g.flank(h,1.839f,.424f,.019f));
   s.glow(a,V(6.9f,1.51f,.074f)*b,.043f);
   s.lamp(a+r.r*(h*.054f),V(1,.195f,.012f)*(2.67f*b),3.8f);
  }
  // A second bounce from the wet paint and road beneath the indicator.
  s.lamp(r.point(-1.086f,.263f,.44f),V(1,.226f,.011f)*(.776f*b),2.45f);
  s.object=0;
 }
 if(float rv=reverseLamp(s.time);rv>0){
  for(int h:{-1,1}){
   V p=coach(w,V(h*.29f,.633f,-2.15f));
   s.glow(p,V(1.5f,1.49f,1.21f)*rv,.043f);
   s.lamp(p-w.f*.08f,V(1.61f,1.45f,1.34f)*rv,3.76f);
  }
 }
 if(shot==PIN||shot==DISCOVER){
  // The passing end of the high beam picks out the moving body and leaf.
  float k=smooth(51.29f,51.633f,s.time);
  V p=V(-.24f+1.35f*smooth(51.31f,51.94f,s.time),.454f,1.422f);
  float lift=1+.364f*fast(s.time,51.21f,51.502f,51.623f,51.784f);
  s.lamp(p,V(3.22f,2.85f,2.273f)*(k*lift),1.901f);
  if(shot==DISCOVER&&s.time>51.39f){
   auto a=visitor(s.time);
   V hit=a.world(pond::eyeSocket(-1)+V(3,1.7f,-5.5f));
   float catchlight=fast(s.time,51.39f,51.501f,51.52f,51.59f);
   s.glow(hit,V(3.071f,2.221f,.925f)*catchlight,.00077f);
  }
 }
}
inline void details(Scene& s,int shot){
 bool solo=shot==PIN||shot==SHELTER||shot==JUMP;
 if(solo||shot==DISCOVER||shot==TARGET||shot==REVERSE||shot==BROADSIDE||shot==BARRAGE){
  using namespace pond;
  auto bodyAt=[&](float time){return solo?rehearse(shot,time):visitor(time);};
  auto a=bodyAt(s.time);s.object=3;
  if(s.visible(a.p,.254f)){
   auto q=bodyAt(s.time-1/48.f);
   occupants[0]=a;lastPose[0]=q;
   Life relaxed=score(58.4f);relaxed.breathe=.46f;relaxed.call=0;
   closePerformer(s,occupants[0],lastPose[0],relaxed,0);
   float k=pulse(.00f,.17f,a.p.y);
   s.contact(V(a.p.x,0,a.p.z),.056f+.036f*k,.043f+.025f*k,.90f-.73f*k);
  }
  maple::build(s);
  if(shot==SHELTER||shot==JUMP)rainSteps(s);
  if(shot==PIN){
   for(int j:{-1,1}){
    water::impact({.436f,0,2.427f+.049f*j},firstLanding-firstDuration+.006f*j,.72f);
    water::impact({.947f,0,2.460f+.048f*j},firstLanding-.008f*j,1.02f);
    water::impact({.853f,0,2.46f+.042f*j},firstLanding+.021f-.007f*j,.81f);
   }
  }
  s.object=0;
 }else if(shot>=GATE)crossing(s,shot);
 else pond::build(s);
}
inline V pointAt(const Scene& s,int x,int y,int k){
 return s.cam.p+(s.cam.f+s.cam.r*((x+.5f-.5f*s.w)/s.cam.focal)+s.cam.u*((.5f*s.h-y-.5f)/s.cam.focal))*s.depth[k];
}
inline void silver(Scene& s,Stage& stage,const Layer& image){
 for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.w;x++,k++){
  auto& a=stage.main.g[k];
  if(a.object!=2||a.m.kind!=K_CHROME||a.m.tag!=garage::BADGE||s.depth[k]>1.04f)continue;
  V q=pointAt(s,x,y,k);
  V p=garage::bodyLocal(s.car[1],s.car[1].local(q));
  if(p.x<.822f||p.x>1.04f||fabsf(p.z-.49f)>.041f||fabsf(p.y-.846f)>.067f)continue;
  s.image[k]=wingSilver(s,q,image);
 }
}
inline void expose(int i,int W,int H,float screen,Layer* side=nullptr,bool reflected=false){
 Timer timer;
 Scene s;s.outW=W;s.outH=H;
 float scale=W<1700||reflected?1:cuts[i].supersample;
 if(const char* q=std::getenv("PASS_SCALE"))scale=std::clamp(atof(q),1.,1.64);
 s.w=std::max(12,int(W*scale+.5f));s.h=std::max(8,int(H*scale+.5f));
 auto lens=block(s,i,screen,reflected);
 Stage stage;stage.prepare(s);
 if(i==PIN||i==TARGET||i==DISCOVER&&!reflected){
  stage.ground={};
  stage.mirror.init(s.cam,stage.mirror.w,stage.mirror.h,true,V(),V(0,1,0));
 }
 timer.report("allocate");
 forest::build(s);timer.report("forest");
 stage.shadows.prepare(s);
 lighting(s,i);
 current=reflected?-1:i;spigot=s.submit;s.submit=dress;
 garage::build(s);s.submit=spigot;
 if(i==GLASS&&!reflected)housing(s);
 timer.report("garage");
 water::build(s);scuff.prepare(s,i);
 if(i==DISCOVER)water::paving.mid=true;
 timer.report("road");
 s.extras=0;
 details(s,i);timer.report("close cast");
 if(stage.probes)for(int j=0;j<2;j++)stage.probe[j].develop(s,j);
 timer.report("probes");
 Practical lights(s);
 stage.reflections[0].size(stage.mirror.w,stage.mirror.h);
 if(stage.mirror.w>=64&&stage.mirror.h>=64&&!std::getenv("PASS_MIRROR_ALL")){
  for(int j=1;j<=Stage::tileBits;j++)stage.reflections[j].size(stage.mirror.w>>j,stage.mirror.h>>j);
  stage.across=(stage.mirror.w+Stage::tileSize-1)>>Stage::tileBits;
  stage.ready.resize(stage.across*((stage.mirror.h+Stage::tileSize-1)>>Stage::tileBits));
  stage.develop=developTile;stage.rig=&lights;
 }else{
  shade(s,lens,stage,stage.mirror,lights,stage.reflections[0].pixel);
  for(int j=1;j<6;j++)stage.reflections[j].shrink(stage.reflections[j-1]);
 }
 shade(s,lens,stage,stage.main,lights,s.image);
 if(side&&!reflected)silver(s,stage,*side);
 if(reflected){
  for(int k=0;k<s.w*s.h;k++){
   const auto& a=stage.main.g[k];if(a.object!=1||a.m.tag!=garage::BODY)continue;
   V& m=s.image[k];float red=std::max(0.f,m.x-.95f*m.y);
   m+=V(-.237f,.367f,.338f)*red;
  }
 }
 timer.report("lighting");
 stage.mirror=Film{};stage.shadows.spots.clear();
 for(auto& a:stage.reflections)a=Layer{};
 for(auto& q:stage.probe)q=Probe{};
 std::vector<float>().swap(stage.main.inv);
 if(i==GOODNIGHT)settleLights(s,stage);else weatherLights(s,stage);
 // Gate sees a leaping silhouette as well as the wheels. Expose the
 // ankle paths beyond the instantaneous outline on the same shutter.
 if(i==GATE)s.shot="jump";
 shutter(s,stage);
 if(i==GATE)s.shot=cuts[i].setup;
 water::weather(s);sweep(s,i);
 timer.report("shutter");
 if(reflected){
  side->w=s.w;side->h=s.h;side->pixel.swap(s.image);
  return;
 }
 if(i==BLIND)windscreen(s,stage,lens);
 if(i==SPACE)thread(s,stage,lens);
 finish(s,lens,stage);
 timer.report("optics");
 if(timer.trace)fprintf(stderr,"%s %7.3f screen %7.3f road | lens %.3f, %.3f, %.3f, focus %.3f, hf %.3f | R %.3f, %.3f | W %.3f, %.3f\n",cuts[i].id,screen,s.time,s.cam.p.x,s.cam.p.y,s.cam.p.z,s.cam.focus,s.cam.focal/s.w,s.car[1].x,s.car[1].station,s.car[0].x,s.car[0].station);
}
inline void record(int i,int w,int h,int sample,int total){
 Timer totalTimer;
 float screen=cuts[i].first/24.f+sample*duration(i)/total;
 if(i==GLASS){
  Layer side;
  expose(i,std::max(448,int(w*.772f)),std::max(240,int(w*.40f)),screen,&side,true);
  expose(i,w,h,screen,&side);
 }else expose(i,w,h,screen);
 if(totalTimer.trace)fprintf(stderr,"exposure %-10s %d %dx%d %.4f CPU s\n",cuts[i].id,sample,w,h,
    double(std::clock())/CLOCKS_PER_SEC-totalTimer.start);
}
}
