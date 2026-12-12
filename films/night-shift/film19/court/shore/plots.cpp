#include "../lenses.hpp"
#include "road.hpp"
#include <cstdio>
using namespace ford;
int main(int argc,char**argv){
  double t=argc>1?atof(argv[1]):35.;
  auto v=rostrum::clock(round(t*24.));
  double width=argc>2?atof(argv[2]):1000.;
  auto pix=[&](P p){P q=v.film(p)*(width/2048.);printf("%4d,%3d ",int(round(q.x)),int(round(q.y)));};
  printf("      coord x=%4.0f y=%4.0f width %.0f focus %.0f pitch %.4f\n",v.center.x,v.center.y,v.span,v.focus,v.pitch);
  if(argc>3){
     int s=atoi(argv[3]);
     for(double z=0;z<=6500.;z+=500.){
         printf("%4.0f bank %4.0f ",z,shoreX(s,z));
         pix(v.bank(s,z));
         for(int k=3000;k<=11000;k+=1000)pix(v.ground(-s*k,z));
         printf("\n");
     }
  }else{
    for(double d=0;d<=shore::roadLength();d+=500.){
       auto m=shore::post(v,d);P p=m.foot;
       printf(" %5.0f %5.0f %5.0f %4.0f %.2f  ",d,m.x,m.z,m.rise,m.scale);
       pix(p);pix(shore::post(v,d,-490).foot);pix(shore::post(v,d,490).foot);printf("\n");
    }
  }
}
