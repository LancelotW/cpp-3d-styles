#include "score.hpp"
#include "foley.hpp"
#include "sea.hpp"
#include "timing.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>
#include <limits>

constexpr double PRINT_GAIN_DB=18.0;
struct HighPass {
 double a,b,c,z1=0,z2=0;
 HighPass(){double w=tau*31.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
 double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
static double number(const char*s){
 char*end=nullptr;errno=0;double x=strtod(s,&end);
 if(errno||!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");
 return x;
}
int main(int argc,char**argv){
 static_assert(sizeof(Stereo)==8&&sizeof(float)==4&&std::numeric_limits<float>::is_iec559,"float32 stereo required");
 try{
  if(argc>=2&&!strcmp(argv[1],"--cues")){printCues();return 0;}
  if(argc>=2&&!strcmp(argv[1],"--notes")){setup();Mix metadata(FILM,true);metadata.stem="music";music(metadata);printNotes(metadata);return 0;}
  if(argc<2||argc>4)throw std::runtime_error("Usage: ./render 98 [START [LENGTH]], --cues, or --notes");
  double duration=number(argv[1]);
  if(std::abs(duration-FILM)>1e-8)throw std::runtime_error("This release uses exactly 98 seconds. Use excerpt arguments for shorter output.");
  double first=argc>2?number(argv[2]):0.,length=argc>3?number(argv[3]):FILM-first;
  if(first>FILM||length<0||first+length>FILM+1e-8)throw std::runtime_error("Excerpt is outside the film.");
  setup();Mix m(duration);
  if(!m.stem.empty()&&m.stem!="music"&&m.stem!="animals"&&m.stem!="sea"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
  music(m);animals(m);ocean(m);
  HighPass left,right;double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;int peakFrame=0;
  for(int i=0;i<m.n;i++){
   double t=i*dt,g=newMusicWindow(t),print=gain(PRINT_GAIN_DB)*smooth(t/.008)*smooth((FILM-t)/.62);
   auto &s=m.studio[i];
   s.l=float(left(s.l+g*m.music[i].l+m.world[i].l)*print);
   s.r=float(right(s.r+g*m.music[i].r+m.world[i].r)*print);
   if(i==m.n-1)s.l=s.r=0;
   if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
   double p=max(std::abs(s.l),std::abs(s.r));if(p>peak){peak=p;peakFrame=i;}
   sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
  }
  if(peak>=.94)throw std::runtime_error("Print peak exceeds the margin; revise the source balances before printing.");
  int start=samples(first),count=min(samples(length),m.n-start);
  if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+strerror(errno));
  fprintf(stderr,"A ROOM OF ONE'S OWN / RETURN | %.6f s | %d stereo frames | %zu bytes | baked print gain %+.2f dB\n",duration,count,size_t(count)*8,PRINT_GAIN_DB);
  fprintf(stderr,"sample peak %.6f dBFS at %.6f s | RMS %.6f dBFS | corr %.6f | L/R %.6f dB | DC %.2f dBFS\n",decibel(peak),peakFrame*dt,decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
 }catch(const std::exception&e){fprintf(stderr,"render: %s\n",e.what());return 2;}
 return 0;
}
