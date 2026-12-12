#include "score.hpp"
#include "world.hpp"
using namespace ford_audio;
int main(int argc,char**argv){
 double duration=argc>1?std::strtod(argv[1],nullptr):FILM;
 if(!std::isfinite(duration)||duration<=0||duration>FILM){std::fprintf(stderr,"usage: ./render 144 [START COUNT_SECONDS]\n");return 2;}
 double start=argc>2?std::strtod(argv[2],nullptr):0.;
 double count=argc>3?std::strtod(argv[3],nullptr):duration-start;
 if(!std::isfinite(start)||!std::isfinite(count)||start<0||count<0||start+count>duration+1.e-7)return 2;
 initialise();Mix m(duration);score(m);world(m);
 const char* stem=std::getenv("SOUND_STEM");double printGain=.848;
 if(const char* g=std::getenv("SOUND_GAIN"))printGain=std::strtod(g,nullptr);
 if(!std::isfinite(printGain)||printGain<=0)return 2;
 auto out=finalMix(m,printGain,stem?stem:"");
 if(!stem)m.writeCues("cues.csv");
 int begin=samples(start),end=std::min(samples(start+count),int(out.size()));
 std::fprintf(stderr,"output %d stereo float32 pairs from %d, sample rate %d, master gain %.6f, cues %zu\n",end-begin,begin,SR,printGain,m.cues.size());
 return std::fwrite(out.data()+begin,sizeof(Stereo),end-begin,stdout)==size_t(end-begin)?0:1;
}
