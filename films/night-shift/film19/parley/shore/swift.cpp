#include "../proof.hpp"
#include "swifts.hpp"
using namespace ford;
using namespace shore::swifts;
int main(int argc,char**argv){
   View v;v.set(Shot::ford,47); v.lens({0.,0.},480.,.37,4131.);
   begin(v,1440,922,2,0xb8cbbb);
   for(int j=0;j<4;j++)for(int i=0;i<6;i++){
       double a=.1+.396*i+.337*j;
       P p={(i-2.5)*77.,(j-1.5)*71.};
       auto q=Journey{{p.x,0.},-p.y,.146*sin(a*3.71)+.79*cos(a*2.14)};
       Swift s={v,q,vec(a),.139*cos(i*1.141),1.319,63+i+j*6,v.t};
       s.draw();
   }
   return !expose();
}
