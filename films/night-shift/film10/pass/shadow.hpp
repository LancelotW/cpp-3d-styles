#pragma once
// Restricted frusta keep wet-road contact shadows and small details inside
// the same depth precision as the point source. Street lamps see the roofs,
// the pop-ups on each car see only the rival and the migrating animals.
struct Shadow {
 Film view;
 int lamp=-1,car=-1,eye=-1;bool tiny=false;
 void mount(V origin,V aim,V top,int w,int h,float reach){
  Camera c;c.p=origin;c.f=norm(aim);c.r=norm(cross(top,c.f));c.u=cross(c.f,c.r);
  c.w=w;c.h=h;c.focal=w*reach;c.nearZ=.013f;view.depthOnly=true;view.init(c,w,h,false,{},{});
 }
 inline float visibility(V p,float nl)const{
  const auto& s=view;V q=s.cam.project(p);
  float u=q.x-.5f,v=q.y-.5f;if(q.z<s.cam.nearZ||u<0||u>=s.w-1||v<0||v>=s.h-1)return 1;
  int x=int(u),y=int(v);int j=y*s.w+x;
  float spacing=q.z/s.cam.focal;
  float bias=(tiny?.00078f:.0053f)+spacing*(.61f+.52f/std::max(.22f,nl));
  if(q.z<=bias)return 1;
  float zone=std::max(.75f*spacing,bias*.44f);
  float d=1.f/(q.z-bias),f=1.f/(q.z-bias-zone);
  float inv=1.f/std::max(1.0e-10f,f-d);
  auto wet=[&](int k){return sat((s.inv[k]-d)*inv);};
  float a=mix(mix(wet(j),wet(j+1),u-x),mix(wet(j+s.w),wet(j+s.w+1),u-x),v-y);
  float edge=std::min({u,v,s.w-1-u,s.h-1-v});
  return 1-.932f*a*sat(edge*.076f);
 }
};
struct RigShadows {
 std::vector<Shadow> spots;
 void prepare(const Scene& s){
  if(s.shot=="bridges"||std::getenv("PASS_NO_SHADOW"))return;
  bool macro=s.shot=="jump"||s.shot=="visitor";
  V center=(s.car[0].p+s.car[1].p)*.5f;
  spots.reserve(8);
  for(int j=0;j<(int)s.lamps.size();j++){
   const Lamp& l=s.lamps[j];
   float d=std::min(len(s.car[0].p-l.p),len(s.car[1].p-l.p));
   if(l.radius<3.5f||d>l.radius+2.f)continue;
   V focus=macro?pond::hero(s.time):center;
   if(macro&&d>13)continue;
   spots.emplace_back();Shadow& v=spots.back();v.lamp=j;v.tiny=macro;
   int edge=macro?416:std::clamp(s.w/4,288,528);
   float width=std::max(12.7f,len(s.car[1].p-s.car[0].p)+5.61f);
   v.mount(l.p,focus-l.p,s.car[0].f,edge,edge,macro?len(focus-l.p)*1.96f:len(focus-l.p)/width);
  }
  for(int i=0;i<2;i++){
   const Car& c=s.car[i];if(c.lights<.001f)continue;
   if(c.local(s.car[1-i].p).z<-.48f&&s.time<58)continue;
   for(int j=0;j<2;j++){
    V p=c.point((j?1:-1)*(i?.586f:.582f),i?.674f:.681f,i?1.895f:1.882f);
    V aim=macro?pond::hero(s.time)-p:c.f+c.u*(c.pitch-.053f)+c.r*((j?1:-1)*.024f);
    spots.emplace_back();Shadow& v=spots.back();v.car=i;v.eye=j;v.tiny=macro;
    int w=macro?320:std::clamp(s.w/5,260,428);
    v.mount(p,aim,c.u,w,macro?w:w/2,macro?1.45f:.602f);
   }
  }
 }
 void raster(const Tri& q,int object){
  if(object<1||object>3)return;
  for(auto& v:spots){
   if(v.car==object-1)continue;
   if(v.tiny&&object!=3)continue;
   v.view.raster(q,object);
  }
 }
};
