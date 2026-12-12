#include "cranes.h"
#include <cstdio>
#include <cstdlib>
static auto ink(const char*shot,int frame,int who=0){
 edition::wood::Layer l(900,600);
 cranes::paint(l.cg,shot,frame,who);CGContextFlush(l.cg);return std::move(l.px);
}
int main(){
 auto dry=ink("B",0);
 for(int i=0;i<168;i++) if(ink("stain",i)!=dry){std::printf("Early at %d\n",i);return 2;}
 int diff=-1;
 for(int i=0;i<105;i++) if(ink("answer",i)!=dry){diff=i;break;}
 if(diff<56||diff>60)return 3;
 double g0=-1,g1=-1;
 for(int i=0;i<168;i++)for(int j=0;j<2;j++){
  auto p=cranes::relief::pose("answer",i,j);if(p.gape>.07){double &g=j?g1:g0;if(g<0)g=41+i/24.;}
 }
 std::printf("Original dry crane still for 168 + %d frames. Small crane opens %.4f s, first moves %.4f s, replies %.4f s.\n",diff,g1,41.+diff/24.,g0);
 if(g1<42.8||g1>43||g0<44.2||g0>44.41)return 4;
}
