#pragma once
#include <cmath>

// CONCERTO FOR CELLOPHANE — shared picture/sound cadence, 24 fps.
// Original composition: G major, three in a bar. Seconds are absolute.
// Camera units may copy this header into their own unit for self-containment.
namespace OrchestraCadence {
constexpr double duration=72.;
enum class Section { Hush, Overture, Reprise, CellophaneSolo, Brio, FinalChord, TitleButton };
struct Pulse {
    Section section=Section::Hush;
    bool orchestra=false,wrapper=false;
    double bpm=0,quarter=0,phase=0;
    int beat=0,bar=0;
};
inline Pulse pulse(double t){
    Pulse p;double start=0;
    if(t>=0&&t<6){p.section=Section::Overture;p.orchestra=true;p.bpm=120;start=0;}
    else if(t>=14&&t<16.5){p.section=Section::Reprise;p.orchestra=true;p.bpm=120;start=14;}
    else if(t>=40&&t<46){p.section=Section::CellophaneSolo;p.wrapper=true;p.bpm=120;start=40;}
    else if(t>=46&&t<53.333333){p.section=Section::Brio;p.orchestra=true;p.wrapper=true;p.bpm=180;start=46;}
    else if(t>=53.333333&&t<54){p.section=Section::Brio;p.wrapper=true;p.bpm=180;start=46;}
    else if(t>=54&&t<54.72){p.section=Section::FinalChord;p.orchestra=true;p.bpm=180;start=54;}
    else if(t>=70.25&&t<70.55){p.section=Section::TitleButton;p.orchestra=true;p.wrapper=true;p.bpm=120;start=70.25;}
    if(p.bpm>0){p.quarter=(t-start)*p.bpm/60.;p.phase=p.quarter-std::floor(p.quarter);int q=int(std::floor(p.quarter));p.beat=q%3;p.bar=q/3;}
    return p;
}
// Bow attacks in the original four-bar, six-second melody. The brio first
// phrase is this same pattern compressed by 2/3, from 46. Accompanying viola
// and cello stroke quarter notes; the bass weights beat 1 of each bar.
inline constexpr double lead120[]={0,.5,.75,1,1.5,2.25,2.5,3,3.5,3.75,4,4.5,5,5.25,5.5};
inline constexpr double wrapperSolo[]={40,40.5,41,41.5,42.25,42.5,43,43.5,43.75,44,44.5,45,45.5};
inline constexpr double releaseAttacks[]={50,50.333333333,50.666666667,51};
inline constexpr double trillAccents[]={51.208333333,51.375,51.541666667,51.708333333,51.875,52.041666667,52.208333333,52.375};
inline constexpr double harpRises[]={0,3,46,48};
inline constexpr double kettleStrokes[]={46,54};
constexpr double cymbalClash=54.;
constexpr double firstStop=6.,secondStop=16.5;
constexpr double tinyTick=25.36,nod=36.4;
constexpr double trillStart=51.2,trillEnd=52.4;
constexpr double wrapperSnap=52.666666667; // release local frame 64
constexpr double sweetLanding=53.333333333; // release local frame 80
constexpr double sweetTap=53.6; // near release local frame 86
constexpr double finalChord=54.;
constexpr double applauseStart=56.3,bow=57.1,applauseEnd=61.;
constexpr double bagCrinkle=63.74,wristCollapse=66.2,bagCrump=67.166666667;
constexpr double finalOffbeat=70.25;
}
