#include "edition.h"
#include "flight.h"
#include "folio.h"
#include <cstdlib>

int main(int argc,char** argv){
 using namespace edition::wood;
 if(argc!=7)return 2;
 const char* shot=argv[1];
 const int w=std::atoi(argv[2]), h=std::atoi(argv[3]), total=std::atoi(argv[4]);
 const int first=std::atoi(argv[5]), count=std::atoi(argv[6]);
 if(w<2||h<2||count<1||first<0||first>total||count>total-first)return 2;
 const bool study=shot[0]>='A'&&shot[0]<='D';
 bool supported=study;
 for(const char* name:{"alone","stain","answer","invitation","dance","air","settle","title"})
  supported|=is(shot,name);
 if(!supported){std::fprintf(stderr,"Unknown shot %s\n",shot);return 2;}
 for(int f=first;f<first+count;f++){
  Pixels rgb;
  if(study){
   rgb=shot[1]=='m'?edition::match(w,h,shot[0]):edition::make(w,h,shot[0],shot[1]=='s');
  }else{
   auto v=plan(shot,f,total,w,h);
   rgb=v.on("title")?folio(v):(v.flight?flying(v):impress(v));
  }
  if(std::fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())return 3;
 }
 return std::fflush(stdout)==0?0:3;
}
