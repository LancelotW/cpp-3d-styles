#pragma once
#include "mechanical.hpp"

constexpr double glintFrame(int f){return 83.+f/24.;}
constexpr double purposeFrame(int f){return 87.+f/24.;}
constexpr double startFrame(int f){return 90.+f/24.;}
constexpr double overtimeFrame(int f){return 93.+f/24.;}

struct SunFoley: FineFoley {
    explicit SunFoley(Mix& mix):FineFoley(mix,1964120922ULL){}
    void smallTurn(double from,double to,double level,double pan){
        gears(from,to-from,level,pan);
        hit(to,level*.58,pan,{{379,.32,.007},{1091,-.20,.0035},{2399,.085,.0023}},.0007,.13);
    }
    void leafStroke(double begin,double release,double level,double pan){
        gears(begin-.115,.13,level*.23,pan);
        hit(begin,level*.48,pan,{{271,.36,.009},{1193,-.28,.004}},.0008,.16);
        whisker(begin,release-begin,level*.61,pan);
        rub(begin+.018,release-begin-.026,level*.15,pan,1093.,.22);
        gears(release,.13,level*.16,pan);
        hit(release+.111,level*.20,pan,{{1271,.24,.0065},{3191,-.33,.0048},{5479,.12,.0024},{449,.12,.0045}},.0004,.12);
    }
    void perform(){
        if(m.use("machine")){
            // Brass gear and a restrained movement of the lamp. The passing
            // reflection has no sound of its own.
            smallTurn(glintFrame(8),glintFrame(24),.00155,-.04);
            smallTurn(glintFrame(36),glintFrame(42),.00115,-.025);
            smallTurn(glintFrame(49),glintFrame(54),.00145,-.02);
            gears(glintFrame(62),13./24.,.00125,-.035);
            whisker(glintFrame(76),8./24.,.0013,-.035);
            gears(glintFrame(87),4./24.,.00095,-.035);

            smallTurn(purposeFrame(6),purposeFrame(12),.00125,-.015);
            smallTurn(purposeFrame(16),purposeFrame(21),.00110,-.015);
            relay(purposeFrame(30),-.015,.0102);
            gears(purposeFrame(32),5./24.,.00135,-.015);
            hit(purposeFrame(36),.0013,-.015,{{283,.37,.011},{797,-.21,.006}},.0012,.15);
            gears(purposeFrame(50),11./24.,.00065,.015);
            wheels(purposeFrame(62),90.,.00165,0.,-.02);

            leafStroke(startFrame(7),startFrame(14),.0039,-.045);
            leafStroke(startFrame(27),startFrame(34),.0036,.015);
            leafStroke(startFrame(50),startFrame(58),.0038,.055);
            hit(startFrame(62),.0032,.055,{{359,.45,.007},{1409,-.23,.0034}},.00055,.16);
            rub(startFrame(62)+.007,2./24.,.0017,.055,1139.,.24);

            // Three match cuts, four actual strokes. A little craft remains
            // audible as the new tune grows; there is no continuous brushing.
            leafStroke(overtimeFrame(13),overtimeFrame(20),.0038,.04);
            leafStroke(overtimeFrame(52),overtimeFrame(61),.0034,-.035);
            leafStroke(overtimeFrame(91),overtimeFrame(99),.0037,.025);
            leafStroke(overtimeFrame(109),overtimeFrame(116),.00325,.035);
        }
        if(m.use("leaves")){
            rub(glintFrame(76),8./24.,.00045,-.035,1231.,.24);
            leafTap(glintFrame(84),.0029,-.035,true);
            // He keeps his little passenger against the brush as he leaves;
            // the rear view hears just the contact, with no invented release.
            leafTap(purposeFrame(62),.0012,.015);
            rub(purposeFrame(62)+.008,.36,.00055,.015,1013.,.19);
            leafTap(startFrame(14),.00135,-.045);
            leafTap(startFrame(34),.00125,.015);
            leafTap(startFrame(58),.00135,.055);
        }
        if(m.use("doors")){
            relay(purposeFrame(45),.02,.0068);
            Doors doors(m);
            doors.slide(purposeFrame(46),purposeFrame(69),true,true);
        }
    }
};

inline void sunMusic(Mix& m){
    if(!m.use("music"))return;
    LobbyBand p{m};
    auto chord=[&](double at,std::initializer_list<int> notes,double velocity,double held=.23){
        int k=0;const int n=notes.size();
        for(int note:notes){p.key(at+.007*k,note,velocity*(1.-.035*k),held+.010*k,-.24+.48*k/max(1,n-1));++k;}
    };
    // He finds the beginning of his old tune in the accidental sun. Five
    // separate thoughts, with the physical checking and leaf slide between.
    p.key(glintFrame(29)+.035,67,.175,.44,-.08);
    p.key(glintFrame(29)+.047,51,.070,.44,-.15);
    p.key(glintFrame(54)+.04,70,.170,.34,-.05);
    p.key(glintFrame(84)+.045,69,.140,.28,-.02);
    p.key(purposeFrame(12)+.08,68,.140,.38,.015);
    p.bar(purposeFrame(30)+.04,79,.205,.63);
    chord(purposeFrame(30)+.055,{55,60,65,70},.16,.47);
    p.bass(purposeFrame(30)+.04,39,.18,.49);
    p.bar(89.111111,77,.145,.17);
    p.bar(89.388889,74,.145,.19);

    // A small five-bar waltz, 108 quarters/minute. The final three downbeats
    // meet sunset, blue evening and lamplight at 93, 94+2/3 and 96+1/3.
    // The harmony, register and articulation develop in each bar.
    constexpr double q=5./9.;
    const double a=89.+2./3.;
    p.bass(a,39,.275,.36);chord(a+.012,{55,60,65,70},.200,.28);
    p.bar(a,79,.240,.64);
    chord(a+q,{55,60,63,67},.148,.17);p.brush(a+q+.012,.0053);
    p.bar(a+1.5*q,82,.225,.18);
    p.bar(a+2*q,81,.185,.16);chord(a+2*q+.012,{55,60,65,70},.154,.16);
    p.bar(a+2.5*q,80,.202,.18);

    const double b=a+3*q;
    p.bass(b,44,.270,.38);chord(b+.014,{56,60,63,67,72},.192,.29);
    p.bar(b,79,.245,.39);
    p.bar(b+q,77,.215,.37);chord(b+q+.012,{56,60,63,67},.151,.19);
    p.brush(b+q+.017,.0058,true);
    p.bar(b+2*q,74,.200,.36);chord(b+2*q+.014,{56,60,62,67},.156,.20);

    const double c=93.;
    p.bass(c,39,.310,.43);chord(c+.010,{55,60,65,70},.232,.34);
    p.bar(c,75,.245,.39);p.brush(c+.020,.0062,true);
    p.bar(c+q,79,.240,.18);chord(c+q+.010,{55,60,63,67,72},.180,.19);
    p.bar(c+1.5*q,82,.249,.18);
    p.bar(c+2*q,84,.225,.41);chord(c+2*q+.013,{55,60,65,70},.185,.23);

    const double d=c+3*q;
    p.bass(d,41,.285,.40);chord(d+.013,{56,60,63,67},.219,.33);
    p.bar(d,82,.255,.63);
    chord(d+q+.009,{56,60,63,67,72},.164,.18);p.brush(d+q+.021,.0054);
    p.bar(d+1.5*q,80,.211,.18);
    p.bar(d+2*q,79,.229,.38);p.bass(d+2*q,34,.210,.25);
    chord(d+2*q+.013,{56,60,62,67},.172,.21);

    const double e=d+3*q;
    p.bass(e,34,.270,.36);chord(e+.010,{56,60,62,67},.204,.30);
    p.bar(e,77,.230,.39);
    p.bar(e+q,74,.205,.19);chord(e+q+.010,{56,60,62,65},.148,.18);
    const double cadence=e+1.5*q;
    p.bass(cadence,39,.258,.30);chord(cadence+.012,{55,60,65,70,75},.214,.31);
    p.bar(cadence,75,.237,.37);p.bar(cadence+.026,84,.061,.34);
    p.brush(cadence+.017,.0053,true);
    // The cadence breathes out before PLACE. Its existing close work starts
    // from the same unscored, sample-identical source as the approved edition.
}
