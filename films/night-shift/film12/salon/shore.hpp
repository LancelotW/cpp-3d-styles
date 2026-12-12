#pragma once
#include "pelagic.hpp"
#include "guanine.hpp"
#include "oak.hpp"
#include "spindrift.hpp"
#include "contour.hpp"
namespace brine {
struct Stranding {
 Lagoon pool;
 Spray liquid;
 Swim fish;
 School geometry;
 Exposure real,ghost;
 Penumbra shade,contact;
 V lamp=V(-.574f,-.846f,-.529f).unit();
 static void focus(Cues& c,int W,int H){
  auto& cam=c.cam;
  float t=c.t-102.f;
  if(t<2.f){
   float u=ss(-.41f,2.44f,t);
   cam.set(W,H,V(9.2f-25.3f*u,-8.6f-2.59f*u,-1.8f+4.1f*u),304.f-74.f*u,
    -14.9f+6.8f*u,36.3f+7.6f*u,-2.74f+1.2f*u,1.823f);
  }else if(t<3.7915f){
   float u=ss(1.69f,3.939f,t);
   cam.set(W,H,V(-50.8f-4.27f*u,-13.19f,.86f+.93f*u),78.f-13.f*u,
   -6.53f-5.77f*u,54.3f+2.1f*u,-3.3f+.97f*u,2.07f);
  }else{
   float u=ss(3.43f,8.45f,t);
   float impulse=flash(t,4.279f,.147f);
   float land=ss(4.017f,4.746f,t);
   float rebound=t<4.4f?0.f:sin((t-4.4f)*32.1f)*expf(-10.7f*(t-4.4f));
   cam.set(W,H,V(-2.83f+10.21f*land+2.2f*u,-9.45f-27.2f*impulse+rebound*1.6f,-2.35f+8.6f*land),
     249.f-18.f*u,-7.21f+11.88f*u,46.42f+4.7f*u-.93f*impulse,-.79f+1.9f*u-.127f*rebound,1.828f);
  }
 }
 void expose(Gallery& g,Cues& c,int W,int H){
   pool.prep(g);
   focus(c,W,H);
   g.screen.fresh(W,H);
   const auto& cam=c.cam;
   const float t=c.t-102.f;
   g.c=c;g.light.set(c);
   auto& frame=g.screen;
   fish.compose(geometry,t);
   V first=fish.surface(11.31f,-1.36f,1,1.04f),other=fish.surface(11.31f,-1.36f,-1,1.04f);
   c.irisFocus=cam.dep(first)<cam.dep(other)?first:other;
   shade.cast(real,geometry,lamp,1.12f+.116f*fish.rise,false);
   contact.cast(real,geometry,V(0,-1,0),1.541f+fish.rise*.197f,true);
   ghost.expose(geometry,cam,true);
   Material shader(fish,shade,lamp,cam.scale);
   pool.ghost.form(ghost,shader);
   pool.paint(frame,cam,fish,shade,contact);
   // The short exposure barely smears the eye. On the much faster
   // turnover, integrate geometry and highlights inside the shutter.
   int count=t>3.989f&&t<4.504f?5:t>7.022f&&t<7.226f?3:1;
   if(t<4.069f&&count==5)count=3;
   if(t>=4.097f&&t<4.446f)count=9;
   vector<V> floorPlate;
   if(count>1)floorPlate=frame.rgb;
   for(int n=0;n<count;n++){
    bool now=n==count-1;
    float d=now?0.f:((n%2?1:-1)*(1+n/2))*(count==9?.000602f:count==5?.00137f:.0021f);
    d*=1.f-.723f*flash(t,4.291f,.047f);
    if(count>1)fish.compose(geometry,t+d);
    real.expose(geometry,cam);
    Contour boundary;
    if(count==1)boundary.collect(real,geometry,frame);
    for(int i=0;i<W*H;i++){
      auto& f=real.shot[i];
      if(f.type==Tissue::none||f.p.y>.12f)continue;
      V view=(cam.origin-f.p).unit();
      V under=count>1?floorPlate[i]:frame.rgb[i];
      V transmitted=under;
      if(Contour::film(f.type)&&f.under>=0){
        auto& surface=real.under[f.under];
        transmitted=shader.finish(surface,view,under);
      }
      V tint=shader.finish(f,view,transmitted);
      float wet=ss(-.85f,.16f,f.p.y);
      tint=mix(tint,under,.41f*wet);
      if(count>1)frame.rgb[i]+=(tint-under)*(1.f/count);
      else frame.rgb[i]=tint;
      if(now)frame.z[i]=f.dep;
    }
    if(count==1)boundary.apply(frame,shader,cam);
   }
   liquid.prepare(fish);
   liquid.splash(frame,real,cam);
   liquid.glitter(frame,cam);
 }
};
} // namespace brine
