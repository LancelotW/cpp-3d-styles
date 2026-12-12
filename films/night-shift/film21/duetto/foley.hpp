#pragma once
#include "person.hpp"
#include "water.hpp"
#include "lido.hpp"
#include "clock.hpp"

inline void performance(Mix&m){
    using namespace physical;
    lido::afternoon(m);
    // The girls establish the same board, the same room and the same ritual.
    cloth(m,1.47,.31,.15,-.15,211001);cloth(m,2.18,.18,.11,.12,211002);
    whistle(m,5.25,.245,.78,-.42,210501);
    board(m,8.50,.89,-.20,210801);water::exhibition(m,10.,-.08,false);
    const double waterTimes[]={11.14,11.28,11.43,11.67,11.89,12.15,12.45,12.68,12.91};
    const double bubbles[]={720.,390.,1180.,570.,940.,460.,810.,1230.,640.};
    for(int i=0;i<9;i++)bubble(m,waterTimes[i],.065+(i%3)*.009,bubbles[i],.21-.011*i,-.25+i*.045,211100+i,true);
    ceremony(m,16.125);
    board(m,18.625,.84,.17,211801);water::exhibition(m,20.25,.12,true);
    ceremony(m,24.625);
    cloth(m,27.31,.22,.12,-.08,212731);
    const int climbing[]={685,699,714,730,746,762};
    for(int i=0;i<6;i++)bare(m,climbing[i]/24.,.34+.018*i,-.12,212800+i,true);
    bare(m,777/24.,.49,-.10,213237);bare(m,791/24.,.46,-.05,213295);
    const int walk[]={800,807,814,821,828,835,842,849,856,863,870,878};
    for(int i=0;i<12;i++)board(m,walk[i]/24.,.35+(i%2)*.035,-.12+.018*i,213330+i);
    board(m,887/24.,.36,.08,213695);
    cloth(m,38.50,.07,.075,.06,213850);
    // Here the cap closes around a frightened child, and the ordinary
    // world below becomes brief, soft and too far away.
    person::muffledCrowd(m,39.82,.93,.74,213982,-.28);
    person::muffledCrowd(m,41.64,.76,.41,214164,.31);
    human::intake(m,39.94,.37,.20,true,213994,-.06);
    person::swallow(m,41.083,true,.57,214108);
    cloth(m,44.42,.09,.045,.10,214442);cloth(m,45.26,.10,.045,.10,214526);
    human::intake(m,46.79,.57,.73,true,214679);
    person::skin(m,47.33,.23,.17,-.03,214733);
    bare(m,47.+16./24.,.48,-.05,214766);bare(m,47.75,.36,.04,214775);
    person::skin(m,48.63,.09,.11,.04,214863);
    person::skin(m,49.83,.12,.12,.02,214983);
    person::swallow(m,50.208,true,.45,215020);
    person::skin(m,51.21,.12,.10,.03,215121);
    human::intake(m,52.28,.16,.22,true,215228,-.03);
    // The father takes a decision, not a breathless victory lap.
    cloth(m,55.16,.24,.16,.07,215516);
    human::intake(m,55.22,.57,.70,false,215522);
    human::exhale(m,56.02,.45,.49,215602,.12);
    // Original run, official halt and enamel clock.
    for(int i=0;i<9;i++){
        double t=(1387+7*i)/24.,pan=-.10+.052*(1-2*(i%2));
        shoe(m,t,.78+.046*(i%3),pan,215779+i,i%2==0);
        cloth(m,t+.039,.219,.27,pan,218180+i);
    }
    shoe(m,1449/24.,.89,-.10,216037,false);brake(m,1449/24.,.16,.60,-.10,216038);
    shoe(m,1455/24.,.77,-.08,216062,true);brake(m,1455/24.,.11,.32,-.08,216063);
    shoe(m,1460/24.,.58,-.06,216083,false);shoe(m,1465/24.,.43,-.04,216104,true);
    whistle(m,60.28,.44,1.0,.37,216028);
    enamel(m,1492/24.,.55);enamel(m,62.50,.32);
    // Same exact six-frame stride and right-heel march. The new PATENT2
    // insert belongs to these shoes, so they come forward at that cut.
    for(int frame=1524;frame<1710;frame+=6){
        int k=(frame-1524)/6;
        double t=frame/24.,v=.78,pan=-.04;
        if(t>=66.50&&t<68.25){v=1.34;pan=k%2?.14:-.14;}
        if(t>=68.25){v=.37;pan=.45-.21*(t-68.25);}
        shoe(m,t,v,pan,216350+k,k%2!=0);
        if(t>=66.50&&t<68.25)cloth(m,t+.051,.18,.33,pan,216450+k);
    }
    // Shoes and jacket are already in place. The last blue towel goes over
    // the closed door, settles on our side, and makes the small number tap.
    person::doorBump(m,71.458);
    cloth(m,71.917,.36,.24,.12,217191);
    cloth(m,72.17,.23,.16,.12,217217);clothFlap(m,72.375,.30,.13,217237);
    enamel(m,72.71,.09);
    for(int k=0;k<7;k++)person::foot(m,73.25+k/3.,.57+.027*k,.12,217325+k,true);
    int k=0;for(double t:together::dadCompany){person::foot(m,t,k==3?.30:.60,.15,217570+k);k++;}
    cloth(m,77.71,.22,.18,.10,217771);clothFlap(m,78.25,.23,.10,217825);
    human::intake(m,81.25,.125,.23,true,218125,-.16);
    person::laugh(m,81.50,.263,.57,349.,218150,-.16);
    human::intake(m,81.715,.196,.20,true,218171,-.16);
    person::laugh(m,81.+22./24.,.209,.48,309.,218191,-.16);
    human::intake(m,82.095,.218,.14,true,218209,-.16);
    person::swallow(m,82.42,true,.13,218242);
    person::foot(m,83.+1./24.,.48,.15,218304);
    person::foot(m,83.+8./24.,.43,.18,218333);
    human::intake(m,84.78,.29,.26,false,218478,.12);
    person::knock(m,together::knots[0],.84,218729);
    person::knock(m,together::knots[1],.68,218770);
    human::intake(m,88.36,.18,.22,false,218836,.12);
    human::exhale(m,90.085,.46,.24,219008,.14,.14);
    // Reach, skin, weight and the small second encouragement. No chimes.
    person::skin(m,92.375,.22,.115,-.01,219237);
    person::grip(m,92.75,.76,.01,219275);
    person::grip(m,93.20,.87,.02,219320);
    person::grip(m,93.54,.61,.02,219354);
    for(int j=0;j<3;j++){
        person::skin(m,together::childBends[j],j==2?.26:.17,.11+j*.025,-.14,219430+j);
        human::intake(m,together::dadBends[j],j==2?.23:.14,.13+j*.025,false,219450+j,.14);
    }
    // The balls of the feet compress, roll, then lift off together.
    person::skin(m,96.764,.196,.29,.14,219678);
    board(m,96.955,.82,-.17,219695);person::foot(m,96.955,.91,.18,219696);
    clothFlap(m,97.003,.35,.16,219700);
    // The joint flight and the two vertical columns meet on one exact frame.
    water::flight(m,together::departure,together::entry-together::departure+.02,1.,-.34,219761);
    water::flight(m,together::departure,together::entry-together::departure+.02,1.23,.36,219762);
    water::plunge(m,together::entry,false,-.31,219858);
    water::plunge(m,together::entry,true,.32,219859);
    water::curtain(m);
    bubble(m,99.31,.15,134.,.15,.16,219931,true);
    bubble(m,99.53,.13,198.,.19,.17,219953,true);
    bubble(m,99.62,.11,386.,.17,-.17,219962,true);
    water::belch(m,99.92);
    bubble(m,100.41,.10,512.,.11,-.14,2110041,true);
    bubble(m,100.55,.08,620.,.080,-.16,2110055,true);
    bubble(m,100.87,.08,810.,.065,-.16,2110087,true);
    bubble(m,101.21,.07,540.,.050,-.15,2110121,true);
    bubble(m,101.54,.07,930.,.035,-.15,2110154,true);
    water::kick(m,100.46,.47,-.15,2110046);water::kick(m,100.83,.71,.17,2110083);
    water::emergence(m,together::miloSurface,false,-.23,2110186);
    human::intake(m,102.03,.24,.65,true,2110203,-.16);
    water::emergence(m,together::dadSurface,true,.24,2110242);
    human::exhale(m,102.78,.26,.69,2110278,.37,.18);
    water::fan(m,102.782,.18,.21,.32,17,.0049,1.28,2110277);
    bubble(m,102.79,.060,780.,.15,.18,2110279);
    bubble(m,102.86,.049,1350.,.10,.19,2110286);
    water::kick(m,103.05,.30,.18,2110305);
    water::froth(m,103.245,.51,.104,.19,.0053,.78,2110331,.61);
    water::fan(m,103.309,.51,.20,.18,28,.0028,2.15,2110332);
    human::intake(m,103.46,.17,.34,false,2110346,.18);
    person::laugh(m,103.75,.202,.47,148.,2110375,.18);
    person::laugh(m,104.04,.142,.35,128.,2110404,.18);
    // Perfectly serious sentinels, and the same tactile family ceremony.
    cloth(m,106.016,.13,.12,-.19,2110601);cloth(m,106.12,.13,.12,.20,2110612);
    int step=0;for(double t:together::miloWetFeet){bare(m,t,step==2?.44:.57,-.19,210021+step);step++;}
    person::foot(m,together::dadWetFeet[0],.55,.22,2110717,false,true);
    person::foot(m,together::dadWetFeet[1],.47,.22,2110778,false,true);
    bare(m,108.39,.19,-.21,2110839);bare(m,108.53,.20,.24,2110853);
    cloth(m,108.54,.45,.40,-.19,210014);cloth(m,108.57,.50,.42,.21,2110857);
    clothFlap(m,108.83,.54,-.24,210015);clothFlap(m,109.08,.48,-.13,210016);
    clothFlap(m,108.89,.61,.17,2110889);clothFlap(m,109.14,.54,.27,2110914);
    person::knock(m,108.76,.38,2110876);
    cloth(m,109.18,.15,.14,-.19,210017);cloth(m,109.25,.15,.15,.21,210017);
    capKiss(m,109.75,-.18);person::kissSkin(m,110.125,.22);
    cloth(m,111.67,.31,.16,.22,2111167);
    human::intake(m,111.92,.71,.63,false,2111192,.22);
    cloth(m,112.35,.40,.20,.22,2111235);
    person::skin(m,112.75,.10,.17,.22,2111275);
    human::exhale(m,113.25,.41,.48,2111325,.27,.22);
    clothFlap(m,113.487,.47,.24,2111348);
    person::laugh(m,113.62,.201,.32,286.,2111362,.12);
    person::laugh(m,113.91,.151,.29,251.,2111391,.12);
    cloth(m,114.15,.28,.22,.22,2111415);clothFlap(m,114.23,.28,.22,2111423);
    cloth(m,114.40,.51,.36,-.21,2111440);
    person::laugh(m,115.21,.19,.47,312.,2111521,.25);
    person::laugh(m,115.49,.21,.38,135.,2111549,-.26);
    cloth(m,115.87,.44,.35,-.17,2111587);
    person::skin(m,116.05,.16,.15,-.17,2111605);
}
