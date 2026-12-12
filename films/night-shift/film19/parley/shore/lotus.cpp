#include "../proof.hpp"
#include "lotus.hpp"
using namespace ford;
using namespace shore::lotus;
int main(int argc,char**argv){
   View v;v.set(Shot::summer,argc>1?atoi(argv[1]):113);
   v.lens({0,0},844.);
   begin(v,1440,922,2,0x438d83);
   for(int j=0;j<4;j++)for(int i=-3;i<=3;i++){
      int id=73+i+167*j;
      double x=123.*i;
      double y=-134.+121.*j;
      double r=j==0?47.:j==1?31.:j==2?14:7;
      const auto& g=i==-1?milk:i==3?redRose:i==2?flameRose:paleRose;
      lily({x,y},r,.19*sin(id*.63),.517+.314*cos(id*2.61),.17+.813*(i+3.)/6.,.23,id,g);
      bowl({x+13.,y+.812*r},r*1.27,.191+.17*rnd(id),.16*cos(id),3.+2.*rnd(id,7),.31,id,choice(id),.57);
   }
   return !expose();
}
