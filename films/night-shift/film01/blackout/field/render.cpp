#include <memory>
#include "island.hx"
#include "fleet.hx"
#include "night.hx"
#include "windscreen.hx"
using Clock=std::chrono::steady_clock;
struct Unit{
 Geometry world;
 Island base;
 int stop;
 Unit():base(world){
  world.faces.reserve(607000);
  base.masses();headOfSound(world);base.apron();base.settlement();base.edgeLights();base.basalt();
  stop=world.faces.size();
 }
 Screen frame(Slate s){
  Camera cam=s.lens();
  int w=s.W,h=s.H;
  Geometry glass,hero;world.faces.resize(stop);
  base.sock(s.sec);
  std::unique_ptr<Shadows>occ;
  if(!s.cars.empty()){
   heroBody(hero,glass,s.cars[0],s,cam);
   if((cam.e-s.cars[0].o).len()<28||s.shot==LEAD)occ.reset(new Shadows(hero,s.shot==WINK?721:413,s.cars[0].o+Y,5.2f,{.96f,.49f,.05f},6));
   world.faces.insert(world.faces.end(),hero.faces.begin(),hero.faces.end());
   for(int j=1;j<s.cars.size();j++){
    if(s.cars[j].style<0)heroBody(world,glass,s.cars[j],s,cam);
    else runabout(world,s.cars[j],cam);
   }
  }
  Visible vis(cam);vis.draw(world,s.sec);
  Screen out(w,h);
  Paint shader{s,cam,occ.get()};
  PolarNight night{s,cam};
  Quay quay(cam,s);
  for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
   const auto&r=vis.hits[i];
   V loc=cam.ray(x+.5f,y+.5f);
   V dir=unit(loc);
   float d=r.k>=0?1/r.inv:1.e7f;
   V p=cam.e+loc*d;
   if(dir.y<0&&p.y< -11.2f){
    d=(-11.2f-cam.e.y)/loc.y;p=cam.e+loc*d;
    V col=fjord(p,dir,s.sec,d/cam.fl);
    out.pix[i]=night.sea(col,p,dir,d)+quay.reflected(p,dir);out.distance[i]=d;
   }else if(r.k>=0){
    auto &tri=world.faces[r.k];
    float u=r.u*d,v=r.v*d,b=1-u-v;
    V n=unit(tri.a.n*b+tri.b.n*u+tri.c.n*v);
    P uv=tri.a.uv*b+tri.b.uv*u+tri.c.uv*v;
    V col=shader.shade(tri.m,p,n,dir,uv,d);
    out.pix[i]=night.air(night.surface(col,tri.m.k,p,n,dir,d),p,d,dir);
    out.distance[i]=d;
   }else{
    out.pix[i]=night.sky(dir);
   }
  }
  if(!glass.faces.empty()){
   Visible panes(cam);panes.draw(glass,s.sec);
   for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
    auto&r=panes.hits[i];if(r.k<0)continue;
    float d=1/r.inv;
    if(d>out.distance[i])continue;
    auto&tri=glass.faces[r.k];
    V loc=cam.ray(x+.5f,y+.5f),p=cam.e+loc*d;
    V n=tri.a.n;if(dot(n,loc)>0)n=-n;
    out.pix[i]=shader.pane(tri.m,p,n,unit(loc),tri.a.uv,out.pix[i])*V{.217f,.263f,.354f}*(1.f+.648f*night.afterglow());
    out.distance[i]=d;
   }
  }
  if(s.power){
   for(auto&g:base.edge)out.light(g,cam,s);
   for(auto&g:quay.lamps)out.light(g,cam,s);
   for(auto g:base.townlights){if(g.gain>.411f)g.gain*=.4f;out.light(g,cam,s);}
  }
  for(int i:{3,39,68,105,116,142})if(i<base.townlights.size()&&!s.power){
   auto glow=base.townlights[i];glow.gain=.113f;out.light(glow,cam,s);
  }
  for(auto&car:s.cars)out.shaft(car,cam,s);
  for(auto&glow:s.glows)out.light(glow,cam,s);
  out.lens(cam);out.bloom();
  return out;
 }
};
int main(int argc,char**argv){
 if(argc!=7)return 2;
 string word=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 if(w<32||h<16||n<2||first<0||first+count>n)return 2;
 Shot shot;
 if(word=="normal")shot=NORMAL;else if(word=="lead")shot=LEAD;else if(word=="runway")shot=RUNWAY;else if(word=="inbound")shot=INBOUND;else if(word=="wink")shot=WINK;else return 2;
 auto start=Clock::now();
 Unit scene;
 fprintf(stderr,"setup %d faces %.3fs\n",scene.stop,std::chrono::duration<float>(Clock::now()-start).count());
 float scale=w<=1024?1.5f:w>2000?1.f:1.25f;
 int sx=int(w*scale),sy=int(h*scale);
 for(int j=first;j<first+count;j++){
  auto t0=Clock::now();
  Slate s(shot,sx,sy,j,n);Screen image=scene.frame(s);
  vector<uint8_t> raw(w*h*3);
  Windscreen glass(s);
  for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
   float a=(x+.5f)*scale-.5f,b=(y+.5f)*scale-.5f;
   V col=image.bilinear(a,b);
   if(shot==NORMAL||shot==INBOUND)col=glass.render(col,(x+.5f)/w,(y+.5f)/w);
   float vignette=1-.297f*sq((x-w*.5f)/w)-.274f*sq((y-h*.5f)/h);
   col*=vignette;
   auto film=[](float x){x=max(.000048f,x);return uint8_t(sat(sqrtf(x/(1+x)))*255+.5f);};
   raw[3*i]=film(col.x);raw[3*i+1]=film(col.y);raw[3*i+2]=film(col.z);
  }
  if(fwrite(raw.data(),1,raw.size(),stdout)!=raw.size())return 3;
  if(count<=8||j%24==0)fprintf(stderr,"f%d, %zu faces, %.3fs\n",j,scene.world.faces.size(),std::chrono::duration<float>(Clock::now()-t0).count());
 }
}
