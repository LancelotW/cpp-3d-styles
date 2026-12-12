#include "../proof.hpp"
#include "bower.hpp"
using namespace ford;
int main(int argc,char**argv){
   View v;v.set(Shot::summer,argc>1?atoi(argv[1]):110);
   v.lens({342.,-268.},1050.);
   begin(v,1440,922,2,0x9ca67a);
   shore::wild::ochreTree({},1.);
   return !expose();
}
