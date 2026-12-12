#pragma once
#include "audio.hpp"
namespace together {
constexpr double duration=120.,miloHeight=39.75;
constexpr double departure=97.,entry=98.+14./24.;
constexpr double miloWater[]={98.634,98.662,98.685,98.775};
constexpr double dadWater[]={98.661,98.705,98.736,98.830};
constexpr double curtainStart=99.19,curtainCrest=99.42,submerge=99.50,above=101.50;
constexpr double miloSurface=101.86,dadSurface=102.42;
constexpr double knots[]={87.+7./24.,87.+17./24.};
constexpr double childBends[]={94.+8./24.,95.+10./24.,96.50};
constexpr double dadBends[]={94.+11./24.,95.+12./24.,96.+13./24.};
constexpr double dadCompany[]={75.+17./24.,76.+2./24.,76.50,76.+19./24.};
constexpr double miloWetFeet[]={107.235,107.898,108.420};
constexpr double dadWetFeet[]={107.173,107.788};
struct Cue {double time;const char*name;};
inline std::vector<Cue> cues(){
    std::vector<Cue> c={
      {0.,"programme and lido"},{5.25,"attention whistle"},
      {8.50,"first board release"},{10.,"first narrow entry"},{16.125,"first cap ceremony"},
      {18.625,"second board release"},{20.25,"second narrow entry"},{24.625,"second cap ceremony"},
      {miloHeight,"boy height note F3"},{40.375,"Milo holds his breath"},
      {41.083,"Milo isolated gulp"},{44.42,"first deliberate assurance nod"},{45.26,"second nod"},
      {46.79,"Milo preparatory intake"},{47.33,"crouch"},{47.+16./24.,"arrested spring, first heel"},{47.75,"second tiny heel slap"},
      {49.83,"nose pinch"},{50.208,"dry swallow"},{51.21,"arm releases"},{52.28,"caught breath"},
      {55.22,"Father decision intake"},{56.02,"Father measured exhale"},{57.60,"Father commits"},
      {60.28,"official whistle; music stops"},{60.375,"first brake"},{60.625,"second brake"},
      {60.+20./24.,"third brake"},{61.+1./24.,"last brake"},
      {62.+4./24.,"first enamel tap"},{62.50,"second enamel tap"},{63.50,"120 bpm municipal march"},
      {66.50,"PATENT2; polished shoes close"},{68.25,"band reveal"},{71.25,"closed changing cabin"},
      {71.458,"small bump inside louvred door"},{71.917,"blue towel clears top of door"},{72.375,"towel settles on front of door"},{72.71,"last small tap from door number"},
      {73.25,"Father ladder begins"},{77.71,"costume strap takes weight"},{78.25,"strap release"},
      {79.+8./24.,"tremendous salute"},{81.25,"Milo laugh catches"},{81.50,"first clear laugh"},
      {81.+22./24.,"second clear laugh"},{82.42,"vanishing hiccup"},
      {83.+1./24.,"Father right foot onto lip"},{83.+8./24.,"Father left foot at lip"},
      {85.25,"Father sees the drop; the same height note at F1"},
      {87.+7./24.,"first knee knock"},{87.+17./24.,"second knee knock"},
      {91.60,"Milo reaches"},{92.375,"fingers brush"},{92.75,"hand seated"},{93.20,"first squeeze"},{93.54,"small extra encouragement"},
      {departure,"leave board together; duet opens"},{98.37,"grip begins to release"},{98.54,"fingers parted"},
      {entry,"both feet meet water; distinct child and father columns"},
      {miloWater[0],"Milo hips enter"},{miloWater[1],"Milo shoulders enter"},{miloWater[2],"Milo crown clears"},{miloWater[3],"Milo cavity pinches"},
      {dadWater[0],"Father hips enter"},{dadWater[1],"Father shoulders enter"},{dadWater[2],"Father crown clears"},{dadWater[3],"Father cavity pinches"},
      {curtainStart,"shared falling curtain begins"},{curtainCrest,"largest curtain return"},{99.49,"falling curtain complete"},
      {99.31,"Father broad bubble release begins"},{submerge,"underwater perspective"},{99.92,"small comic bubble belch"},
      {100.33,"Father bubble release complete"},{100.55,"Milo pursed bubble release begins"},{101.64,"Milo small release complete"},
      {above,"back at water level"},{miloSurface,"Milo breaks the surface"},{101.99,"Milo eyes clear water"},{dadSurface,"Father crown breaks surface"},
      {102.78,"Father splutters"},{103.05,"Father sinks briefly"},{103.31,"Father recovers"},
      {103.75,"first tiny expelled laugh"},{104.04,"second tiny expelled laugh"},
      {104.50,"girls as sentinels; high wind replies"},{106.016,"gold raises towel a little"},{106.12,"red raises towel a little"},
      {108.39,"gold bracing foot"},{108.53,"red bracing foot"},{108.54,"double towel sweep starts"},{108.76,"Father kneels"},
      {109.33,"double sweep settles"},{109.75,"gold kisses Milo"},{110.125,"red kisses Father"},
      {111.92,"Father breathes in for the towel"},{112.63,"intake held"},{112.75,"towel ends just meet"},
      {113.25,"Father breathes out"},{113.487,"towel ends spring apart"},{114.15,"red gives up and embraces him"},
      {113.62,"Red breaks into laughter"},{113.91,"Red catches her breath"},
      {115.21,"Milo answers over Gold's shoulder"},{115.49,"Father's last chuckle"},
      {116.05,"Milo soft second squeeze"},{117.00,"empty basket and programme"},{120.00,"exclusive end"}
    };
    for(int k=0;k<7;k++)c.push_back({73.25+k/3.,"Father bare foot on ladder"});
    for(double t:dadCompany)c.push_back({t,"Father foot joins Milo on board"});
    for(double t:childBends)c.push_back({t,"Milo leads preparatory bend"});
    for(double t:dadBends)c.push_back({t,"Father follows the boy"});
    for(double t:miloWetFeet)c.push_back({t,"Milo wet approach foot"});
    for(double t:dadWetFeet)c.push_back({t,"Father wet approach foot"});
    std::stable_sort(c.begin(),c.end(),[](const Cue&a,const Cue&b){return a.time<b.time;});
    return c;
}
inline void printCues(){std::puts("seconds       sample  cue");for(const auto&c:cues())std::printf("%10.6f %10d  %s\n",c.time,samples(c.time),c.name);}
}
