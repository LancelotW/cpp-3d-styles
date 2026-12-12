// FETCH | A second invitation
#include "../dog/dog.hpp"
#include <ctime>
#include "../salon/oils/oils.hpp"
#include "../salon/base.hpp"
#include "../salon/cues.hpp"
#include "../salon/portrait.hpp"
#include "../salon/carving.hpp"
#include "../salon/lighting.hpp"
#include "../salon/gallery.hpp"
#include "../salon/objective.hpp"
#include "../salon/drip.hpp"
#include "blocking.hpp"
#include "tableau.hpp"

int main(int argc,char** argv){
 if(argc<5)return 2;
 string name=argv[1];bool proof=name=="--stills";
 if(!proof&&(argc!=7||(name!="morning"&&name!="enough")))return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),n=proof?0:atoi(argv[5]),count=proof?argc-4:atoi(argv[6]);
 if(w<16||h<8||n<0||count<1||(!proof&&n+count>atoi(argv[4])))return 3;
 again::Studio studio;
 for(int j=0;j<count;j++){
   int frame=proof?atoi(argv[4+j]):n+j+(name=="enough"?144:0);
   if(frame<0||frame>=336)return 3;
   clock_t start=clock();
   again::Action take(float(frame),w,h);
   studio.shoot(take);
   if(proof||!j||j%48==0)fprintf(stderr,"%s %d, film %.3f, CPU %.3fs\n",
     frame<144?"morning":"enough",frame<144?frame:frame-144,take.c.sec,double(clock()-start)/CLOCKS_PER_SEC);
 }
 return ferror(stdout)?1:0;
}
