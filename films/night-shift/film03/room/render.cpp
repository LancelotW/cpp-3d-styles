#include <chrono>
#include <memory>
#include "lens.hx"
using Clock=std::chrono::steady_clock;
double elapsed(Clock::time_point p){return std::chrono::duration<double>(Clock::now()-p).count();}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 string word=argv[1];
 int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),length=atoi(argv[6]);
 if(w<32||h<16||n<2||first<0||first+length>n||(word!="line"&&word!="edition"))return 2;
 bool paired=word=="line";auto start=Clock::now();
 Proofs ink(paired);
 Geometry set,front,mid,back;
 Furniture maker{set};maker.bench();
 LocalLight interior(set);
 maker.alcove();Geometry garden;Furniture{garden}.orchard();Veil trees(garden);
 set.faces.insert(set.faces.end(),garden.faces.begin(),garden.faces.end());garden.faces.clear();garden.faces.shrink_to_fit();
 front.faces.reserve(170000);mid.faces.reserve(225000);back.faces.reserve(136000);
 fprintf(stderr,"Ready in %.2fs, %d static triangles\n",elapsed(start),int(set.faces.size()));
 for(int frame=first;frame<first+length;frame++){
  auto t0=Clock::now();
  float s=w<1280?1.29f:1.f;Moment m(int(w*s),int(h*s),frame,n,paired);
  Camera c=m.lens();
  front.faces.clear();mid.faces.clear();back.faces.clear();
  Drying{m,front}.make(2);Drying{m,mid}.make(0);Drying{m,back}.make(1);
  auto t1=Clock::now();
  Orth key(mid,w<1280?2254:3154,{0,1.436f,0},2.54f,sunny,false);
  Radiance paint{m,c,ink,key,interior,trees};
  Lens lens(c,m);
  auto t2=Clock::now();
  lens.render(set,paint,true);
  auto t3=Clock::now();
  lens.render(back,paint,false);
  auto t4=Clock::now();
  lens.closeUp(mid,paint);lens.render(front,paint,false);
  auto t5=Clock::now();
  lens.dust(paint);lens.scatter();lens.output(w,h);
  if(length<9||frame%24==0)fprintf(stderr,"f%d %.3fs: meshes %.3f lighting %.3f set %.3f back %.3f papers %.3f finishing %.3f\n",frame,elapsed(t0),elapsed(t0)-elapsed(t1),elapsed(t1)-elapsed(t2),elapsed(t2)-elapsed(t3),elapsed(t3)-elapsed(t4),elapsed(t4)-elapsed(t5),elapsed(t5));
 }
}
