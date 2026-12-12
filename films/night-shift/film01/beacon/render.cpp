#include "core.hpp"
#include "field.hpp"
#include "optics.hpp"
#include "lens.hpp"
using std::string;
static float seconds(Clock::time_point t){return std::chrono::duration<float>(Clock::now()-t).count();}
struct Unit {
 Mesh stage,lamp;
 Unit(){Airstrip::populate(stage);Fixture::assemble(lamp);}
 vector<u8> expose(int w,int h,int frame){
  float scale=w<752?1.58f:w<1340?1.38f:1.19f;
  Camera cam(int(w*scale+.5f),int(h*scale+.5f),float(frame));
  int W=cam.w,H=cam.h,total=W*H;
  Lens lens(cam);
  vector<Sample> plate(total),close(total);
  vector<float> z(total);
  Filmback film(cam);film.draw(stage);
  // Distant sky lies beyond the focal plane even at the end of the pull.
  // A continuous angular grid keeps the cloud pass below the lens cutoff.
  int step=(w>=1152?2:1),sw=(W-1)/step+2,sh=(H-1)/step+2;
  vector<V> vault(sw*sh);
  int lowest=0;
  for(int i=0;i<total;i++)if(film.pixel[i].inv==0.f)lowest=i;
  int maxY=min(sh,lowest/W/step+2);
  for(int y=0;y<maxY;y++)for(int x=0;x<sw;x++)
   vault[y*sw+x]=Airstrip::farSky(unit(cam.ray(x*step+.5f,y*step+.5f)),cam.elapsed);
  for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
   auto&a=film.pixel[i];
   V loc=cam.ray(x+.5f,y+.5f),dir=unit(loc);
   V c;
   if(a.inv>0.f){
    float dist=1.f/a.inv;
    V p=cam.eye+loc*dist;
    c=Airstrip::shade(a,p,dir,cam,dist);
   }else{
    int u=x/step,v=y/step,k=u+v*sw;
    float a=float(x-u*step)/step,b=float(y-v*step)/step;
    c=mix(mix(vault[k],vault[k+1],a),mix(vault[k+sw],vault[k+sw+1],a),b);
   }
   plate[i]={c,1};
   z[i]=a.inv;
   lens.radius[i]=cam.coc(a.inv);
   a=Hit{};
  }
  lens.develop(plate);
  film.draw(lamp);
  float fixtureDepth=dot(Y*314.f-cam.eye,cam.forward);
  float defocus=cam.coc(1.f/fixtureDepth);
  float center=cam.project(Y*315.f).x;
  float radius=cam.f*134.f/(fixtureDepth-120.f)+2.37f*defocus+13.f;
  int begin=max(0,int(center-radius)),end=min(W,int(center+radius)+1);
  for(int y=0;y<H;y++)for(int x=begin,i=begin+W*y;x<end;x++,i++){
   auto&a=film.pixel[i];
   if(a.inv<=z[i]){
    lens.radius[i]=defocus;
    continue;
   }
   V loc=cam.ray(x+.5f,y+.5f),dir=unit(loc);
   float dist=1.f/a.inv;
   V p=cam.eye+loc*dist;
   V n=a.normal;if(dot(n,dir)>0.f)n=-n;
   V c;
   if(a.kind==Surface::glass)c=Optic::shade(p,n,dir,cam);
   else{
    c=Housing::metal(p,n,dir,a.kind,a.state,dist/cam.f);
    c*=lens.ambientOcclusion(film,x,y,n,p,dist);
   }
   lens.radius[i]=cam.coc(a.inv);
   close[i]={c,1};
  }
  lens.develop(close,begin,end);
  if(cam.focusPower<.78f)lens.motion(close,begin,end,fixtureDepth-53.f);
  for(int i=0;i<total;i++)plate[i].c=close[i].c+plate[i].c*(1.f-sat(close[i].a));
  return lens.finish(plate,w,h);
 }
};
int main(int argc,char**argv){
 if(argc!=7||string(argv[1])!="filament")return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),frames=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 if(w<32||h<16||frames<1||first<0||count<0||first>frames-count)return 2;
 auto t=Clock::now();
 Unit unit;
 fprintf(stderr,"setup %.3fs · %zu triangles\n",seconds(t),unit.stage.triangles.size()+unit.lamp.triangles.size());
 for(int k=first;k<first+count;k++){
  auto t0=Clock::now();
  auto frame=unit.expose(w,h,k);
  if(fwrite(frame.data(),1,frame.size(),stdout)!=frame.size())return 3;
  if(count<9||k%12==0)fprintf(stderr,"filament %03d  %.3fs\n",k,seconds(t0));
 }
}
