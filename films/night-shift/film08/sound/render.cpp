#include "composition.hpp"
#include "cellophane.hpp"
#include "hall.hpp"
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>

constexpr double PRINT_GAIN_DB=13.1;
constexpr double MUSIC_BALANCE_DB=-4.0;
constexpr double WRAPPER_BALANCE_DB=3.0;
constexpr double APPLAUSE_BALANCE_DB=12.0;
struct HighPass{
    double a,b,c,z1=0,z2=0;
    HighPass(){double w=tau*33.*dt,k=sin(w)*.707106781;a=(1+cos(w))*.5/(1+k);b=2*cos(w)/(1+k);c=(1-k)/(1+k);}
    double operator()(double x){double y=a*x+z1;z1=z2+b*y-2*a*x;z2=a*x-c*y;return y;}
};
double number(const char*s){char*end=nullptr;double x=strtod(s,&end);if(!*s||!end||*end||!std::isfinite(x)||x<0)throw std::runtime_error("Invalid time.");return x;}
void cues(const Picture&p){
    struct Cue{double t;const char*s;};
    const Cue c[]={
        {0,"G-major waltz; 120 bpm; four bars"},{6,"absolute orchestra and hall stop"},
        {6.48,"right glove starts twist"},{6.58,"first KRRIP begins"},{6.87,"first KRRIP ends"},{7.13,"second crack"},{8.86,"timid protesting tick"},
        {14,"same waltz restarts"},{14.52,"short chrrrip 1"},{15,"short chrrrip 2"},{15.5,"short chrrrip 3"},{16.5,"absolute second stop"},{16.67,"fat slip begins"},{16.98,"slip ends"},
        {22.4,"long palm crush begins"},{23.5,"crush completely dies"},{25.36,"insolent last tip tick"},
        {30.8,"baton points into box (silent)"},{34.75,"soft silk slide begins"},{35.5,"silk slide ends"},{36.4,"solemn nod (silent)"},
        {40,"unaccompanied wrapper cadenza; 120 bpm"},{46,"orchestra joins; 180 bpm"},
        {51.2,"virtuoso trill begins"},{52.4,"trill ends"},{52.666666667,"final sheet SNAP; release f64"},
        {53.333333333,"soft sweet landing; orchestra stops for glass tap"},{53.6,"last glassy sweet tap"},{54,"huge concluding G-major chord"},{54.72,"bowing ends; resonant tail"},
        {56.3,"first applause rustle"},{57.1,"maestro bows to soloist"},{59.1,"wide hall / ovation"},{61,"applause fully gone"},
        {63.74,"large bag crinkles"},{66.2,"wrist collapses (silent)"},{67.166666667,"offscreen ominous CRUMP"},{68,"hard cut to title"},{70.25,"small offbeat crinkle and discreet pizzicato punctuation"},{72,"exclusive end"}
    };
    vector<Cue> chronological(std::begin(c),std::end(c));
    for(double t:ConcertoScore::wrapperSolo)chronological.push_back({t,"solo wrapper gesture"});
    for(double t:ConcertoScore::releaseAttacks)chronological.push_back({t,"release quarter-note attack"});
    for(double t:ConcertoScore::trillAccents)chronological.push_back({t,"primary trill accent"});
    std::stable_sort(chronological.begin(),chronological.end(),[](const Cue&a,const Cue&b){return a.t<b.t;});
    puts("seconds       sample  cue");
    for(const auto&q:chronological)printf("%10.6f %10d  %s\n",p.at(q.t),samples(p.at(q.t)),q.s);
}
int main(int argc,char**argv){
    static_assert(sizeof(Stereo)==8&&sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!strcmp(argv[1],"--cues")){cues(Picture{argc>2?number(argv[2]):72.});return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render DURATION [START [LENGTH]] or ./render --cues [DURATION]");
        double duration=number(argv[1]);if(duration<1||duration>600)throw std::runtime_error("Duration must be 1 to 600 seconds.");
        int start=argc>2?samples(number(argv[2])):0,count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="wrapper"&&m.stem!="applause"&&m.stem!="effects")throw std::runtime_error("Unknown SCORE_STEM.");
        compose(m);wrapper(m);applause(m);
        room(m.music,m.musicSend,1.45,.78);
        room(m.studio,m.foleySend,.51,.34);
        room(m.world,m.worldSend,1.72,1.35);
        const double musicDelay[]={.027,.059,.103},musicAmount[]={.50,.35,.20};
        const double hallDelay[]={.031,.057,.089},hallAmount[]={.50,.35,.22};
        for(int e=0;e<3;e++){
            Low ml(4800.-e*570.),mr(4600.-e*530.),hl(3900.-e*450.),hr(3700.-e*410.);
            int md=samples(musicDelay[e]),hd=samples(hallDelay[e]);
            for(int i=0;i<m.n;i++){
                if(i>=md){const auto&s=m.musicSend[i-md];m.music[i].add(ml(s.r)*musicAmount[e],mr(s.l)*musicAmount[e]);}
                if(i>=hd){const auto&s=m.worldSend[i-hd];m.world[i].add(hl(s.r)*hallAmount[e],hr(s.l)*hallAmount[e]);}
            }
        }
        HighPass left,right;double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            double t=i*dt,x=t*72./duration;
            double music=gain(MUSIC_BALANCE_DB)*(1.-rise(5.996,6.,x)+rise(13.996,14.,x))
                *(1.-rise(16.496,16.5,x)+rise(45.996,46.,x))
                *(1.-rise(53.328,53.333333333,x)+rise(53.997,54.,x));
            music*=gain(-1.8*(rise(45.98,46.,x)-rise(53.98,54.,x)));
            double hall=gain(APPLAUSE_BALANCE_DB)*(.45+.55*rise(56.30,57.25,x))*(1.-rise(60.70,61.,x));
            // The box remains close to our ear: when the orchestra joins,
            // cellophane is the soloist, not a buried percussion effect.
            double solo=4.5*(rise(14.47,14.51,x)-rise(16.47,16.50,x))
                       +6.0*(rise(45.97,46.,x)-rise(52.88,53.08,x));
            double foil=gain(WRAPPER_BALANCE_DB+solo)*(1.-rise(67.996,68.,x)+rise(70.246,70.25,x));
            double print=gain(PRINT_GAIN_DB)*smooth(t/.003)*smooth((duration-t)/.006);
            auto&s=m.studio[i];s.l=float(left(foil*s.l+music*m.music[i].l+hall*m.world[i].l)*print);s.r=float(right(foil*s.r+music*m.music[i].r+hall*m.world[i].r)*print);
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94){fprintf(stderr,"Rejected sample peak %.2f dBFS before encoding.\n",decibel(peak));throw std::runtime_error("Print peak exceeds safety margin; lower PRINT_GAIN_DB.");}
        fprintf(stderr,"CONCERTO FOR CELLOPHANE | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.studio.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception&e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
