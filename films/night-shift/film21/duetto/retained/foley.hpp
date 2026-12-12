#pragma once
#include "physical.hpp"
#include "human.hpp"
inline void foley(Mix& m){
    using namespace physical;
    // The paper and canvas move once. The afternoon has no broadband noise bed.
    cloth(m,1.47,.31,.15,-.15,211001);cloth(m,2.18,.18,.11,.12,211002);
    whistle(m,5.25,.245,.78,-.42,210501);
    board(m,8.50,.75,-.20,210801);splash(m,10.0,.45,-.08,211000);
    const double waterTimes[]={11.14,11.28,11.43,11.67,11.89,12.15,12.45,12.68,12.91};
    const double bubbles[]={720.,390.,1180.,570.,940.,460.,810.,1230.,640.};
    for(int i=0;i<9;i++)bubble(m,waterTimes[i],.065+(i%3)*.009,bubbles[i],.092-.005*i,-.25+i*.045,211100+i,true);
    ceremony(m,16.125);
    board(m,18.625,.69,.17,211801);splash(m,20.25,.42,.12,212025);
    ceremony(m,24.625);
    cloth(m,27.31,.22,.12,-.08,212731);
    // Last six rungs up, then both feet deliberately establish the deck.
    const int climbing[]={685,699,714,730,746,762};
    for(int i=0;i<6;i++)bare(m,climbing[i]/24.,.34+.018*i,-.12,212800+i,true);
    bare(m,777/24.,.49,-.10,213237);bare(m,791/24.,.46,-.05,213295);
    const int walk[]={800,807,814,821,828,835,842,849,856,863,870,878};
    for(int i=0;i<12;i++)board(m,walk[i]/24.,.35+(i%2)*.035,-.12+.018*i,213330+i);
    board(m,887/24.,.36,.08,213695);
    // Toe curl: skin on the edge, not a musical sting for the drop.
    cloth(m,38.50,.07,.075,.06,213850);
    human::intake(m,46.79,.57,.73,true,214679);
    bare(m,1154/24.,.47,.02,214808);board(m,1162/24.,.30,.01,214841);board(m,1170/24.,.34,-.01,214875);
    const int retreat[]={1177,1184,1191,1198,1205,1212,1219,1226,1233,1240};
    for(int i=0;i<10;i++)board(m,retreat[i]/24.,.31-.008*i,-.04-.015*i,214904+i);
    board(m,1248/24.,.30,-.17,215200);board(m,1256/24.,.25,-.18,215233);
    bare(m,1266/24.,.29,-.16,215275,true);bare(m,1290/24.,.27,-.14,215375,true);
    // The descent continues through the geography. Only the close heel insert is close in sound.
    for(int rung=30;rung>=0;rung--){
        int frame=1290+int(std::llround((31-rung)*580./31.));double t=frame/24.;
        if(t>=54.25&&t<58.)continue; // Father's reverse: ladder is at the far end of the baths.
        if(t>=58.&&t<66.50)continue;
        if(t>=68.25&&t<77.25)continue;
        if(t>=77.25)continue; // Final two landings below are separately locked.
        bare(m,t,.65,-.02,215400+rung,true);
    }
    squeak(m,67.000+.022,.072,1.12,-.06,216700);
    squeak(m,1627/24.+.021,.067,1.08,.06,216779);
    cloth(m,55.16,.24,.16,.07,215516);
    human::intake(m,57.04,.36,.85,false,215704);
    // Nine running heel contacts, then four increasingly prim braking contacts.
    for(int i=0;i<9;i++)shoe(m,(1387+7*i)/24.,.68+.03*(i%3),-.10,215779+i,i%2==0);
    shoe(m,1449/24.,.89,-.10,216037,false);brake(m,1449/24.,.16,.60,-.10,216038);
    shoe(m,1455/24.,.77,-.08,216062,true);brake(m,1455/24.,.11,.32,-.08,216063);
    shoe(m,1460/24.,.58,-.06,216083,false);shoe(m,1465/24.,.43,-.04,216104,true);
    whistle(m,60.28,.44,1.0,.37,216028);
    enamel(m,1492/24.,.55);enamel(m,62.50,.32);
    // 240 alternating steps/minute, in exact eight-notes against the 120 bpm march.
    for(int frame=1524;frame<=1872;frame+=6){
        double t=frame/24.,v=.51;
        if(t>=66.50&&t<68.25)v=.095;
        if(t>=68.25&&t<73.25)v=.29;
        if(t>=73.25&&t<75.75)v=.19;
        if(t>=75.75&&t<77.25)v=1.23;
        if(t>=77.25)v=.13;
        shoe(m,t,v,-.04,216350+(frame-1524)/6,((frame-1524)/6)%2!=0);
    }
    bare(m,1870/24.,.58,-.025,217791);bare(m,1883/24.,.62,.02,217845);
    bare(m,79.04,.34,.00,217904);bare(m,79.50,.28,.02,217950);
    // His view holds empty for a moment before the late arrival becomes audible.
    shoe(m,80.79,.60,.10,218079);shoe(m,81.04,.46,.07,218104,true);
    ceremony(m,84.375);
    struct Breath{double at,in,out,strength;};
    const Breath breaths[]={{80.82,.28,.51,.92},{82.01,.28,.51,.89},{83.12,.28,.51,.90},{84.68,.28,.51,.87},{85.89,.28,.51,.82},{87.10,.31,.55,.75},{88.30,.27,.52,.68},{89.45,.23,.70,.54}};
    const double voice[]={.92,.58,.76,.51,.43,.29,.31,.23};
    int k=0;for(const Breath& b:breaths){human::intake(m,b.at,b.in,b.strength,false,218082+k*31);human::exhale(m,b.at+b.in+.07,b.out,b.strength,218090+k*37,voice[k]);k++;}
    cloth(m,88.93,.23,.21,-.035,218893);cloth(m,89.31,.16,.18,.02,218931);
    clothFlap(m,89.60,.17,.04,218960);
    cloth(m,89.67,.22,.18,.04,218967);cloth(m,90.02,.20,.14,.04,219002);cloth(m,90.38,.19,.14,.04,219038);
    cloth(m,90.69,.28,.15,.02,219069);
    // After the held breath, he finds Milo's eyes: the same quiet release, later.
    human::exhale(m,91.91,.81,.40,219112,.32);
}
