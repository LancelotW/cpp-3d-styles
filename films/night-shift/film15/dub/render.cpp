#include "score.hpp"
#include "world.hpp"
#include "eye.hpp"
#include <cerrno>
#include <cstring>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=15.5;
constexpr double BOW_BALANCE_DB=4.9,FLUTE_BALANCE_DB=1.94,WOOD_BALANCE_DB=-1.23;
static double number(const char*s){char*end=nullptr;errno=0;double x=strtod(s,&end);if(errno||!end||*end||!std::isfinite(x))throw std::runtime_error("Invalid numeric argument");return x;}
// Long releases are part of each player's sound. Ease the whole room
// away only when the image calls for the water alone.
static double musicWindow(double t){
 constexpr double clear[][4]={
   {12.34,13.12,16.83,17.51}, {51.13,51.97,60.90,61.74},
   {73.03,73.87,76.48,77.13}, {94.51,95.53,98.52,99.04},
   {126.02,126.69,127.61,128.16}, {137.35,138.21,139.45,139.81},
   {159.18,160.15,161.04,161.67}, {173.67,174.36,176.15,176.51}
 };
 for(auto &q:clear)if(t>q[0]&&t<q[3])
  return 1.-rise(q[0],q[1],t)*(1.-rise(q[2],q[3],t));
 return 1.-rise(183.0,183.92,t);
}

// Deep-water photography and sound cues share the pre-insert clock.
// The separate performance for the eye is spliced at sample 816000.
static Track oceanPrint(double duration){
 Score notes=composition();
  Mix m(duration);
  if(!m.stem.empty()&&m.stem!="bow"&&m.stem!="flute"&&m.stem!="wood"&&m.stem!="water"&&m.stem!="weight"&&m.stem!="life"&&m.stem!="music"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM");
  if(m.use("bow")||m.use("flute")||m.use("wood"))score(m,notes);
  if(m.use("water")||m.use("life")||m.use("weight"))filmWorld(m);
  if(m.use("bow"))room(m.bow,m.bowSend,2.92,.74);
  if(m.use("flute"))room(m.flute,m.fluteSend,3.17,.84);
  if(m.use("wood"))room(m.wood,m.woodSend,3.27,.969);
  std::array<Low,12>dc={Low(12.),Low(12.),Low(12.),Low(12.),Low(12.),Low(12.),Low(14.),Low(14.),Low(10.),Low(10.),Low(18.),Low(18.)};
  Track*tracks[]={&m.bow,&m.flute,&m.wood,&m.water,&m.weight,&m.life};
  const char*names[]={"bow","flute","wood","water","weight","life"};
  double balance[]={gain(BOW_BALANCE_DB),gain(FLUTE_BALANCE_DB),gain(WOOD_BALANCE_DB),1,1,1};
  const double print=gain(PRINT_GAIN_DB);
  for(int i=0;i<m.count;i++){
   double t=m.nominal(i*DT),music=musicWindow(t),l=0,r=0;
   for(int k=0;k<6;k++){
    double a=(*tracks[k])[i].l,b=(*tracks[k])[i].r;a-=dc[2*k](a);b-=dc[2*k+1](b);
    if(m.use(names[k])){
     double v=balance[k]*(k<3?music:1.);
     l+=v*a;r+=v*b;
    }
   }
   double edge=smooth(i/double(frames(.003)))*(1-rise(185.30,186.,t));l*=print*edge;r*=print*edge;
   if(i==m.count-1)l=r=0;
   if(!std::isfinite(l)||!std::isfinite(r))throw std::runtime_error("Nonfinite PCM");
   m.life[i]={float(l),float(r)};
  }
  return std::move(m.life);
}

static double recutTime(double t){return t<INSERT_AT?t:t+INSERT_LENGTH;}
static void notesForRecut(){
 Score s=composition();for(auto&n:s.notes)n.at=recutTime(n.at);
 s.b(INSERT_AT+.72,43,6.55,.14,"eye / an almost unheld G",-.10);
 std::stable_sort(s.notes.begin(),s.notes.end(),[](const Note&a,const Note&b){return a.at<b.at;});printScore(s);
}
static void cuesForRecut(){
 auto cues=worldCues();for(auto&q:cues)q.at=recutTime(q.at);
 cues.push_back({"near water at the last living eye",WorldKind::Pressure,17.10,3.80,.00120,-.08,.02,.78,0});
 cues.push_back({"the closed eye slips downward",WorldKind::Pressure,24.38,2.62,.00102,.06,-.015,.71,0});
 std::stable_sort(cues.begin(),cues.end(),[](const WorldCue&a,const WorldCue&b){return a.at<b.at;});
 std::puts("time_seconds,length_seconds,kind,pre_master_peak,pan_from,pan_to,cue");
 for(const auto&q:cues)std::printf("%.6f,%.6f,%s,%.9f,%.6f,%.6f,%s\n",q.at,q.length,kindName(q.kind),q.peak,q.pan0,q.pan1,q.name);
}
int main(int argc,char**argv){
 try{
  initialise();
  if(argc>1&&std::string(argv[1])=="--notes"){notesForRecut();return 0;}
  if(argc>1&&std::string(argv[1])=="--cues"){cuesForRecut();return 0;}
  if(argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]]");
  double duration=argc>1?number(argv[1]):RECUT_FILM;
  if(duration<=0||duration>240||frames(duration)<1)throw std::runtime_error("Duration must contain a sample and be at most 240 seconds");
  double start=argc>2?number(argv[2]):0,length=argc>3?number(argv[3]):duration-start;
  if(start<0||length<0||start+length>duration+1e-7)throw std::runtime_error("Excerpt outside requested duration");
  double scale=duration/RECUT_FILM;
  Track original=oceanPrint(FILM*scale);
  std::string stem;if(const char*s=getenv("SCORE_STEM"))stem=s;
  Track inserted=lastEye(scale,stem),out(frames(duration));
  int cut=frames(INSERT_AT*scale),added=frames(INSERT_LENGTH*scale);
  std::copy_n(original.begin(),std::min(cut,int(original.size())),out.begin());
  for(int i=0;i<added&&cut+i<int(out.size());i++)out[cut+i]=inserted[i];
  for(int i=cut;i<int(original.size())&&i+added<int(out.size());i++)out[i+added]=original[i];
  // Match the virtually silent cut boundaries within the added shot only.
  const int join=std::max(1,frames(.008*scale));
  if(cut>0&&cut<int(original.size()))for(int i=0;i<std::min(join,added);i++){
   double e=1.-smooth(i/double(join));out[cut+i].add(original[cut-1].l*e,original[cut-1].r*e);
   int j=cut+added-1-i;if(j>=cut)out[j].add(original[cut].l*e,original[cut].r*e);
  }
  double peak=0,sum=0,ll=0,rr=0,lr=0,sl=0,sr=0;int peakFrame=0;
  for(int i=0;i<int(out.size());i++){
   double l=out[i].l,r=out[i].r;if(!std::isfinite(l)||!std::isfinite(r))throw std::runtime_error("Nonfinite PCM");
   double p=std::max(std::abs(l),std::abs(r));if(p>peak){peak=p;peakFrame=i;}
   sum+=l*l+r*r;ll+=l*l;rr+=r*r;lr+=l*r;sl+=l;sr+=r;
  }
  if(peak>=1.)throw std::runtime_error("Master overload");
  int first=frames(start),count=std::min(frames(length),int(out.size())-first);
  if(fwrite(out.data()+first,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+strerror(errno));
  fprintf(stderr,"WHALE FALL / RETURNING CURRENT | %.6f seconds | %d stereo pairs | %zu bytes | baked print gain %+.2f dB\n",duration,count,size_t(count)*8,PRINT_GAIN_DB);
  fprintf(stderr,"peak %.3f dBFS at %.6f | RMS %.3f dBFS | correlation %.5f | L/R %.4f dB | DC L %.2f R %.2f dBFS\n",decibels(peak),peakFrame*DT,decibels(sqrt(sum/(2*out.size()))),lr/sqrt(ll*rr+1e-300),10*log10((ll+1e-300)/(rr+1e-300)),decibels(std::abs(sl)/out.size()),decibels(std::abs(sr)/out.size()));
 }catch(const std::exception&e){fprintf(stderr,"render: %s\n",e.what());return 1;}
 return 0;
}
