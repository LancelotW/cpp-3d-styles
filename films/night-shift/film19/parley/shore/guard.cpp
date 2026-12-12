#include "../lenses.hpp"
#include "riverline.hpp"
#ifdef CHECK_GATES
#include "../proof.hpp"
#include "shore.hpp"
#endif
#include <array>
using namespace ford;
using namespace shore;
std::array<int,25> gates(const View&v){
    if(v.calf)return {{
        v.top()<v.waterY(2230.)+143.,v.top()>v.waterY(2650.)+156.,v.top()<v.waterY(3360.)+39.,v.top()<=v.waterY(6741.)+42.}};
    return {{
       insidePool(v,47.),insidePool(v,90.),v.left()<-191.,v.left()<-674.,v.left()<-754.,v.left()<-1331.,v.left()<-1490.,v.left()<-1743.,v.left()<-2840.,
       v.right()>943.,v.right()>1061.,v.right()>1143.,v.right()>1510.,v.right()>2470.,v.right()>2814.,v.right()>2823.,v.right()>3020.,v.right()>3150.,v.right()>3160.,v.right()>3430.,v.right()>4591.,v.right()>7600.,
       v.top()<v.waterY(2250.)+42.||v.bottom()>v.waterY(-2250.)-61.,
       v.top()<v.waterY(8700.)+523.,v.bottom()>v.waterY(4910.)-1040.
   }};
}
#ifdef CHECK_GATES
// Ask for each strip a second time in a larger field of vision, with the
// original camera and raster. A surviving delta means an early return may
// remove a visible object when the lens is passing a threshold.
void strip(const View&v,int k){
   if(v.calf){
      if(k==0||k==2||k==3)wild::Bank{v}.draw();
      return;
   }
   switch(k){
      case 0:case 1:case 22:banks::shores(v);break;
      case 2:courtArt::westTown(v);break;
      case 3:case 9:{roadArt::Plain a{v,k==3?RED:BLUE};a.land();break;}
      case 4:case 15:case 21:case 24:meadow::orchards(v);break;
      case 5:case 7:case 11:case 12:meadow::edgeGarden(v);break;
      case 6:courtArt::upperWest(v);break;
      case 8:case 13:meadow::pastures(v);break;
      case 10:lotus::waterGarden(v);break;
      case 14:courtArt::easternFront(v);break;
      case 16:roadArt::ascent(v);break;
      case 17:courtArt::curtain(v);break;
      case 18:courtArt::eastTown(v);break;
      case 19:meadow::roadside(v);break;
      case 20:ridgeRoad::sentry(v);break;
      case 23:ridgeRoad::beyond(v);break;
   }
}
int comparisons=0,missed=0;
void compare(View v,int k,const char*label){
   int w=608,h=390;
   ++comparisons;
   begin(v,w,h,1,0xeccf7b);strip(v,k);
   auto ref=page.raster;
   begin(v,w,h,1,0xeccf7b);View all=v;all.span+=1863.;
   strip(all,k);
   int l=w,t=h,r=-1,b=-1,n=0,high=0;
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
      C a=ref[j*w+i],q=page.raster[j*w+i];
      int diff=abs(int(red(a))-int(red(q)))+abs(int(green(a))-int(green(q)))+abs(int(blue(a))-int(blue(q)));
      // The aerial wash changes with the view width. Compare the silhouette
      // of the uncovered elements instead of the colour of the paint.
      if(a==0xeccf7b&&diff>6){
         ++n; high=max(high,diff);l=min(l,i);r=max(r,i);t=min(t,j);b=max(b,j);
      }
   }
   missed+=n;
   if(n)printf("%8.3f %-12s  %7d absent pixels, maximum change %3d at (%3d, %3d) - (%3d, %3d)\n",v.t,label,n,high,l,t,r,b);
   fflush(stdout);
}
#endif
int main(){
   const char* sites[]={"pool","clip","west","plain","orchard","nearW","upper","frontW","pastW","plainE","reedE","nearE","frontE","pastE","support","orchE","road","curtain","east","roadside","sentry","basin","bank","village","orchardT"};
   const char* bay[]={"bay","waterbase","farwood","gap"};
   View old=rostrum::clock(0);
   auto last=gates(old);
   for(int i=1;i<24*209;i++){
      View v=rostrum::clock(i);
      auto now=gates(v);
      if(v.shot==old.shot&&v.take==old.take)
      for(int k=0;k<25;k++)if(now[k]!=last[k]){
#ifdef CHECK_GATES
         bool flag=(v.calf&&k==1)||(!v.calf&&k<2);
         if(k==0&&!v.calf)continue;
         compare(now[k]==int(flag)?v:old,k,v.calf?bay[k]:sites[k]);
#else
         printf("%9s  %2d  %8.3f   %14s  %d   L%6.0f R%6.0f   top%5.0f bot%4.0f   pitch %.3f\n",names[int(v.shot)],v.take,v.t,v.calf?bay[k]:sites[k],now[k],v.left(),v.right(),v.top(),v.bottom(),v.pitch);
#endif
      }
      old=v;last=now;
   }
#ifdef CHECK_GATES
   printf("Checked %d layers at view boundaries. %d uncovered pixels.\n",comparisons,missed);
   return missed?1:0;
#endif
}
