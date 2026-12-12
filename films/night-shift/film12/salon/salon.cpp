// FETCH. In the quiet gallery, a painting opens after hours.
#include "../dog/dog.hpp"
#include <ctime>
#include "oils/oils.hpp"
#include "base.hpp"
#include "cues.hpp"
#include "portrait.hpp"
#include "carving.hpp"
#include "lighting.hpp"
#include "gallery.hpp"
#include "objective.hpp"
#include "spray.hpp"
#include "drip.hpp"
#include "shore.hpp"

int main(int argc,char**argv){
 bool qa=(argc>=5&&string(argv[1])=="--stills");
 if(!qa&&argc!=7)return 2;
 string name=argv[1];
 int w=atoi(argv[2]),h=atoi(argv[3]),total=qa?9999:atoi(argv[4]),n=qa?0:atoi(argv[5]),count=qa?argc-4:atoi(argv[6]);
 if(w<16||h<8||total<1||n<0||n+count>total||count<1)return 3;
 Gallery gallery;Rain rain;brine::Stranding shore;
 for(int q=n;q<n+count;q++){
  int i=q;
  if(qa){
    string arg=argv[4+q];auto m=arg.find(':');if(m==string::npos)return 2;
    name=arg.substr(0,m);i=atoi(arg.c_str()+m+1);
  }
  const clock_t cpu0=clock();
  auto now=chrono::steady_clock::now();
  auto timing=[&](){auto then=chrono::steady_clock::now();double dt=chrono::duration<double>(then-now).count();now=then;return dt;};
  Cues c;c.setup(name,i,w,h);
  if(c.fish)shore.expose(gallery,c,w,h);else gallery.setup(c);double world=timing();
  if(!c.fish)gallery.paint();double art=timing();
  rain.exposure(gallery);if(c.morning){brine::Pendant pendant;pendant.draw(gallery);}
  optics::kernel(gallery.screen,c);optics::dust(gallery.screen,c,gallery.light);
  gallery.screen.write();
  if(qa||i==n||i%48==0)fprintf(stderr,"%s %d, stage %.2fs, studio %.2fs, lens %.2fs, CPU %.3fs\n",name.c_str(),i,world,art,timing(),double(clock()-cpu0)/CLOCKS_PER_SEC);
 }
 return ferror(stdout)?1:0;
}
