#include "preserved_road.hpp"
#include "preserved_nature.hpp"
#include <cerrno>
#include <cstring>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=13.5;
constexpr double ENGINE_BALANCE_DB=0.0;
constexpr double ROAD_BALANCE_DB=-1.5;
struct HighPass {
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*31.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
double number(const char*s){char*end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
void cues(const Picture&p){
    struct Cue{double t;const char*name;};
    const Cue list[]={
        {0,"R close exhaust, W ahead; two engines already working"},{2.5,"R upchange; torque interruption and short bypass"},
        {6,"high distant lens; hear the actual increased distance"},{11,"W rear fender; wet tread and individual inner-wing pings"},
        {13.1,"W rumble bars; eight ridges, front and rear axles"},{17.68,"W closest pass; continuous physical Doppler"},{18.03,"R closest pass"},
        {23.7,"R lifts and brakes after the denied feint"},{25.83,"W first downshift and throttle blip"},{26.82,"W second downshift, short exhaust spit / flame"},
        {30,"wet tyres begin singing through the bend"},{34,"tyre song releases"},{37.4,"W expansion joint"},{37.66,"R expansion joint"},
        {41.2,"cars level; two different intake/exhaust colours"},{42,"tight flank gap; no contact or scrape"},{47.62,"R noses ahead outside"},
        {52.33,"R emergency braking"},{52.67,"W emergency braking"},{56.82,"R stopped, suspension settles"},{57.58,"W stopped"},
        {58,"ground microphone with the toad; engines become distant idles"},{59.91,"large visible puddle drop"},{61.5,"single blunt toad call"},{61.84,"tiny chin bead strikes water"},
        {65.10,"hero first takeoff"},{65.48,"hero first landing"},{67.2,"hero second takeoff"},{67.56,"hero second landing"},
        {70.75,"R first little throttle blip; peak 70.82"},{71.9,"R second throttle blip; peak 71.99"},{73.4,"R gives up and falls back to idle"},
        {74,"crossing revealed; sparse wet feet and separate distant replies"},{75.13,"second toad takeoff 1"},{75.42,"second toad landing 1"},{77.18,"second takeoff 2"},{77.54,"second landing 2"},{80.38,"second takeoff 3"},{80.66,"second landing 3"},
        {86.3,"R lamps dim, relay; ignition off"},{86.4,"R lamp motor starts"},{87.2,"R lids settle"},{88.05,"W lamps dim, relay; ignition off"},{88.15,"W lamp motor starts"},{88.95,"W lids settle"},
        {92,"title; the wet world continues"},{95.35,"one last small croak"},{98,"exclusive end"}
    };
    puts("seconds       sample  cue");for(const auto&q:list)printf("%10.6f %10d  %s\n",p.at(q.t),samples(p.at(q.t)),q.name);
}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!strcmp(argv[1],"--cues")){cues(Picture{argc>2?number(argv[2]):98.});return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=number(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");
        setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="white"&&m.stem!="red"&&m.stem!="engines"&&m.stem!="tires"&&m.stem!="foley"&&m.stem!="toads"&&m.stem!="world"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        for(int id=0;id<2;id++)if(m.use(id?"red":"white")){
            EngineAudio voice(id,duration);acoustics::radiate(m,voice);
        }
        tires(m);roadsideDetails(m);wildlife(m);rain(m);
        room(m.music,m.musicSend,.44,.18);
        room(m.studio,m.foleySend,.27,.20);
        room(m.world,m.worldSend,.35,.13);
        const double time[]={.018,.051,.117,.239},amount[]={.12,.09,.055,.025};
        for(int echo=0;echo<4;echo++){
            int delay=samples(time[echo]);Low l(3400.-echo*520.),r(3200.-echo*470.);
            for(int i=delay;i<m.n;i++)m.music[i].add(l(m.musicSend[i-delay].r)*amount[echo],r(m.musicSend[i-delay].l)*amount[echo]);
        }
        HighPass hpL,hpR;double peak=0,energy=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*98./duration;
            double foreground=gain(-3.8*(rise(57.98,58.02,x)-rise(69.98,70.02,x)));
            double engines=gain(ENGINE_BALANCE_DB)*foreground,road=gain(ROAD_BALANCE_DB);
            double master=gain(PRINT_GAIN_DB)*smooth(t/.005)*smooth((duration-t)/.008);
            auto&s=m.studio[i];s.l=float(hpL(s.l+engines*m.music[i].l+road*m.world[i].l)*master);s.r=float(hpR(s.r+engines*m.music[i].r+road*m.world[i].r)*master);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));energy+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94){fprintf(stderr,"Rejected peak %.2f dBFS.\n",decibel(peak));throw std::runtime_error("Print peak exceeds safety margin; lower PRINT_GAIN_DB.");}
        fprintf(stderr,"RIGHT OF WAY | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(energy/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
