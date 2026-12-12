#include "../studio/base.h"
#include "../studio/exposure.h"
#include "../studio/hands.h"
#include "../studio/set.h"
#include "../studio/paper.h"
#include "../studio/handmesh.h"
#include "../studio/block.h"
#include "../studio/light.h"

#include "pickup.h"

void World::build(string which,int width,int height,int total){
 name=which; W=width; H=height; N=total;
 slip=stamping=true;
 int size=width>1200?2880:1656;
 for(int i=0;i<3;i++)still[i].load(size,'A'+i);
 for(int i=0;i<3;i++)digit(i);
 formHand();
 group=1;carve();carvedBlock=meshes;mortise(*this);
 group=0;props();proof();staticCount=meshes.size();
}

void World::scene(float f){
 meshes.erase(meshes.begin()+staticCount,meshes.end());
 group=1;match=0;awakening=0;phase=f;t=f/max(1,N-1);
 blur=.113f;shadowRange=708;
 keyDir=V(-.95f,-.84f,.79f).unit();fillDir=V(.18f,.06f,1.0f).unit();
 pickup(*this,f);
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
 moving=f<53||(f>59&&f<153);
 if(moving){
  scene(f+(reject?.185f:sign?.165f:.188f));advance.resize(meshes.size());
  for(int i=staticCount;i<(int)meshes.size();i++){
   const auto&m=meshes[i];auto&b=advance[i];b.resize(m.v.size());
   for(int k=0;k<(int)b.size();k++)b[k]=m.v[k].p;
  }
 }
 scene(f);
 int ks=w<1200?1210:1936;
 shadow(key,keyDir,ks,shadowRange,exposureTarget);
 shadow(fillDepth,fillDir,ks*4/5,shadowRange*.935f,exposureTarget+V(0,0,4));
 #include "../studio/lens.h"
int main(int argc,char**argv){
 if(argc!=7||string(argv[1])!="slip")return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]),A=atoi(argv[5]),frames=atoi(argv[6]);
 if(W<=0||H<=0||N!=192||A<0||A>=N||frames<=0||frames>N-A)return 2;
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
