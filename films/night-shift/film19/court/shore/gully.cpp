#include "../proof.hpp"
#include "figs.hpp"
using namespace ford;
int main(int argc,char**argv){
   View v;v.set(Shot::summer,argc>1?atoi(argv[1]):113);
   v.lens({0.,-244.},1071.);
   begin(v,1440,922,2,0xbccb82);
   shore::wild::figTree({391.,0.},1.);
   shore::wild::plantain({46.,-2.},146.,702,shore::wild::sap);
   shore::wild::canes({-267.,-4.},287.,1339,shore::wild::cool);
   shore::wild::plantain({-373.,-5.},126.,509,shore::wild::cool);
   return !expose();
}
