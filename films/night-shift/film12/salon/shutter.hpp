#pragma once
#include "oils/neck.hpp"
// Sample complete newly articulated poses inside a physical shutter.
// Register the artwork for each at that instant's camera; the belly
// stays steady while the paws follow the floor and the ears can fly.
struct Shutter{
 struct Sample { Cues c; CGAffineTransform placement; int weight=1; };
 vector<Sample> sequence;
 bool fly=false,wet=false,orb=false;
 float du=0;
 explicit Shutter(const Cues& c){
   float t=c.t;
   float rush=ss(14.415f,14.853f,t);
   float leap=ss(12.067f,12.289f,t)*ss(13.921f,13.216f,t);
   float turn=ss(12.693f,12.856f,t)*ss(13.327f,13.167f,t);
   float shake=ss(87.931f,88.336f,t)*ss(91.649f,91.273f,t);
   float tired=ss(94.617f,94.911f,t)*ss(95.969f,95.737f,t);
   if(c.freedom){
    float fall=ss(11.576f,12.01f,t)*ss(14.689f,14.291f,t);
    fly=t>=12.08f&&t<=13.95f||t>=14.46f;
    orb=t>=11.56f;
    du=.0082f*rush+.0051f*leap+.0043f*fall*(1.f-leap)+.00153f*turn;
   }
   if(c.home){
      fly=shake>.012f||tired>.021f;
      wet=shake>.012f;
      du=shake*.00738f+tired*.00496f;
   }
   if(du<=.00052f){fly=orb=wet=false;return;}
   int count=du>.0066f?7:5;
   if(c.cam.W>1580&&du>.00691f)count=9;
   sequence.reserve(count);
   for(int i=0;i<count;i++){
     auto& pulse=sequence.emplace_back();
     float h=(float(i)-.5f*(count-1))/(count-1);
     double dt=h*du;
     if(dt==0.){
       pulse.c=c;pulse.placement=CGAffineTransformIdentity;
     }else{
       Cues& q=pulse.c;
       q.frame=c.frame;q.home=c.home;q.freedom=c.freedom;
       q.sec=c.sec+dt;q.t=q.sec;
       q.action();q.lens(c.cam.W,c.cam.H);
       auto projected=[&](V p){V a=q.cam.proj(p);return c.cam.plane(a.x,a.y);};
       V root(q.p.c.x,q.p.c.y-167.f);
       V o=projected(root),x=(projected(root+V(711,0))-o)/711.f,y=(projected(root+V(0,711))-o)/711.f;
       V a=o-x*root.x-y*root.y;
       pulse.placement=CGAffineTransformMake(x.x,x.y,y.x,y.y,a.x,a.y);
     }
     pulse.weight=(i==0||i==count-1)?3:5;
   }
 }
 template<class Operation>
 void paint(oils::Board& layer,Operation fn)const{
   int bytes=layer.w*layer.h*4;
   vector<uint16_t> sum(bytes);
   auto *p=reinterpret_cast<uint8_t*>(layer.data());
   int total=0;
   for(const auto& s:sequence){
     memset(p,0,bytes);
     CGContextSaveGState(layer.cg);
     CGContextConcatCTM(layer.cg,s.placement);
     fn(layer.cg,s.c);
     CGContextRestoreGState(layer.cg);
     CGContextFlush(layer.cg);
     for(int k=0;k<bytes;k++)sum[k]+=p[k]*s.weight;
     total+=s.weight;
   }
   // The sum is premultiplied. Preserve continuous, transparent edges.
   int w=(1<<18)/total;
   for(int n=0;n<bytes;n++)p[n]=uint8_t((sum[n]*w+(1<<17))>>18);
 }
 static void red(CGContextRef g,const Cues& c){
   RedBall::lay(g,c.ball,c.rad,(c.ball.x-930.f)*.013f,c.t);
   if(c.carry>.005f)dog::lip(g,c.p,dog::Style::Oil);
 }
 static void hound(CGContextRef g,const Cues& c){
   oils::neck(g,c.p);
   dog::paint(g,c.p,dog::Style::Oil);
 }
 void actor(oils::Board& layer,const Cues& c)const{
   if(!fly){hound(layer.cg,c);return;}
   paint(layer,[&](CGContextRef g,const Cues& take){hound(g,take);if(wet)red(g,take);});
 }
 void lacquer(CGContextRef g,const Cues& cu,float s)const{
   if(wet)return;
   if(!orb){red(g,cu);return;}
   float density=clamp(s*1.32f,1.28f,4.51f);
   V corner=cu.ball-V(76.f,76.f);
   oils::Board ball({corner.x,corner.y,152,152},density);
   paint(ball,[](CGContextRef gc,const Cues& wet){red(gc,wet);});
   oils::Panel plate;plate.adopt(ball);plate.draw(g);
 }
};
