#include "bay.hpp"
#include "bokashi.hpp"
#include "breaker.hpp"
#include "riptide.hpp"
#include "headland.hpp"
#include "depth.hpp"
#include "mirror.hpp"
#include "wrack.hpp"
#include "whitewater.hpp"
namespace tide {
inline void landscape(Sheet& image,const Lens&v){
 if(v.shore){
  beach(v);windfall(v);auto p=actor(v);
  mirror(image,v,p);shoreSteps(v,p,false);dogPaint(v,p);
  shakeTrail(v,p);shoreSteps(v,p,true);
  return;
 }
 if(v.t<9.193){
  air(v);reach(v);
  crossSea(v);breaker(v,2);shatter(v);breaker(v,1);bluff(v);
 }else box(0,0,1920,1080,foam);
 auto p=actor(v);
 wake(v,p,false);
 straddle(v,false);pool(v);sprayAtEntry(v,false);
 dogPaint(v,p);moonlit(v,p);
 ruby(redCentre(v,p),v.g*R,v.t,v.t>=pearl);
 if(v.t>=touch)dog::lip(plate,p,dog::Style::Block);
 if(v.t<8.23){breaker(v,2,true);breaker(v,1,true);wake(v,p,true);cliffGrass(v);}
 lowerPool(v);straddle(v,true);sprayAtEntry(v,true);
}
}
int main(int argc,char**argv){
 if(argc!=7||std::strcmp(argv[1],"wave"))return 2;
 int w=std::atoi(argv[2]),h=std::atoi(argv[3]),total=std::atoi(argv[4]),first=std::atoi(argv[5]),n=std::atoi(argv[6]);
 if(w<=0||h<=0||total!=480||first<0||n<0||first+n>total)return 2;
 for(int j=first;j<first+n;j++){
  tide::Sheet image(w,h);
  tide::Lens v(j/24.);
  tide::landscape(image,v);
  tide::whitening(v);
  tide::hairs();
  auto rgb=tide::impress(image,v);
  if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())return 3;
 }
 return 0;
}
