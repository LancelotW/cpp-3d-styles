#include "base.h"
#include "exposure.h"
#include "hands.h"
#include "set.h"
#include "paper.h"
#include "handmesh.h"
#include "block.h"
#include "light.h"

void World::build(string which,int width,int height,int total){
 name=which;W=width;H=height;N=total;
 reject=which=="reject";spare=which=="spare";tension=which=="tension";
 slip=which=="slip";encore=which=="encore";sign=which=="sign";
 hanging=reject||spare||tension;stamping=slip||encore;
 assert(hanging||stamping||sign);
 int size=width>1200?2880:1656;
 if(sign)size=width>1100?4224:2520;
 if(stamping)still[0].load(size,'A');
 if(hanging||stamping)still[1].load(size,'B');
 if(tension||stamping)still[2].load(size,'C');
 if(spare||sign)still[3].load(size,'D');
 if(sign)still[4].load(size,'D',true);
 for(int i=0;i<3;i++)digit(i);
 if(stamping||sign)formHand();
 if(stamping){
  group=1;carve();
  carvedBlock.swap(meshes);
  group=0;
 }
 props();if(hanging)scrapBin();else proof();
 staticCount=meshes.size();
}

void World::scene(float f){
 meshes.erase(meshes.begin()+staticCount,meshes.end());
 group=1;
 match=0; awakening=0; phase=f; t=f/max(1,N-1);
 blur=.113f; shadowRange=708;
 keyDir=V(-.95f,-.84f,.79f).unit();fillDir=V(.18f,.06f,1.0f).unit();
 if(hanging)hold(f);
 if(stamping)transfer(f);
 if(sign)press(f);
}

inline float film(float f){
 // Lift a touch of the shadow detail without turning washi highlights grey.
 float a=max(.00001f,f);
 return sqrtf(min(1.f,(a*1.07f+.91f*a*a)/(1.f+.72f*a+.94f*a*a)));
}

void World::frame(int w,int h,int n){
 W=w;H=h;
 float f=float(n),ev=1;
 trajectory=nullptr;
 moving=reject?f<104:tension?f<77:spare?f>57:sign?(f<53||f>71&&f<106):encore?(f<39||f>45&&f<97||f>105&&f<137):(f<53||f>59&&f<108||f>118&&f<149);
 if(moving){
  scene(f+(reject?.185f:sign?.165f:.188f));advance.resize(meshes.size());
  for(int i=staticCount;i<(int)meshes.size();i++){
   const auto&m=meshes[i];auto&b=advance[i];b.resize(m.v.size());
   for(int k=0;k<(int)b.size();k++)b[k]=m.v[k].p;
  }
 }
 scene(f);
 // The camera slips between the carved layers. At first they are flat,
 // then the reeds shift ahead of the hills and the distant disk as the real
 // paper fills the frame. Project the exact shared artwork into the stock.
 if(awakening>0.f){
  const char* stage=spare?"D":"C";
  expansion=float(1.+(edition::wood::bridge-1.)*double(awakening));
  if(awakening<1.f){
   livePage.w=w;livePage.h=h;
   auto view=edition::wood::plan(stage,0,1,w,h);
   view.print=false;view.z=expansion;
   livePage.data=edition::wood::impress(view);
  }
  if((awakening>=1.f||match>0.f)&&endpoint.data.empty()){
   endpoint.w=w;endpoint.h=h;endpoint.data=edition::match(w,h,*stage);
  }
 }
 int ks=w<1200?1210:1936;
 shadow(key,keyDir,ks,shadowRange,exposureTarget);
 shadow(fillDepth,fillDir,ks*4/5,shadowRange*.935f,exposureTarget+V(0,0,4));
 #include "lens.h"
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]),A=atoi(argv[5]),frames=atoi(argv[6]);
 World world;
 auto start=chrono::steady_clock::now();world.build(argv[1],W,H,N);
 auto seconds=[&](){auto end=chrono::steady_clock::now();double dt=chrono::duration<double>(end-start).count();start=end;return dt;};
 fprintf(stderr,"built in %.2fs\n",seconds());
 for(int i=A;i<A+frames;i++){
  world.frame(W,H,i);
  if(i==A||i%48==0)fprintf(stderr,"%s frame %d %.2fs\n",argv[1],i,seconds());else seconds();
 }
 return 0;
}
