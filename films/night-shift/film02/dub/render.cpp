// The archived original is a source dependency. Keep its main available for
// reference but do not execute it or any external process from this renderer.
#define main original_program_main
#include "original/render.cpp"
#undef main
#include "finale.hpp"

constexpr double DURATION=97.;
constexpr int ORIGINAL_SECONDS=78;
constexpr double FIRST_NEW=75.,TITLE_AT=94.;

Track originalPrint(){
    Mix m(ORIGINAL_SECONDS);
    // Clock did not exist in the first edition.
    if(m.stem=="clock")return std::move(m.effects);
    music(m);acousticRoom(m);effects(m);HighPass left,right;
    for(int i=0;i<m.n;i++){
        const double t=i*dt,x=t*78./ORIGINAL_SECONDS;
        const double halt=1.-rise(5.98,6.10,x)+rise(16.98,17.22,x);
        const double sensor=1.-rise(19.94,20.15,x)+rise(27.08,27.30,x);
        const double perfect=1.-rise(33.17,33.65,x)+rise(61.25,61.46,x);
        const double lift=1.-rise(67.25,67.72,x)+rise(74.97,75.,x);
        const double score=halt*sensor*perfect*lift;
        const double print=gain(PRINT_GAIN_DB)*smooth(t/.009)*smooth((ORIGINAL_SECONDS-t)/.23);
        auto &s=m.effects[i];
        s.l=float(left(s.l+score*m.music[i].l)*print);
        s.r=float(right(s.r+score*m.music[i].r)*print);
    }
    return std::move(m.effects);
}

void epilogueCues(){
    puts("requested    seconds     frame     sample  cue");
    auto row=[](double requested,const char*label,bool exact=false){double s=exact?requested:frame(requested);printf("%8.3f  %10.6f  %7d  %9d  %s\n",requested,s,int(std::lround(s*24)),samples(s),label);};
    row(75.,"morning chapter card / original title withheld");
    row(75.5,"hairline travel-clock tick 1");row(76.5,"hairline travel-clock tick 2");row(77.5,"firmer final clock tick / seven AM");
    row(78.417,"motor and whisker glide");row(78.833,"first bristle contact / begin leaf placement");row(79.750,"placement ends / retract");row(80.250,"retraction ends");
    row(81.250,"one corrective tap");row(81.458,"whisker spring returns");row(81.833,"close-up quiet");
    row(82.,"crane begins / no camera sound");row(82.292,"machine pivot");row(83.417,"rolling along carpet fringe");row(84.5,"score opens out");
    row(87.167,"whole design revealed / musical cadence");row(87.625,"wheel brake");row(88.458,"quarter turn complete / lamp off");row(89.,"inspection / utter stillness");
    row(89.458,"rogue leaf enters");row(90.5,"amber relay ON");row(92.5,"papery seating");row(92.625,"tiny stem tick");row(93.167,"amber relay OFF");
    row(94.,"original title button, shifted intact by 19 seconds");row(95.7,"original title dot",true);row(97.,"exclusive endpoint");
}

int main(int argc,char **argv){
    static_assert(sizeof(Stereo)==8 && sizeof(float)==4,"float32 stereo required");
    try{
        if(argc>=2&&!std::strcmp(argv[1],"--cues")){epilogueCues();return 0;}
        if(argc<2||argc>4)throw std::runtime_error("Usage: ./render 97.000000 [START [LENGTH]] or ./render --cues");
        const double duration=number(argv[1]);
        if(std::abs(duration-DURATION)>.0000001)throw std::runtime_error("AUTOMATIC epilogue is locked to 97.000000 seconds; do not stretch its cues.");
        const int start=argc>2?samples(number(argv[2])):0;
        int count=argc>3?samples(number(argv[3])):samples(duration)-start;
        if(start>samples(duration))throw std::runtime_error("Offset beyond film.");
        setup();Mix m(duration);
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="machine"&&m.stem!="doors"&&m.stem!="leaves"&&m.stem!="effects"&&m.stem!="clock")throw std::runtime_error("Unknown SCORE_STEM.");
        auto original=originalPrint();
        epilogueMusic(m);EpilogueFoley f(m);f.perform();acousticRoom(m);
        HighPass left,right;
        double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            const double t=i*dt;
            const double score=1.-rise(88.58,88.96,t);
            auto &s=m.effects[i];
            s.l=float(left(s.l+score*m.music[i].l)*gain(PRINT_GAIN_DB));
            s.r=float(right(s.r+score*m.music[i].r)*gain(PRINT_GAIN_DB));
            if(i<samples(FIRST_NEW))s=original[i];
            if(i>=samples(TITLE_AT))s=original[i-samples(TITLE_AT-FIRST_NEW)];
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds safety margin.");
        fprintf(stderr,"AUTOMATIC — following morning | %.6f s | %d stereo frames | %d bytes | integrated print gain %+.2f dB\n",duration,m.n,m.n*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.2f dBFS | RMS %.2f dBFS | corr %.4f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        count=min(count,m.n-start);
        if(fwrite(m.effects.data()+start,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception &e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
