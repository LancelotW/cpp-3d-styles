#include "../proof.hpp"
#include "gates.hpp"
using namespace ford;
using namespace shore::courtArt;
int main(){
   View v;v.set(Shot::ford,119);v.lens({0.,0.},2540.);
   begin(v,1520,974,2,0x92c1b9);
   for(int s:{RED,BLUE}){
      P a={-s*628.,419.};
      Gate z{a,.531,s,s==RED?0:1,kiln(s).milk(.198)};
      z.under();z.draw();
   }
   return !expose();
}
