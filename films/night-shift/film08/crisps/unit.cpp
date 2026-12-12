#include "base.h"
#include "foil/foil.h"
#include "glove.h"
#include "velvet.h"
#include "theatre.h"
#include "choreo.h"
#include "light.h"
#include "spot.h"
#include "lamps.h"
#include "diaphragm.h"
void World::build(string shot,int width,int height,int total){
 // More than one sample per final pixel resolves the saw cut in the
 // foil, the silk and the very fine filigree on the packet.
 W=width;H=height;
 if(width>=1500&&width<=2000){
   W=(width*4+1)/3;H=(height*4+1)/3;
 }
 N=total;name=shot;
 offence=name=="offence";chance=name=="chance";dictate=name=="dictate";who=name=="who";
 solo=name=="solo";release=name=="release";encore=name=="encore";
 assert(offence||chance||dictate||who||solo||release||encore);
 group=0;theatre();staticCount=meshes.size();group=1;
}
inline float film(float f){
 float a=max(.0f,f);
 return sqrtf(sat(a*(1.098f+.66f*a)/(1.f+.65f*a+.67f*a*a)));
}
void World::frame(int w,int h,int n){
 meshes.erase(meshes.begin()+staticCount,meshes.end());
 scene(n);
 int ks=w<1200?1176:1984;
 shadow(key,keyDir,ks,shadowRange,exposureTarget);
 shadow(fillDepth,fillDir,ks*4/5,shadowRange*1.04f,exposureTarget+V(0,0,2));
 if(who&&spot.level>0.f){
   int res=w<1200?641:1048;
   beamDepth.distance=spot.altitude;
   shadow(beamDepth,spot.axis,res,spot.radius*2.69f,spot.aim);
 }
 float ev=exposure;
 #include "lens.h"
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]),A=atoi(argv[5]),frames=atoi(argv[6]);
 if(W<5||H<3||N<1||A<0||A+frames>N||frames<1)return 2;
 World world;
 auto start=chrono::steady_clock::now();world.build(argv[1],W,H,N);
 auto seconds=[&](){auto end=chrono::steady_clock::now();double dt=chrono::duration<double>(end-start).count();start=end;return dt;};
 fprintf(stderr,"built in %.2fs\n",seconds());
 for(int i=A;i<A+frames;i++){
  world.frame(W,H,i);
  if(i==A||i%48==0)fprintf(stderr,"%s frame %d %.2fs\n",argv[1],i,seconds());else seconds();
 }
 return ferror(stdout)?1:0;
}
