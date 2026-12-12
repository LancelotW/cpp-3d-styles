#pragma once
#include "audio.hpp"
constexpr double FILM_SECONDS=101.;
constexpr double DARK_CUT=85.;
constexpr double CUT_RELEASE=.20;
constexpr double MUSEUM_CUT=87.;
constexpr double ROOM_RETURN=87.40;
constexpr double LABEL_CUT=96.;
constexpr double CELER=97.29;
constexpr double MEMORY=97.40;
constexpr double MEMORY_ATTENUATION_DB=-18.;
inline constexpr double farAdult[]={90.485,91.040,91.595,92.150,92.705,93.260};
inline constexpr double canvasBag[]={91.175,91.705,92.235,92.765,93.295,93.825};
inline constexpr double child[]={93.640,94.095,94.550,95.005,95.460};
inline constexpr double companion[]={93.865,94.430,94.995,95.560,96.125};
inline constexpr double lastWalker[]={96.675,97.250,97.825,98.400,98.975,99.550};
inline void cueList(double duration=FILM_SECONDS){
    struct Cue{double t;const char*name;};
    const Cue cues[]={
        {0.,"work room"},{2.20,"bronze turns"},{2.28,"dough parts"},{3.03,"seal clears"},
        {6.65,"bay sound approaches"},{8.06,"first string"},{14.83,"embers"},
        {24.58,"shutter"},{26.92,"birds rise"},{31.90,"peel enters"},
        {32.75,"edge scrapes hearth"},{34.15,"loaded board settles"},
        {39.5,"first remote report"},{43.25,"cup stirs"},{47.42,"vent opens"},
        {48.91,"main report reaches the terrace"},{54.458,"flash at altitude, no close crack"},
        {57.515,"distant call at the quay"},{58.,"basket contact"},
        {61.335,"right sandal brace"},{61.536,"left sandal brace"},
        {65.17,"shadow runner begins"},{67.65,"wine spill"},
        {69.29,"tile crack"},{69.648,"clay horse first contact"},{69.762,"smaller ceramic return"},
        {70.68,"view opens onto the flow"},{76.60,"roofs disappear"},{78.30,"arcades"},
        {80.,"interior"},{80.74,"plaster tick"},{81.28,"inflow"},{81.72,"airborne grit"},
        {82.05,"lamp extinction"},{83.4,"engulfment"},
        {85.,"dark pause begins; short residual air release"},{85.20,"literal silence begins"},
        {87.,"picture begins to draw back from blackened crust"},{87.40,"museum room returns gently"},
        {87.60,"voices carry from adjoining gallery"},{89.46,"a reply across the room"},
        {92.64,"near canvas bag strap takes weight"},{95.460,"child rubber sole turns"},{95.54,"pack settles as the child crouches"},
        {96.,"camera moves onto bilingual museum label; room continues"},{96.48,"jacket and map settle"},
        {97.29,"Celer fully readable; no new accent"},{97.40,"very faint original remembered stamp release"},
        {101.,"exclusive end"}
    };
    std::puts("seconds       sample  cue");
    auto line=[&](double when,const char*name){double t=when*duration/FILM_SECONDS;std::printf("%10.6f %10d  %s\n",t,samples(t),name);};
    for(const auto&c:cues)line(c.t,c.name);
    for(double t:farAdult)line(t,"far rail adult foot; left to right");
    for(double t:canvasBag)line(t,"near canvas bag carrier foot; left to right");
    for(double t:child)line(t,"child foot; approaches from screen right");
    for(double t:companion)line(t,"companion foot; follows from screen right");
    for(double t:lastWalker)line(t,"distant adult foot; receding right to left");
}
