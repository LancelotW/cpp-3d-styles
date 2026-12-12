#include "preserved_music.hpp"
#include "preserved_world.hpp"
#include "preserved_pressure.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=14.8;
constexpr double SCORE_BALANCE_DB=-6.0;
constexpr double PRESSURE_BALANCE_DB=0.0;

static double number(const char*s){char*end=nullptr;errno=0;double x=std::strtod(s,&end);if(errno||!end||*end||!std::isfinite(x))throw std::runtime_error("Invalid numeric argument");return x;}
static void cueList(){
 struct C{double t;const char*name;};const C cue[]={
 {.06,"linen close to the pressed dough"},{2.20,"bronze torque"},{2.28,"first wet separation"},{2.64,"second small tug"},{3.03,"stamp clears the bread"},{4.65,"stamp out of frame; no impact"},
 {7.58,"rope begins through wooden block"},{8.16,"sail foot first pop"},{8.66,"rope release ends"},{8.91,"sail foot second pop"},{9.22,"sail settles"},
 {15.,"inside the hot oven"},{24.58,"shutter first faint knock"},{24.82,"shutter second faint knock"},{25.71,"awning catches air"},{26.90,"small awning ring touches"},{26.92,"close doves begin"},{28.03,"close flock clears"},{29.68,"last distant wing fleck"},
 {31.90,"peel enters"},{32.75,"wooden peel scrape begins"},{34.12,"scrape ends"},{34.15,"loaf and peel jolt"},{34.27,"hot flour shower"},{34.68,"loaf lifts"},{39.22,"last score resonance has left"},{39.50,"first distant boom"},
 {43.25,"wine ripples; small table strain"},{44.81,"single fly crosses"},{45.86,"one distant dog"},{47.34,"olive leaves"},{47.42,"summit ash visible"},{48.87,"overhead linen flap"},{49.53,"distant flock rises"},{51.91,"distant flock clears"},
 {54.458,"high discharge, visual only; no close crack"},{54.583,"small optical echo"},{57.43,"first close oar enters"},{58.68,"second oar enters"},{59.93,"third oar enters"},{60.60,"merchant sheet snaps taut"},{60.94,"second canvas thud"},
 {67.65,"wine breaks over rim"},{69.28,"potsherd strikes nearby"},{69.46,"grit begins"},{70.33,"grit ends"},
 {71.,"ground-hugging front"},{72.542,"pale optical discharge"},{73.10,"front clears back of town"},{76.208,"harder distant flash"},{76.375,"second distant flash"},{76.60,"front crosses roofs"},{78.30,"arcades and last lights disappear"},{79.80,"front enters sea"},
 {80.,"cut inside; exterior pressure muffles"},{81.61,"cup begins sliding"},{82.05,"oil lamp extinguishes"},{83.40,"complete obscurity"},{85.,"carbonised surface resolves in ash"},{90.,"optical reflection; room perspective changes without impact"},
 {94.62,"modern footsteps begin"},{96.76,"child's shoe contacts marble"},{96.80,"one rubber-sole squeak / passing glass reflection"},{104.,"group has fallen quiet"},
 {106.50,"caption: a loaf survived"},{111.20,"caption: name of an enslaved man"},{118.,"real silence begins with the name close-up"},{123.45,"Celer appears in silence"},{128.40,"the same first separation is remembered alone"},{128.76,"remembered smaller tug"},{129.15,"remembered stamp clears"},{132.,"exclusive end"}};
 std::printf("seconds       sample  cue\n");for(auto&q:cue)std::printf("%10.6f %10d  %s\n",q.t,samples(q.t),q.name);
}

int main(int argc,char**argv){
 try{
  setup();if(argc>1&&std::string(argv[1])=="--cues"){cueList();return 0;}
  double duration=argc>1?number(argv[1]):132.;if(duration<=0||duration>180)throw std::runtime_error("Duration must be positive and at most 180 seconds");
  double start=argc>2?number(argv[2]):0,length=argc>3?number(argv[3]):duration-start;
  if(start<0||length<0||start+length>duration+1e-7)throw std::runtime_error("Excerpt outside the requested duration");
  Mix m(duration);
  if(!m.stem.empty()&&m.stem!="score"&&m.stem!="close"&&m.stem!="world"&&m.stem!="pressure"&&m.stem!="museum"&&m.stem!="memory"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM");
  compose(m);bread(m);ordinaryWorld(m);eruption(m);
  early(m.score,m.scoreSend,.66);space(m.score,m.scoreSend,.79,.66);
  early(m.close,m.closeSend,.72);space(m.close,m.closeSend,.46,.68);
  early(m.museum,m.museumSend,.82,true);space(m.museum,m.museumSend,2.12,1.00,true);
  Low pressureL(4500.),pressureR(4500.),dcL(22.),dcR(22.);
  double peak=0,sum=0,ll=0,rr=0,lr=0,dc=0;int peakSample=0;
  int silence=samples(m.at(cues::silence)),memory=samples(m.at(cues::memory)),scoreEnd=samples(m.at(39.22)),pressureEnd=samples(m.at(90.));
  double print=gain(PRINT_GAIN_DB),scoreGain=gain(SCORE_BALANCE_DB),pressureGain=gain(PRESSURE_BALANCE_DB);
  for(int i=0;i<m.n;i++){
   double t=m.nominal(i*dt),inside=rise(64.97,65.03,t)*(1-rise(70.97,71.03,t));
   double finalRoom=rise(79.97,80.03,t)*(1-rise(81.0,82.14,t));
   double cutoff=4500.*(1-.89*inside)*(1-.94*finalRoom);
   cutoff*=1.-.95*rise(84.5,89.8,t);cutoff=max(73.,cutoff);
   pressureL.set(cutoff);pressureR.set(cutoff);
   double pl=pressureL(m.pressure[i].l),pr=pressureR(m.pressure[i].r);
   double perspective=(1.-.27*inside)*(1.-.53*finalRoom)*(1.-rise(87.1,90.,t));
   double scoreGate=i>=scoreEnd?0.:1.-rise(38.94,39.22,t);
   if(i>=pressureEnd)pl=pr=0;
   double l=0,r=0;
   if(i<silence){
    if(m.use("score")){l+=m.score[i].l*scoreGain*scoreGate;r+=m.score[i].r*scoreGain*scoreGate;}
    if(m.use("close")){l+=m.close[i].l;r+=m.close[i].r;}
    if(m.use("world")){l+=m.world[i].l;r+=m.world[i].r;}
    if(m.use("pressure")){l+=pl*pressureGain*perspective;r+=pr*pressureGain*perspective;}
    if(m.use("museum")){l+=m.museum[i].l;r+=m.museum[i].r;}
   }
   if(m.use("memory")){l+=m.memory[i].l;r+=m.memory[i].r;}
   if(i==silence){dcL.y=0;dcR.y=0;}
   l-=dcL(l);r-=dcR(r);double edge=smooth(i/double(samples(.003)))*smooth((m.n-1-i)/double(samples(.004)));
   l*=print*edge;r*=print*edge;
   // This interval is actual digital silence, not merely a quiet noise floor.
   if(i>=silence&&i<memory)l=r=0;
   if(!std::isfinite(l)||!std::isfinite(r))throw std::runtime_error("Nonfinite audio");
   m.close[i]={float(l),float(r)};double a=max(std::abs(l),std::abs(r));if(a>peak){peak=a;peakSample=i;}sum+=l*l+r*r;ll+=l*l;rr+=r*r;lr+=l*r;dc+=l+r;
  }
  if(peak>=1.)throw std::runtime_error("Master overload: reduce the baked source gain before printing");
  int first=samples(start),count=samples(length);if(first+count>m.n)count=m.n-first;
  if(std::fwrite(m.close.data()+first,sizeof(Stereo),count,stdout)!=size_t(count)||std::fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
  std::fprintf(stderr,"BREAD | %.6f s | %d stereo pairs | %zu bytes | baked print gain %+.2f dB | score balance %+.2f dB | pressure balance %+.2f dB\n",duration,count,size_t(count)*sizeof(Stereo),PRINT_GAIN_DB,SCORE_BALANCE_DB,PRESSURE_BALANCE_DB);
  std::fprintf(stderr,"sample peak %.2f dBFS at %.6f s | RMS %.2f dBFS | correlation %.5f | L/R %.3f dB | DC %.2f dBFS\n",db(peak),peakSample*dt,db(sqrt(sum/(2*m.n))),lr/sqrt(ll*rr+1e-300),10*log10((ll+1e-300)/(rr+1e-300)),db(std::abs(dc)/(2*m.n)));
 }catch(const std::exception&e){std::fprintf(stderr,"render: %s\n",e.what());return 1;}
 return 0;
}
