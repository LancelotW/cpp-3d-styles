#include "camera.h"
#include "osier.h"
#include "towelling.h"
#include "broadsheet.h"
#include "riviera.h"
#include "reflect.h"
#include "august.h"
#include "loops.h"
#include "lens.h"
void World::camera(){
 // The first two angles rhyme. We are overhead but just far enough
 // towards the near rail to catch the spirals at the towel ends.
 float progress=f/max(1.f,N-1.f);
 float e=smooth(progress);
 V target;float field,tilt,yaw,dist,roll;
 if(first){
   float look=ss(17.f,71.f,f);
   target=V(-2.5f+6.5f*e,7.3f-5*e,97.f);
   field=866.7f+12.6f*sin(e*pi)-19.f*look;
   dist=1422.f+18.f*sin(e*pi)-51.f*look;
   tilt=-31.8f+7.8f*look;
   yaw=2.3f-4.6f*e;roll=-2.f+2.5f*e;
   intercept=V(-99.f+92*look,-13.f,118.f-9.6f*look);
   blur=1.17f;diopter=.43f;
   wind=.058f+.072f*gauss((f-8.f)/3.4f)+.94f*gauss((f-33.2f)/6.2f)+.54f*gauss((f-44.1f)/4.47f)+.12f*gauss((f-60.f)/3.6f);
 }else if(last){
   float move=ss(3,44,f);
   target=V(4.f+12.f*move,3.f+10.2f*move,96.f-6.2f*move);
   field=855.f-26.8f*move;dist=1390.f-105.f*move;
   tilt=-24.f-7.5f*move;yaw=-2.f-5.2f*move;roll=.12f+1.15f*move;
   intercept=V(158.f+66.f*move,61.f,101.f+5.f*move);
   blur=1.32f+1.1f*move;diopter=.36f+.094f*move;swing=-.29f*ss(6,41,f);
   wind=.051f+.66f*gauss((f-12.2f)/6.11f)+.27f*gauss((f-19.f)/4.24f);
 }else{
   float settle=ss(-13.f,57.f,f);
   target=V(-10.f-20.5f*settle,-77.5f+6.6f*settle,66.f);
   field=743.f-45.f*settle;dist=1175.f-64.f*settle;
   tilt=-42.5f+4.3f*settle;yaw=12.6f-6.8f*settle;roll=-1.65f-1.35f*settle;
   intercept=V(-41.f,21.f,47.f);
   blur=1.89f;diopter=.257f;
   wind=.057f+.43f*gauss((f-14.8f)/6.15f)+.16f*gauss((f-23.74f)/4.77f)+.095f*gauss((f-43.7f)/8.f);
 }
 cam.set(W,H,target,field,tilt,yaw,dist,roll);
 focus=cam.project(intercept).z;
}
void World::mirror(Depth& z,V light,int size,float extent){
 z.setup(light,size,lrintf(size*.71f),extent,V(0,0,90.f));
 for(auto&m:meshes)if(m.mat!=PILE)raster<true>(m,z);
}
void World::load(string name,int width,int height,int total){
 w=width;h=height;W=w;H=h;N=total;
 first=name=="programme";last=name=="last";fine=name=="fine";draft=w<1200;
 start=first?0.f:(last?26.25f:93.f);
 if(w>=1650&&w<=2210){W=(w*6+2)/5;H=(h*6+2)/5;}
 print.expose();
 bench();hamper();rolls();
 fixed=meshes.size();
 mirror(key,sun,draft?1368:2600,1160.f);mapSun=key.d;
 mirror(sky,fill,draft?861:1472,1160.f);mapSky=sky.d;
 size_t vertices=0;
 for(auto&m:meshes)vertices+=m.v.size();
 fprintf(stderr,"%s  %zu static vertices  %zu surfaces  %d x %d gate\n",name.c_str(),vertices,meshes.size(),W,H);
}
void World::frame(int frame){
 f=frame;t=start+frame/24.f;
 meshes.erase(meshes.begin()+fixed,meshes.end());
 camera();paper();rigging();webbing();water();
 key.d=mapSun;sky.d=mapSky;
 for(int i=fixed;i<int(meshes.size());i++){
   if(meshes[i].mat!=WATER&&meshes[i].mat!=SHADOWONLY){
     raster<true>(meshes[i],key);raster<true>(meshes[i],sky);
   }
 }
 shadowPlay();sunflecks();expose();
}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 string shot=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),a=atoi(argv[5]),n=atoi(argv[6]);
 if((shot!="programme"&&shot!="last"&&shot!="fine")||w<8||h<8||total<=0||a<0||n<=0||a>=total||n>total-a)return 2;
 World camera;
 auto mark=chrono::steady_clock::now();
 auto lap=[&](){auto end=chrono::steady_clock::now();double dt=chrono::duration<double>(end-mark).count();mark=end;return dt;};
 camera.load(shot,w,h,total);fprintf(stderr,"Preparation %.2fs\n",lap());
 for(int i=a;i<a+n;i++){
   camera.frame(i);double dt=lap();
   if(i==a||i%24==0)fprintf(stderr,"%s %d  %.2fs\n",shot.c_str(),i,dt);
 }
 return ferror(stdout)?1:0;
}
