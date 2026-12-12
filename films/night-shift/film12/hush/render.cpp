#include "composition.hpp"
#include "foley.hpp"
#include "sea.hpp"
#include "ending.hpp"
#include <cerrno>
#include <cstring>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=18.5;
constexpr double MUSIC_BALANCE_DB=0.;
constexpr double WORLD_BALANCE_DB=-2.;
struct HighPass {
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*31*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
inline double number(const char*s){char*end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
inline void cues(){
    struct Cue{double at;const char*text;};
    vector<Cue> q={{5.375,"museum night, quiet observed dog"},{5.94,"guard heel"},{6.30,"gallery switch"},
      {6.77,"guard recedes"},{8.437,"ear perks silently"},{10.92,"hand begins to open"},
      {11.50,"painted hand releases red ball"},{12.18,"first red ball bounce"},{13.08,"second bounce"},
      {12.374+.356*.418,"first rear pad gathers"},{12.374+.356*.971,"white paw settles"},
      {12.73+.53*.338,"first hop of the turn"},{12.73+.53*.976,"pivot settles"},
      {13.589,"first forepaw in play bow"},{13.645,"second forepaw in play bow"},
      {14.50,"dog launches, original tune finds its feet"},{14.657,"rear paw drives the launch"},
      {18,"woven world, match pose 0"},{21.30,"mounted trumpeter"},{24.208333,"ball against shield boss"},{24.708333,"gold braid catches"},{25.041667,"braid breaks"},{29.40,"unravelling ends"},
      {34,"manuscript, match pose 1"},{36.50,"fountain throws ball"},{36.594,"near rim toe splash"},{37.432,"far rim toe splash"},{36.67174,"dog jumps fountain"},{37.44506,"dog lands beyond fountain"},{37.68705,"first stairs"},{40.04,"boy tosses fruit"},{40.76,"boy catches fruit"},{40.61019,"second stairs"},{44.61,"first bird burst"},{46.05,"second bird burst"},{47.10,"near bird passes"},
      {50,"abstract print, match pose 2"},{52.42,"ball hits lever"},{52.62,"dog skids"},{53.19,"giant wrong red disc lands"},{55.167,"first curious sniff"},{55.75,"second curious sniff"},{56.08,"real ball pops free"},{56.46,"dog restarts"},{57.27,"world rotates upside down"},{58.16,"dog airborne"},{59.10,"dog lands inverted"},{60.94,"world turns right way up"},
      {66,"woodblock sea, match pose 3"},{66.83861,"ball on basalt"},{67.25,"dog leaves rock"},{68.704444,"dog lands on first wave"},{71.253333,"first curl leap"},{72.26,"second wave contact"},{73.475556,"last launch"},{74.12,"ball enters sea"},{74.80,"dog dives"},{78.42,"surface wash"},{79.10,"empty shore suspense"},{81.50,"wet dog returns with ball"},
      {86,"home, match pose 4"},{88,"shake begins"},{91.50,"shake ends"},{92.36,"first small wet step toward hand"},{94.50,"ball restored to hand; tune resolves"},{96,"morning, gallery opens"},{96.34,"daylight latch"},{96.80,"distant morning birds"},{97.31,"original small tail tick"},{98.09,"second distant bird"},
      {fetchending::atframe(2389),"child's hand reopens"},{fetchending::atframe(2423),"ball release"},{101.625,"first bounce: opening ball character"},{102.,"ear flick and glance"},{fetchending::atframe(2461),"second bounce, softer"},{103.125,"tiny tap into roll"},{103.5,"muffled white paw STOP"},{104.125,"look to hand, unvoiced sigh"},{104.875,"draw ball in on rug"},{fetchending::atframe(2543),"ball safely drawn in"},{106.75,"chin rests on paws"},{fetchending::atframe(2570),"ear settles"},{107.38,"quiet sleeping breath"},{fetchending::atframe(2617),"one contented tail thump"},{110,"engraved nameplate, original theme"},{112.875,"brass bead detaches, no floor impact"},{112.90,"original final musical point"},{114,"exclusive end"}};
    for(int foot=0;foot<4;foot++)for(const tide::Step& step:tide::prints().path[foot]){
        if(step.a<tide::home||step.a>=20.)continue;
        Surface floor=contact::returningSurface(step);
        const char* fore=floor==Sand?"forepaw on sand":floor==Rug?"forepaw on rug":"forepaw on gilt";
        const char* rear=floor==Sand?"hind paw on sand":floor==Rug?"hind paw on rug":"hind paw on gilt";
        q.push_back({66.+step.a,foot<2?fore:rear});
    }
    std::stable_sort(q.begin(),q.end(),[](Cue a,Cue b){return a.at<b.at;});
    puts("screen sec     sample  cue");
    for(auto c:q){
        // Only the camera cuts into the ear close-up. The sound of
        // the guard continues in the gallery until the hand arrives.
        double screen=c.at-(c.at<193./24.?129./24.:c.at<9.?156./24.:204./24.);
        printf("%10.6f %10d  %s\n",screen,samples(screen),c.text);
    }
}
inline void spaces(Mix&m){
    struct Space{double a,b,t60,level;};
    const Space roomList[]={{0,18,.93,.29},{18,34,.20,.13},{34,50,.61,.23},{50,66,.24,.14},{66,86,.48,.15},{86,114,.98,.30}};
    for(auto x:roomList)room(m.studio,m.foleySend,x.t60,x.level,false,m.picture.at(x.a),m.picture.at(x.b));
    room(m.world,m.worldSend,.56,.14,true);
    room(m.music,m.musicSend,.68,.23);
}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!strcmp(argv[1],"--cues")){cues();return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues");
        double screen=number(argv[1]);
        if(samples(screen)!=5064000)throw std::runtime_error("Use the 105.5 second gallery edit.");
        constexpr double duration=114.;
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(screen)-start;
        if(start>samples(screen))throw std::runtime_error("Offset beyond film.");
        setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="foley"&&m.stem!="world"&&m.stem!="effects"&&m.stem!="ball"&&m.stem!="paws"&&m.stem!="museum"&&m.stem!="dog"&&m.stem!="weave"&&m.stem!="garden"&&m.stem!="graphic"&&m.stem!="fish"&&m.stem!="sea"&&m.stem!="wind")throw std::runtime_error("Unknown SCORE_STEM.");
        fetchscore::score(m);foley(m);ocean(m);fetchending::pickup(m);spaces(m);
        HighPass left,right;double peak=0,energy=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*114./duration,master=gain(PRINT_GAIN_DB)*smooth(t/.006)*smooth((duration-t)/.008);
            double swell=rise(66,66.08,x)-rise(74.35,74.5,x);
            double crossing=rise(83.35,83.84,x)-rise(84.74,85.28,x);
            double music=gain(MUSIC_BALANCE_DB-2.7*swell-1.65*crossing);
            auto&s=m.studio[i];
            s.l=float(left(s.l+music*m.music[i].l+gain(WORLD_BALANCE_DB)*m.world[i].l)*master);
            s.r=float(right(s.r+music*m.music[i].r+gain(WORLD_BALANCE_DB)*m.world[i].r)*master);
            if(!std::isfinite(s.l)||!std::isfinite(s.r)){fprintf(stderr,"Non-finite sample at %.6f seconds.\n",t);throw std::runtime_error("Non-finite sample.");}
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));energy+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94){fprintf(stderr,"Rejected peak %.2f dBFS.\n",decibel(peak));throw std::runtime_error("Print peak exceeds safety margin; lower PRINT_GAIN_DB.");}
        fprintf(stderr,"FETCH — SCORE BEFORE EDIT | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(energy/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        // Preserve the last heel, the switch and the room reverberation.
        // Its tail bridges the eye cut. Cross to the original hand through
        // the natural pause, long before the first ball or bow transient.
        // At 2.300 s both score and actor live on the later clock.
        const int length=samples(screen);
        for(int i=0;i<length;++i){
            if(i>=110400){m.studio[i]=m.studio[i+408000];continue;}
            double q=smooth((i-94560)/15840.), envelope=smooth(i/1728.);
            auto a=m.studio[i+258000], b=m.studio[i+408000];
            m.studio[i].l=float(((1.-q)*a.l+q*b.l)*envelope);
            m.studio[i].r=float(((1.-q)*a.r+q*b.r)*envelope);
        }
        fprintf(stderr,"Cut length %.6f s, %d stereo pairs, 204 frames removed.\n",screen,length);
        count=min(count,length-start);
        if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}return 0;
}
