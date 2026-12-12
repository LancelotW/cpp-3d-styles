#pragma once
// In a slide the wheel velocity can run nearly at right angles to its tread.
// Reconstruct each tyre's ground velocity when the bead left the contact
// patch. Gravity acts throughout. Air drag separates the fine fan and the
// long strands of heavier water. At walking speed only the low beads remain.
namespace choice {
struct Gust {
 Scene& s;
 water::Air air;
 water::Vapor cloud;
 explicit Gust(Scene& s):s(s),air(s),cloud(s){}
 void sheet(int id,int axle,int side,const water::Trail& memory,bool manoeuvre){
  const float rate=manoeuvre?121.f:173.f;
  int last=int(floorf(s.time*rate));
  V wheel(side*(id?.758f:.747f),.015f,axle*(id?1.22f:1.2f));
  uint32_t key=water::cell(id+axle*7,side+axle,17387);
  float span=manoeuvre?.253f:.829f;
  for(int index=last;index>=last-int(rate*span);index--){
   uint32_t seed=hash32(key+uint32_t(index)*7919u);
   float t=(s.time*rate-index-rnd(seed+19)*.85f)/rate;
   if(t<=0)continue;
   auto source=memory.get(t);
   if(source.speed<.263f)continue;
   V p=source.point(wheel);
   V ground=(p-memory.get(t+.011f).point(wheel))*(1.f/.011f);
   float slip=fabsf(dot(ground,source.r));
   float rain=source.water;
   // A shallow reach of the gutter sends up the larger arc as the tail swings.
   float pool=water::bell((p.z+10.07f)/2.16f)*smooth(-1.84f,-.31f,p.x);
   float speed=source.speed;
   float amount=manoeuvre?.39f*smooth(.41f,3.98f,speed):
             id?smooth(.62f,5.16f,slip)*(.687f+.57f*pool):.399f*smooth(3.7f,19.f,speed)*smooth(53.76f,54.24f,s.time-t);
   if(amount<.012f)continue;
   float outer=id&&side>0?1.f:id?.53f:.769f;
   float wet=amount*rain*outer;
   float wave=sin((s.time-t)*61.6f+2.41f*side+1.03f*axle);
   float vx=(manoeuvre?.327f*speed:.218f*speed+.607f*slip)*(.53f+.711f*rnd(seed+31));
   float vy=manoeuvre?(.088f+.12f*rnd(seed+7))*speed:
                (.506f+.61f*rnd(seed+7))*(.129f*speed+.41f*slip)*(.931f+.31f*pool);
   float roll=((axle<0?.56f:-.12f)+1.36f*(rnd(seed+14)-.5f)+.18f*wave);
   V lateral=source.r*float(side);
   V velocity=lateral*vx+source.f*(roll*vx*.61f)+ground*(.145f+.19f*rnd(seed+62));
   p+=lateral*(.075f+.079f*rnd(seed+22))+source.f*(.087f*wave);
   if(!s.visible(p,4.5f))continue;
   if(!manoeuvre){
    float inertia=.063f+.039f*rnd(seed+1);
    float fall=1-expf(-t/inertia),dist=inertia*fall;
    float airTime=smooth(.002f,.046f,t)*smooth(span,.079f,t);
    float radius=.037f+(.146f+.161f*rnd(seed+9))*t+.034f*fall;
    float lift=.098f*t+dist*vy*(.79f+.29f*rnd(seed+11));
    V q=p+velocity*dist+source.u*(lift+.056f*fall*sinf(t*14.8f+wave))+
        (source.f*.063f+source.r*.164f)*t;
    V view=norm(s.cam.p-q);
    V energy=air.scatter(q,view,true);
    V hue=energy*(1.49f/(1+.92f*water::max3(energy)))+V(.041f,.067f,.089f);
    float density=airTime*wet*(.069f+.071f*rnd(seed+41)+.023f*wave);
    float carry=.012f+.009f*fall;
    float sideFlow=.034f+.012f*fall;
    float liftFlow=.022f-.178f*lift;
    V axis=ground*carry+source.u*liftFlow+lateral*sideFlow;
    cloud.puff(q,axis,radius,hue,density,rnd(seed+17),.646f);
    // The flattest part of each jet remains just above the displaced
    // film of water, a pale thread joining the rolling mist to its tyre.
    V low=mix(p,q,.43f);
    V lean=ground*(.019f+.008f*fall)+lateral*.013f;
    cloud.puff(low,lean,.78f*radius,hue*.91f,density*.44f,rnd(seed+172),.286f);
    if(t>.413f)continue;
   }
   int count=manoeuvre?9:id?58:22;
   for(int j=0;j<count;j++){
    uint32_t h=hash32(seed+j*6827u);
    float age=t+(rnd(h+9)-.5f)/rate;
    if(age<=0)continue;
    float grain=sq(rnd(h+39)),tau=(.027f+.139f*grain)*(manoeuvre?.714f:1.f);
    float drag=expf(-age/tau),travel=tau*(1-drag);
    float rise=vy*(.21f+.99f*rnd(h+7));
    float g=9.81f*tau;
    float y=(rise+g)*travel-g*age;
    if(y<-.014f)continue;
    V drift=velocity*(.52f+.539f*rnd(h+27))+source.f*(vx*(rnd(h+13)-.5f)*.78f);
    V moved=p+source.f*(.091f*(rnd(h+23)-.5f))+lateral*(.07f*(rnd(h+19)-.5f))+drift*travel+source.u*y;
    if(!s.visible(moved,.143f))continue;
    V view=s.cam.p-moved;float distance=len(view);
    if(distance<.079f)continue;
    V li=air.scatter(moved,view/distance);
    V tint=li*(1.f/(1+.31f*water::max3(li)))+V(.098f,.163f,.242f);
    float flare=water::fifth(rnd(h+37)),duty=.043f+.362f*rnd(h+43);
    float radius=(.000289f+.00154f*grain)*(manoeuvre?.71f:1.f);
    V v=drift*drag+source.u*((rise+g)*drag-g);
    float blur=air.softness(dot(moved-s.cam.p,s.cam.f));
    float w=wet*(3.91f+31.f*flare)*smooth(span,.023f,t)*smooth(0,.037f,t);
    air.streak(moved,v,radius,tint*w,duty,blur*.74f,.024f);
   }
  }
 }
 void emit(int shot){
  bool backing=shot==REVERSE||shot==GATE;
  for(int id=0;id<=(backing?0:1);id++){
   water::Trail memory;memory.init(s,id);
   for(int side:{-1,1})for(int axle:{-1,1})sheet(id,axle,side,memory,backing);
  }
  cloud.finish();
 }
};
inline void sweep(Scene& s,int shot){
 if(shot==BARRAGE||shot==DOORWAY||shot==BROADSIDE||shot==SPACE||shot==REVERSE||shot==GATE){
  Gust gust(s);gust.emit(shot);
 }
}
}
