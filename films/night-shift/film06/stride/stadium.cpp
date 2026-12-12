#include "cinder.hpp"
#include "departure.hpp"
#include "boulevard.hpp"
#include "footing.hpp"
#include "mural.hpp"
#include "passage.hpp"

namespace plate {
void frame(int i){
 sec=i/24.;
 film=sec+(scene=="leaving"?9.:actor::motion::clockStart(scene));
 if(scene=="leaving")depart();
 else if(scene=="road")road();
 else if(scene=="gauze")gauze();
 else if(scene=="wall")wall();
 else if(scene=="climb")climb();
 else if(scene=="gate")gate();
 else trackShot();
}
}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 using namespace plate;
 scene=argv[1];int W=atoi(argv[2]),H=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 if(W<1||H<1||count<=0||first<0||first+count>total)return 2;
 std::vector<unsigned char> rgba(size_t(W)*H*4),rgb(size_t(W)*H*3);
 auto cs=CGColorSpaceCreateDeviceRGB();
 auto ctx=CGBitmapContextCreate(rgba.data(),W,H,8,W*4,cs,unsigned(kCGImageAlphaPremultipliedLast)|unsigned(kCGBitmapByteOrder32Big));
 if(!ctx)return 3;
 foundation(ctx,W,H);study=std::getenv("INK_STUDY")!=nullptr;
 for(int i=first;i<first+count;++i){
  save();frame(i);restore();CGContextFlush(ctx);
  unsigned char* out=rgb.data();
  for(size_t p=0;p<size_t(W)*H;p++){
   auto*src=&rgba[p*4];if(study){int lum=(src[0]*53+src[1]*149+src[2]*54)>>8;int v=std::clamp(int((lum-100)*1.58+119),22,246);*out++=v;*out++=v;*out++=v;}
   else{*out++=src[0];*out++=src[1];*out++=src[2];}
  }
  if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())return 4;
 }
 CGContextRelease(ctx);CGColorSpaceRelease(cs);
 return 0;
}
