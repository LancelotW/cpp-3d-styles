#pragma once
#include "pleasure.hpp"

namespace shore::courtArt {
using namespace ford;
// The favourite summer rooms run along the top of the west bank.
// Only the upper stories are limewashed. With the sun behind them they
// are almost the colour of the clouds. A music room on the highest terrace.
inline void summerPalace(const View&v){
    constexpr double x=-4360.,z=6280.;
    P anchor=v.ground(x,z);
    double scale=v.scale(z);
    if(!v.sees(anchor-P{0.,scale*1180.},scale*3691.))return;
    Place cap(anchor,P{1.047*scale,0},P{0,scale*.954});
    if(!bounds(-3530,-3610,3290,551))return;
    const Paint ground=fired(v,RED,z,.057,-.043);
    const Paint rose=fired(v,RED,z,.39,-.054),milk=ivory(rose);
    const Paint cream=ivory(rose,.623);
    const auto pine=woods::dusk.veil(.088);
    const auto green=woods::neem.veil(.094);
    // A shaded grove continues out of sight behind the west wing.
    for(int j=0;j<14;j++){
       Dice d(35642+j*193);
       P base={-2710.+j*373.+d.f(-61,61),d.f(-750,-410)};
       double height=d.f(550,1490);
       if(j%5==0)woods::spindle(base,height,.161,3912+j,pine);
       else woods::tree(base,height,d.f(.63,.99),16031+j,woods::hue(j*13).veil(.169),-.066);
    }
    // The private roof, beginning at the back with its walled garden.
    rampart({-2520.,-451.},{2060.,-762.},561,18,17,cream);
    for(int j=0;j<6;j++){
       double h=390.+381.*rnd(j,907);
       woods::spindle({344.+j*291.,-1250.+32.*sin(j*1.26)},h,.093,7620+j,pine);
    }
    highHouse({-1841,-974},448,963,7682,milk,0,false);
    pavilion({-1034,-1581},388,243,1731,milk,1,2,false);
    hall({-1004,-792},1320,841,5,1725,cream,3);
    hall({-316,-1039},1396,917,6,391,milk,2);
    hall({-387,-1915},1176,343,5,237,milk,1);
    musicRoom({-405,-2254},874,327,7729,milk,1,true);
    for(int k:{-1,1}){
        P p={-407.+k*608.,-1891.};
        highHouse(p+P{0.,264.},246.,501.,521+k,milk,k>0?1:3,false);
    }
    // A square stair-tower in the western screen. The opening under the
    // eaves is gilded on its sunny side.
    highHouse({-1358,-816},483,881,7363,milk,4,true);
    hall({564,-811},993,756,4,769,milk,0);
    highHouse({936,-925},351,827,7381,milk,1,false);
    pavilion({543,-1601},448,243,659,milk,4,3,false);
    highHouse({1634,-693},391,586,7138,cream,0,true);
    // A succession of open courts masking the plainer lower walls.
    wall({-171,-129},3300,1093,59,rose);
    hall({-174,-676},2710,544,11,957,milk,1);
    plinth({-182,-1173},2717,98,milk);
    parapet({-253,-1251},2332,68,16,milk);
    for(int i=0;i<5;i++){
       P p={-1161.+i*475.,-809.};
       if(i==2||i==4)awning(p-P{0.,190.},388,132,769+i,rose,false);
    }
    for(int j:{-1,1}){
       P q={-221.+j*1312.,-565.};
       highHouse(q,394,711,792+j,cream,1,false);
    }
    // The court of the little fountain.
    footing({-217,25},3540,436,13,ground);
    courtRail({-236,-397},3493,296,104,cream,15,40);
    for(int j=0;j<3;j++)fountain({-794.+j*694.,-516},j==1?596.:374.,301.-117.*abs(j-1),903+j,milk);
    for(int s:{-1,1}){
        for(int j=0;j<3;j++){
           P base={-202.+s*(1175.+j*153.),-483.-j*37.};
           woods::spindle(base,312.+j*57.,.129,419+s*27+j,pine);
        }
    }
    parapet({-207.,-393.},3463.,79.,26,milk);
    // Southwest corner, a great striped red pavilion for taking the air.
    corner({-2137.,-58.},771,718,257,.571,73,rose);
    portico({-2137.,-132.},671,428,4,cream,71,true);
    hall({-2121.,-628.},714,451,3,782,cream,2);
    pavilion({-2124.,-1091.},647,307,1924,milk,4,4,true);
    awning({-2146.,-373.},752,209,318,ground);
    pavilion({-2459.,-668.},223,237,758,milk,1,1,false);
    // From the river a double stair leads up to the garden pavilion.
    hall({1721.,-74.},827,679,3,552,cream,0);
    pavilion({1762.,-753.},584,321,1357,milk,1,3,false);
    plinth({1790.,-43.},1210.,86.,rose);
    portico({1737.,-161.},619.,434.,3,milk,651,true);
    awning({1711.,-351.},591.,177.,203,ground);
    rampart({2021.,26.},{2672.,139.},312.,4,357,rose,false);
    Bastion{{2590.,107.},289.,417.,191,cream}.paintStone(3);
    stairs({2242.,194.},{2153.,-84.},214.,14,milk);
    woods::tree({2331,-91},589,.718,34786,green);
    // Ground-level arcade. The north interior is deep red.
    hall({-665,131},1339,486,5,252,rose,0);
    portico({-648.,52.},1199.,354.,5,milk,711,true);
    for(int s:{-1,1}){
       P p={-666.+s*666.,108.};
       Bastion{p,283.,432.,88+s,rose}.paintStone(3);
    }
    stairs({-734.,329.},{-642.,49.},516.,15,cream);
    for(int j=0;j<10;j++){
        double x=-2542.+564.*j;
        if(abs(x+709.)<377.)continue;
        double h=116.+209.*rnd(j,682);
        banks::shrub({x,95.+98.*sin(j*.397)},h,31294+j,woods::hue(j*7).veil(.086));
    }
}
// In the east a crown of round towers grows from the cliff itself.
// Its long flank descends to the intermediate gate and high wall.
inline void highFort(const View&v){
    constexpr double x=6070.,z=7270.;
    P anchor=v.ground(x,z);
    double scale=v.scale(z);
    if(!v.sees(anchor-P{0.,scale*1050.},scale*3650.))return;
    Place cap(anchor,scale);
    if(!bounds(-3630,-3890,3750,905))return;
    const Paint copper=fired(v,BLUE,z,.012,-.067);
    const Paint pale=ivory(copper,.796);
    const Paint basalt=copper.mist(.174,0x572d31);
    const Paint gates=copper.milk(.294);
    const auto green=woods::mango.veil(.147);
    const auto evergreen=woods::fig.veil(.13);
    StoneLight g=ochres.dim(.124);
    // Outlying spurs are almost green in the morning shadow.
    boulder({1859.,-573.},748.,1893,g.dim(.173),green);
    boulder({-1205.,-569.},647.,7390,g.dim(.173),green);
    for(int j=0;j<12;j++){
       Dice d(5762+j);
       P p={-1324.+j*362.,d.f(-397,-163)};
       woods::tree(p,d.f(419,973),d.f(.63,.984),15721+j,woods::hue(j+3).veil(.136));
    }
    cliff({},2376.,1403.,71,g,green);
    // Approach stair and the high end of the blue city wall.
    rampart({1103.,-1054.},{2593.,-273.},391.,9,7284,basalt,false);
    rampart({-2060.,-551.},{-1181.,-1053.},367.,5,767,gates,false);
    Bastion{{1739.,-677.},453.,731.,7135,gates}.paintStone(1);
    Bastion{{2317.,-259.},379.,601.,8540,copper}.paintStone(3);
    Bastion{{-1977.,-519.},328.,544.,7136,copper}.paintStone(1);
    // The metal pavilion stands on a double storey behind the river side.
    hall({202,-1470},1136,961,5,2794,pale,3);
    pavilion({238.,-2460.},624.,307.,1207,pale,0,4,false);
    pennon({240.,-3038.},279.,462.,1207,gates,false);
    for(int s:{-1,1})pavilion({233.+s*492.,-2400.},241.,197.,1621+s,pale,1,2,false);
    highHouse({-581.,-1388.},388.,821.,9582,pale,0,false);
    highHouse({1034.,-1249.},446.,916.,5326,pale,4,false);
    hall({-324.,-1260.},1371.,546.,6,452,gates,1);
    musicRoom({-397.,-1821.},553.,294.,8022,pale,1,false);
    pavilion({688.,-1574.},439.,319.,1921,pale,1,2,false);
    rampart({-1458.,-951.},{-48.,-1193.},702.,7,461,copper);
    rampart({-121.,-1179.},{1410.,-984.},714.,8,782,copper);
    Bastion{{-1388.,-961.},421.,728.,4752,gates}.paintStone(3);
    Bastion{{1271.,-1048.},579.,923.,2748,gates}.paintStone(2);
    Bastion{{-837.,-1017.},451.,893.,8921,copper}.paintStone(1);
    Bastion{{705.,-1007.},471.,869.,3927,copper}.paintStone(1);
    // The square of spare rooms behind the last bastion is unpainted.
    hall({-283.,-950.},901.,628.,4,3816,gates,0);
    hall({-756.,-723.},764.,518.,3,9389,copper,2);
    parapet({-722.,-1232.},640.,89.,6,pale);
    for(int j:{-1,1}){
       P p={114.+j*516.,-733.+41.*j};
       Bastion{p,376.,653.,7139+j,copper}.paintStone(j<0?3:2);
    }
    rampart({71.,-773.},{1251.,-838.},411.,5,481,basalt,false);
    Bastion{{192.,-688.},609.,891.,6896,gates}.paintStone(1);
    Bastion{{1249.,-789.},394.,643.,5401,copper}.paintStone(1);
    pennon({195.,-1603.},349.,417.,3682,gates);
    pennon({-819.,-1907.},259.,316.,8627,copper);
    // The second and third lines of rock overlap the foot of the towers.
    for(int i=0;i<14;i++){
        Dice d(1378+i*73);
        double q=i/13.;
        double x=-2023.+4029.*q;
        double y=-719.*(1.-sq(2.*q-1.))*.774;
        P a={x+d.f(-76.,89.),y+d.f(179.,522.)};
        double r=d.f(218.,416.);
        boulder(a,r,i+1973,g,woods::hue(i*3).veil(.109));
        if(i%4==0)woods::tree(a+P{161.,78.},d.f(171.,329.),.71,3612+i,evergreen);
    }
    // Sentinels on the precipice.
    woods::spindle({-1393,-621},317,.152,71,evergreen);
    woods::spindle({-1274,-611},281,.118,72,evergreen);
    woods::spindle({1616,-357},337,.172,73,evergreen);
    pavilion({-1735,-497},297,216,7130,pale,0,2,true);
    footing({-1736,-216},345,287,2,copper);
}
}
