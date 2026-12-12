#include "../proof.hpp"
#include "../lenses.hpp"
#include "waterbend.hpp"
using namespace ford;
int main(int argc,char**argv){
   View v=rostrum::clock(int(24*(argc>1?atof(argv[1]):135.35)+.5));
   begin(v,1440,922,2,0x478e83);
   shore::wild::basin(v);shore::wild::Bank{v}.draw();
   return !expose();
}
