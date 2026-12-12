#include "anchors.h"
int main(int argc,char**argv){
 float s=argc>1?atof(argv[1]):107;
 auto p=dark::whale(s);
 auto show=[](const char*t,V a){printf("%s (%+.4f, %+.4f, %+.4f)\n",t,a.x,a.y,a.z);};
 show("bloom",reef::bloom(p));show("normal",reef::bloomNormal(p));show("along",reef::bloomAlong(p));
 for(int i=0;i<14;i++){
  printf("rib %2d",i);
  for(float u:{.08f,.341f,.5f,.73f,.90f}){
   V v=reef::rib(p,i,u);
   printf(" (%+.3f,%+.3f,%+.3f)",v.x,v.y,v.z);
  }
  puts("");
 }
 for(float u:{0.f,.124f,.268f,.5f,.75f,.971f})show("arm",reef::arm(p,u));
 for(int i=0;i<53;i+=3){V v=reef::vertebra(p,i);printf("V %2d (%+.3f,%+.3f,%+.3f)\n",i,v.x,v.y,v.z);}
}
