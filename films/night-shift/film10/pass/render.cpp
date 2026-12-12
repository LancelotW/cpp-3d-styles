#include <chrono>
#include <ctime>
#include <functional>
#include "pass.hpp"
#include "forest/forest.hpp"
#include "garage/garage.hpp"
#include "water/water.hpp"
#include "pond/pond.hpp"
#include "director.hpp"
#include "light.hpp"
#include "optics.hpp"
namespace photography {
struct Timer {
 double last=double(std::clock())/CLOCKS_PER_SEC,start=last;
 bool trace=std::getenv("PASS_TRACE");
 void report(const char* task){
  double now=double(std::clock())/CLOCKS_PER_SEC;
  if(trace)fprintf(stderr,"%-12s  %6.3f  cumulative %6.3fs\n",task,now-last,now-start);last=now;
 }
};
void shade(Scene& s,const director::Lens& lens,Stage& stage,Film& film,const Practical& lights,std::vector<V>& image){
 int W=film.w,H=film.h;
 const auto& cam=film.cam;
 bool mirror=film.mirror;
 float invF=1/cam.focal;
 float radius=cam.focal*lens.aperture*.5f;
 float maxBlur=.119f*W;
 for(int y=0,k=0;y<H;y++){
  V left=cam.f+cam.u*((.5f*H-y-.5f)*invF);
  for(int x=0;x<W;x++,k++){
   V ray=left+cam.r*((x+.5f-W*.5f)*invF);
   float iz=film.inv[k];float depth=iz>0?1/iz:9600.f;
   V p=cam.p+ray*depth;
   if(iz==0){
    image[k]=forest::sky(s,norm(ray));
   }else{
    Hit hit;hit.p=p;hit.view=-norm(ray);hit.depth=depth;hit.pixel=depth*invF;hit.px=x;hit.py=y;
    image[k]=renderHit(s,lights,film,hit,film.g[k]);
   }
   if(mirror)continue;
   s.depth[k]=depth;
   int obj=film.g[k].object;
   V prev=p;
   if(obj==1||obj==2){
    const auto& mat=film.g[k].m;
    if(garage::wheelMat(mat)){
     int id=obj-1;V local=s.car[id].local(p);
     prev=garage::previous(s,obj,p-stage.axles.at(id,local),mat)+stage.priorAxles.at(id,local);
    }else prev=garage::previous(s,obj,p,mat);
   }else if(obj==3)prev=pond::previous(s,p,film.g[k].m);
   V pp=s.prevCam.project(prev);
   float dx=(x+.5f-pp.x)*lens.shutter,dy=(y+.5f-pp.y)*lens.shutter;
   float vmax=std::max(fabsf(dx),fabsf(dy));
   if(vmax>maxBlur){dx*=maxBlur/vmax;dy*=maxBlur/vmax;}
   float coc=std::min(W*.041f,radius*fabsf(iz-1/cam.focus));
   stage.motion[k]={dx,dy,coc};
  }
 }
}
static void developTile(Stage& stage,const Scene& s,int tx,int ty){
 Film& film=stage.mirror;
 int w=film.w,h=film.h;
 const auto& cam=film.cam;float invF=1.f/cam.focal;
 int l=tx*Stage::tileSize,t=ty*Stage::tileSize;
 int r=std::min(l+Stage::tileSize,w),b=std::min(t+Stage::tileSize,h);
 V* image=stage.reflections[0].pixel.data();
 for(int y=t;y<b;y++){
  V left=cam.f+cam.u*((.5f*h-y-.5f)*invF);
  for(int x=l,k=y*w+l;x<r;x++,k++){
   V ray=left+cam.r*((x+.5f-w*.5f)*invF);
   float iz=film.inv[k];
   if(iz<=0){image[k]=forest::sky(s,norm(ray));continue;}
   float depth=1/iz;
   Hit hit;hit.p=cam.p+ray*depth;hit.view=-norm(ray);hit.depth=depth;
   hit.pixel=depth*invF;hit.px=x;hit.py=y;
   image[k]=renderHit(s,*stage.rig,film,hit,film.g[k]);
  }
 }
 for(int level=1;level<=Stage::tileBits;level++){
  auto& dst=stage.reflections[level];const auto& src=stage.reflections[level-1];
  l>>=1;t>>=1;r>>=1;b>>=1;
  for(int y=t;y<b;y++)for(int x=l;x<r;x++){
   int k=2*(y*src.w+x);
   dst.pixel[y*dst.w+x]=(src.pixel[k]+src.pixel[k+1]+src.pixel[k+src.w]+src.pixel[k+src.w+1])*.25f;
  }
 }
}
void frame(int index,int W,int H,int total,int first){
 Timer timer;
 Scene s;s.outW=W;s.outH=H;
 float factor=1;
 if(W>=1700){
  static constexpr float scales[]={1.155f,1.169f,1.081f,1.132f,1.128f,1.109f,1.147f,1.131f,1.148f,1.123f,1.150f,1.146f,1.149f,1.196f,1.159f,1.113f,1.162f,1.188f};
  factor=scales[index];
 }
 if(const char* r=std::getenv("PASS_SCALE"))factor=std::clamp(atof(r),1.,1.6);
 s.w=std::max(8,int(W*factor+.5f));s.h=std::max(8,int(H*factor+.5f));
 auto lens=director::block(s,index,first,total);
 Stage stage;stage.prepare(s);timer.report("allocate");
 forest::build(s);timer.report("forest");
 stage.shadows.prepare(s);
 garage::build(s);timer.report("garage");
 water::build(s);timer.report("water");
 s.extras=0;
 pond::build(s);timer.report("pond");
 if(stage.probes)for(int j=0;j<2;j++)stage.probe[j].develop(s,j);
 timer.report("probes");
 if(timer.trace)fprintf(stderr,"%.2fs %s station W %.2f, R %.2f. %zu tris → %zu + %zu. %zu lamps / %zu glows / %zu contacts.\n",s.time,s.shot.c_str(),s.car[0].station,s.car[1].station,stage.main.ntri,stage.main.drawn,stage.mirror.drawn,s.lamps.size(),s.glows.size(),s.contacts.size());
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
 timer.report("reflections");
 shade(s,lens,stage,stage.main,lights,s.image);
 timer.report("light");
 if(timer.trace&&stage.develop)fprintf(stderr,"mirror exposed %d of %zu tiles.\n",stage.developed,stage.ready.size());
 // The lens now has every reflected exposure. Evict the heavy second
 // negative before allocating the scatter fields for focus and shutter.
 stage.mirror=Film{};stage.shadows.spots.clear();
 for(auto& a:stage.reflections)a=Layer{};
 for(auto& q:stage.probe)q=Probe{};
 std::vector<float>().swap(stage.main.inv);
 weatherLights(s,stage);
 timer.report("practicals");
 shutter(s,stage);timer.report("shutter");
 water::weather(s);
 timer.report("rain");
 finish(s,lens,stage);
 timer.report("optics");
}
}
#ifndef PASS_LIBRARY
int main(int argc,char** argv){
 if(argc!=7){fprintf(stderr,"usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
 int shot=director::shotId(argv[1]),w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 if(shot<0||w<8||h<8||total<1||first<0||count<1||first>total-count)return 2;
 for(int i=first;i<first+count;i++)photography::frame(shot,w,h,total,i);
 return ferror(stdout)?1:0;
}

#endif
