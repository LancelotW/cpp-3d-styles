#include "previous.hpp"
#include "sun.hpp"
#include "desperation.hpp"
#include "traction.hpp"

constexpr double DURATION=117.;

void currentCues(){
    puts("seconds       frame       sample  cue");
    auto row=[](double t,const char* cue){printf("%10.6f  %7d  %11d  %s\n",t,int(std::llround(t*24)),samples(t),cue);};
    row(0,"polishing drum and lobby band");
    row(20.083333,"sensor and latch");
    row(41.09,"four reaches begin");
    row(45.75,"sensor and latch again");
    row(57.25,"new mechanical desperation");
    row(57.55,"loaded motor cough and stalled brush");
    row(57.93,"rind against the lens");
    row(58.44,"one feeble brush tooth");
    row(58.63,"first apprehensive gear look");
    row(59.04,"second apprehensive gear look");
    row(59.70,"gathers himself");
    row(60.04,"brushes gather torque");
    row(60.45,"advances into the patch");
    row(60.750,"brush flick 1");
    row(61.+2./24.,"brush flick 2");
    row(61.375,"brush flick 3");
    row(61.65,"sharp brake");
    row(61.96,"works backward");
    row(62.92,"gentle stop");
    row(last_try::up,"proud lamp lift");
    row(last_try::land,"returned red leaf lands");
    row(last_try::feel,"the whisker starts out by habit");
    row(64.92,"leaf stem drops");
    row(last_try::give,"whisker pulls back");
    row(last_try::catchAgain,"the spindle starts to lift");
    row(last_try::lose,"first sag");
    row(last_try::slip,"second sag");
    row(last_try::bottom,"suspension catches");
    row(last_try::dark,"filament relay off");
    row(67.25,"old 59.25 resumes, shifted by 8 seconds");
    row(83,"GLINT / lamp already on");
    row(glintFrame(29),"passing reflection / no physical impact");
    row(glintFrame(76),"maple slides across bronze");
    row(glintFrame(84),"light leaf/brass contact");
    row(purposeFrame(30),"positive lamp relay");
    row(purposeFrame(45),"lift relay");
    row(purposeFrame(46),"lift doors begin opening");
    row(purposeFrame(50),"reaches back for his red passenger");
    row(purposeFrame(62),"quiet leaf contact / held through departure");
    row(purposeFrame(69),"lift doors fully open");
    row(startFrame(7),"first deliberate leaf stroke");
    row(startFrame(27),"second deliberate leaf stroke");
    row(startFrame(50),"third deliberate leaf stroke");
    row(startFrame(62),"small corrective tap");
    row(93,"sunset / waltz downbeat");
    row(overtimeFrame(40),"blue evening / waltz downbeat");
    row(overtimeFrame(80),"lamplight / waltz downbeat");
    row(98,"old 78 PLACE resumes, shifted by 20 seconds");
    row(104.5,"unchanged carpet reveal phrase");
    row(114,"unchanged title button");
    row(115.7,"unchanged title dot");
    row(117,"exclusive endpoint");
}

int main(int argc,char** argv){
    static_assert(sizeof(float)==4&&sizeof(Stereo)==8,"Interleaved f32 stereo required.");
    try{
        if(argc==2&&!std::strcmp(argv[1],"--cues")){currentCues();return 0;}
        if(argc!=2&&argc!=4)throw std::runtime_error("Usage: ./render 117 [START LENGTH] or ./render --cues");
        const double duration=number(argv[1]);
        if(std::abs(duration-DURATION)>1e-8)throw std::runtime_error("AUTOMATIC is exactly 117 seconds; do not stretch its clocks.");
        const double start=argc==4?number(argv[2]):0.;
        const double length=argc==4?number(argv[3]):duration;
        if(length<=0||start+length>duration+1e-8)throw std::runtime_error("Invalid excerpt range.");
        const int first=samples(start),count=samples(length);
        if(first+count>samples(duration))throw std::runtime_error("Excerpt exceeds the sample clock.");
        setup();
        auto previous=previousPrint();
        Mix m(duration);m.picture.duration=78.;
        if(!m.stem.empty()&&m.stem!="music"&&m.stem!="machine"&&m.stem!="doors"&&m.stem!="leaves"&&m.stem!="effects"&&m.stem!="clock"&&m.stem!="traction")throw std::runtime_error("Unknown SCORE_STEM.");
        desperation(m);SunFoley f(m);f.perform();sunMusic(m);acousticRoom(m);
        HighPass left,right;
        double peak=0,sum=0,ll=0,rr=0,lr=0,dl=0,dr=0;
        for(int i=0;i<m.n;i++){
            const double t=i*dt;
            const double score=1.-rise(97.79,97.97,t);
            auto &s=m.effects[i];
            s.l=float(left(s.l+score*m.music[i].l)*gain(PRINT_GAIN_DB));
            s.r=float(right(s.r+score*m.music[i].r)*gain(PRINT_GAIN_DB));
            // Retain the approved cough and its short room returns exactly;
            // the new rind contact and final tooth are separate additions.
            if(i>=samples(57.25)&&i<samples(58.30)){
                s.l+=previous[i].l;s.r+=previous[i].r;
            }
            if(i<samples(57.25))s=previous[i];
            else if(i>=samples(67.25)&&i<samples(83.))s=previous[i-samples(8.)];
            else if(i>=samples(98.))s=previous[i-samples(20.)];
        }
        finishMechanisms(m);
        for(auto &s:m.effects){
            if(!std::isfinite(s.l)||!std::isfinite(s.r))throw std::runtime_error("Non-finite sample.");
            peak=max(peak,double(max(std::abs(s.l),std::abs(s.r))));
            sum+=.5*(sq(s.l)+sq(s.r));ll+=sq(s.l);rr+=sq(s.r);lr+=s.l*s.r;dl+=s.l;dr+=s.r;
        }
        if(peak>=.94)throw std::runtime_error("Print peak exceeds safety margin.");
        fprintf(stderr,"AUTOMATIC - finding the sun | %.6f s | %d stereo frames | %d bytes | print gain %+.2f dB\n",duration,count,count*8,PRINT_GAIN_DB);
        fprintf(stderr,"sample peak %.3f dBFS | RMS %.3f dBFS | correlation %.5f | L/R %.3f dB | DC %.2f dBFS\n",decibel(peak),decibel(sqrt(sum/m.n)),lr/sqrt(max(1e-20,ll*rr)),10*log10(max(1e-20,ll)/max(1e-20,rr)),decibel(max(std::abs(dl),std::abs(dr))/m.n));
        if(fwrite(m.effects.data()+first,sizeof(Stereo),count,stdout)!=size_t(count)||fflush(stdout))throw std::runtime_error(std::string("PCM write failed: ")+std::strerror(errno));
    }catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 2;}
    return 0;
}
