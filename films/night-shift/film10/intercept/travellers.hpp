#pragma once
namespace choice {
inline void crossing(Scene& s,int shot){
 using namespace pond;
 using namespace pond::procession;
 // Draw from the same collision-checked paths throughout. Staging happens
 // before visibility and water contacts, preserving every actor's identity.
 auto& all=flock().all;const Part approachPath=approach(),exitPath=departure();
 int passenger=1300,visible=0;
 s.object=3;
 for(int id=0;id<=int(all.size());id++){
  const Part& p=id==0?exitPath:id==1?approachPath:all[id-1];
  int rider=p.pair?passenger++:0;
  if(id>1&&!inCohort(p,id))continue;
  V here=pathPosition(p,s.time);
  if(here.x< -6.56f)continue;
  if(here.x>5.384f){
   if(here.z>21.98f||here.x>forest::wild::nearBank(here.z)+.245f)continue;
   here.y=curb(here.x,here.z);
  }
  if(!s.visible(here+V(0,.08f,0),.077f+.19f*p.scale))continue;
  Life& a=occupants[id];a=playing(p,id,s.time);
  if(!s.visible(a.p+V(0,.03f,0),.147f*a.size))continue;
  lastPose[id]=playing(p,id,s.time-1.f/48.f);
  float depth=std::max(.06f,dot(a.p-s.cam.p,s.cam.f));
  float diam=.141f*a.size*s.cam.focal/depth;
  if(diam>8.2f)for(int k=0;k<p.count;k++){
   const Beat& b=p.action[k];if(b.steps)continue;
   float start=b.start,end=start+b.duration;
   if(s.time>=end&&s.time<end+.42f){
    V hit=pathPosition(p,end)+V(.042f*p.scale,0,.032f*p.scale);
    if(std::abs(hit.x)<4.49f)water::impact(hit,end,.53f*p.scale*pulse(8.2f,11.7f,diam));
   }
   if(id<2&&s.time>=start&&s.time<start+.56f){
    V hit=pathPosition(p,start)+V(-.048f*p.scale,0,.043f*p.scale);
    if(std::abs(hit.x)<4.49f)water::impact(hit,start,.72f*p.scale);
   }
  }
  bool front=(id==1&&s.time<76.54f);
  bool answer=(id==lastTraveller&&shot==GOODNIGHT);
  if(front||answer){
   Life quiet=playing(p,id,front?74.06f:90.143f);
   quiet.breathe=front?.49f:.5f;
   closePerformer(s,a,lastPose[id],quiet,id);
  }else{
   float size=diam;
   if(shot==GOODNIGHT){
    float z=dot(pathPosition(p,86.64f)-s.cam.p,s.cam.f);
    size=.135f*a.size*(1.98f*s.w)/std::max(.07f,z);
    size*=mix(.72f,.98f,pulse(3.81f,7.45f,z));
   }
   int lod=resolution(size);if(id!=1&&depth>.97f)lod=std::min(0,lod);
   Sculpt sc{s,a,id,lod};body::sculpt(sc);limbs::sculpt(sc);
  }
  if(rider&&rider<MaxPopulation-1){
   Life& other=occupants[rider];other=hitch(a,rider);lastPose[rider]=hitch(lastPose[id],rider);
   Sculpt male{s,other,rider,std::min(0,resolution(.68f*diam))};body::sculpt(male);limbs::sculpt(male);
  }
  V c(a.p.x,0,a.p.z);
  float h=pulse(.0f,.16f,a.airborne());
  if(std::abs(c.x)<4.5f)s.contact(c,a.size*(.061f+.024f*h),a.size*(.049f+.026f*h),.9f-.76f*h);
  visible++;
 }
 if(std::getenv("POND_TRACE"))fprintf(stderr,"Cast %d including foreground.\n",visible);
 s.object=0;
}
}
