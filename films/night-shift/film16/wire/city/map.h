#pragma once
#include "loft.h"
namespace wire::town {
namespace gilbert {inline void massPlan(Map& m);}
// Long sections in metres. These are drawn contours, not imported surveys.
// The dark sliver of the embayment is left between the two pieces of infill.
struct Row {double v,w,e;};
constexpr Row island[]={
 {-1160,226,291},{-1110,29,407},{-1057,-51,514},{-934,-112,628},{-804,-133,756},
 {-692,-134,851},{-457,-147,1033},{-280,-149,1196},{-113,-151,1312},{256,-151,1588},
 {592,-152,1879},{835,-177,2082},{1359,-223,2144},{1691,-231,2188},
 {2258,-317,2261},{2953,-411,2397},{3510,-502,2394},{3970,-502,2618},
 {4246,-454,2655},{4768,-396,2693},{5456,-255,2731},{6081,-142,2743},{7210,131,2966},
 {8278,314,3126},{9947,633,3467},{12291,1034,3776},{14660,1358,3585},{18000,1790,3297}};
constexpr Row fill[]={
 {-891,-151,-123},{-829,-226,-123},{-783,-293,-126},{-719,-344,-128},{-496,-399,-132},
 {-235,-443,-134},{-36,-452,-132},{114,-454,-133},{259,-455,-139},
 {432,-439,-135},{563,-417,-124},{684,-405,-133},{751,-387,-141},{756,-173,-148}};
constexpr Row jersey[]={
 {-7530,-15900,-2972},{-6184,-15900,-2497},{-4840,-15900,-2378},{-3964,-15900,-2439},
 {-3316,-15900,-2297},{-2691,-15900,-2269},{-2111,-15900,-2092},{-1635,-15900,-1934},
 {-1380,-15900,-1830},{-1046,-15900,-1695},{-846,-15900,-1786},{-787,-15900,-1936},
 {-545,-15900,-1929},{-461,-15900,-1742},{-372,-15900,-1634},{-252,-15900,-1624},
 {-73,-15900,-1643},{79,-15900,-1662},{234,-15900,-1714},{339,-15900,-1739},
 {579,-15900,-1769},{836,-15900,-1821},{1117,-15900,-1825},{1349,-15900,-1844},
 {1527,-15900,-1911},{1779,-15900,-1937},{1861,-15900,-2086},{1978,-15900,-2012},
 {2156,-15900,-1965},{2582,-15900,-1966},{3012,-15900,-1958},{3659,-15900,-2012},
 {4154,-15900,-2075},{4793,-15900,-2011},{6041,-15900,-2077},{7954,-15900,-1857},
 {11312,-15900,-1335},{16653,-15900,-331},{22106,-15900,872}};
constexpr Row brooklyn[]={
 {-14862,1336,19000},{-11573,1767,19000},{-9085,1678,19000},{-7070,1561,19000},
 {-5017,1252,19000},{-4011,1007,19000},{-2975,1344,19000},{-2189,1348,19000},
 {-1813,1438,19000},{-1482,1574,19000},{-1180,1662,19000},{-794,1692,19000},
 {-599,1774,19000},{-384,2055,19000},{-52,2468,19000},{568,2816,19000},
 {1182,3056,19000},{2301,3038,19000},{3350,3139,19000},{4452,3365,19000},
 {6680,3779,19000},{9051,4124,19000},{12073,4365,19000},{16814,4270,19000}};
constexpr Row staten[]={
 {-19000,-16341,263},{-12570,-14000,184},{-11125,-13211,119},{-9127,-12456,-652},
 {-8328,-11857,-1117},{-7599,-11221,-1864},{-6922,-9464,-3015},{-6500,-6174,-4164}};
constexpr Row governors[]={
 {-3298,654,733},{-3108,288,919},{-2499,-3,921},{-2136,-3,778},{-1936,134,713},{-1759,286,578},{-1716,393,421}};
constexpr P registryCentre{-1727.,-1923.};
constexpr double registryBearing=-.362;
inline Patch registrySite(){
    P u=bearing(registryBearing);
    return {registryCentre,u,u.turn(),.22};
}
template<class F> inline void registryGround(F add){
    add(-9.,78.,322.,146.,0x989459);
    add(-8.,-98.,316.,125.,0x808557);
    add(-117.,-14.6,98.,52.,0x846e50);
    add(-98.,158.,112.,17.,0x90965b);
    add(103.,-168.,78.,22.,0x879554);
    add(134.,41.,57.,64.,0x8c925d);
}
constexpr Row liberty[]={
 {-3332,-1888,-1846},{-3258,-1966,-1748},{-3169,-1955,-1681},{-3036,-1896,-1732},{-3002,-1822,-1777}};
template<size_t n> inline Row banks(const Row (&r)[n],double y){
    if(y<r[0].v||y>=r[n-1].v)return {y,1.e6,-1.e6};
    int i=0;while(i<int(n)-2&&y>r[i+1].v)i++;
    double u=(y-r[i].v)/(r[i+1].v-r[i].v);
    return {y,mix(r[i].w,r[i+1].w,u),mix(r[i].e,r[i+1].e,u)};
}
// Individual lots are assigned one family of construction, then stepped
// inwards at successive cornices. The light sees the same setbacks as us.
void Map::structure(Rect lot,double h,Type kind,int step,U key,int mark){
    if(lot.w<3||lot.h<3||h<1.71)return;
    Dice r(key,213);
    constexpr U brick[]={0xbc7960,0x9b6656,0xdb966d,0x975f59,0xc0825e,0xca8f79,0x8e5c56,0x935247,0xaa725e,0xa66a53,0x945753};
    constexpr U stone[]={0xddb685,0xdea97a,0xcca67a,0xe3c899,0xc99876,0xe5c591,0xe6c697,0xcea989,0xc89d80};
    constexpr U steel[]={0x7798a6,0x75979f,0x9aabb3,0x677988,0xbcbcb1,0x9da2a5,0x56828a,0x587383,0x7793a6};
    C colour=brick[r.pick(11)];
    if(kind==Type::Stone||kind==Type::Limestone||kind==Type::Stock||kind==Type::Telephone||kind==Type::Federal||kind==Type::Copper)
        colour=stone[r.pick(9)];
    if(kind==Type::Glass||kind==Type::Office||kind==Type::Steel)colour=steel[r.pick(9)];
    if(mark==5||mark==7)colour=0x56616b;
    if(mark==3)colour=0xd6a571;
    if(mark==72)colour=0xac5d3b;
    if(mark==73)colour=0xaf613e;
    if(mark==74)colour=0xc48554;
    if(mark==75)colour=0xa45c4b;
    if(mark==76)colour=0xba6144;
    if(mark==77)colour=0x9a6a53;
    if(mark==78)colour=0xd1a46f;
    if(mark==79)colour=0xd6a474;
    if(mark==4)colour=0xe2c69c;
    if(mark==1)colour=0xd29464;
    if(mark==301||mark==302||mark==311)colour=0x9a5840;
    if(mark==305)colour=0xa56143;
    if(mark==320)colour=0xe0bc8c;
    if(mark==324||mark==326)colour=0xb17c5b;
    if(mark>=410&&mark<470)colour=brick[r.pick(11)];
    lots.push_back({lot.p,.53*std::sqrt(lot.w*lot.w+lot.h*lot.h),h,(int)mass.size(),step+1});
    double low=0;
    for(int i=0;i<=step;i++){
        double t=1.;
        if(i<step){
            t=(i+.95)/(step+.73);
            if(step>=3)t=.277+t*.686;
            if(kind==Type::Glass||kind==Type::Office||kind==Type::Steel)t=.145+.27*i;
            if(mark==3){constexpr double cuts[]={.316,.564,.636,.898,.944};t=cuts[min(i,4)];}
            if(mark==4){t=.743;}
            if(mark==73){constexpr double cuts[]={.149,.838,.933};t=cuts[min(i,2)];}
            if(mark==74){constexpr double cuts[]={.232,.431,.762,.896};t=cuts[min(i,3)];}
            if(mark==76){constexpr double cuts[]={.546,.743,.853,.919,.96};t=cuts[min(i,4)];}
            if(mark==78){constexpr double cuts[]={.423,.738,.896};t=cuts[min(i,2)];}
            if(mark==79){constexpr double cuts[]={.319,.687,.917};t=cuts[min(i,2)];}
            if(mark==1){constexpr double cuts[]={.804,.875,.946};t=cuts[min(i,2)];}
        }
        double high=h*t;
        mass.push_back({lot,low,high,key+U(i)*35227u,kind,colour,i==step?mark:0,mark});
        double loss=min(min(lot.w,lot.h)*.16,r(1.36,5.41));
        double dx=loss*r(.64,1.07),dy=loss*r(.53,1.1);
        if(mark==3){
            constexpr double w[]={4.84,6.46,4.22,4.03,2.39};
            constexpr double d[]={7.31,4.89,3.11,4.19,2.17};
            dx=w[min(4,i)];dy=d[min(4,i)];
        }
        if(mark==4)dx=5.4,dy=8.21;
        if(mark==73)dx=i==0?1.13:i==1?2.48:8.61,dy=i==0?.832:3.17;
        if(mark==74)dx=i==1?4.78:2.631,dy=i==0?4.7:i==2?5.1:2.99;
        if(mark==76){
            constexpr double w[]={5.16,6.28,6.27,5.78,3.31};
            dx=w[min(4,i)];dy=1.15+(i==0?1.69:0.);
        }
        if(mark==5)dx=8.06,dy=14.2;
        if(mark==7)dx=8.28,dy=2.98;
        if(mark==1)dx=1.77,dy=2.33;
        P q=lot.a(dx*r(-.51,.51),dy*r(-.68,.68));
        if(mark==3||mark==73||mark==79)q=lot.p;
        if(mark==76)q=lot.a(i==1?-2.6:i==3?1.09:0.,.0);
        lot={q,max(4.,lot.w-2*dx),max(4.,lot.h-2*dy),lot.u};
        low=high-.073;
    }
}
void Map::street(P a,P b,double width,int lanes,int style){
    ways.push_back({a,b,width,hash((int)a.x,(int)a.y,(int)width),lanes,style});
}
void Map::row(Rect lot,double grain,double height,U key,int zone){
    if(lot.w<7||lot.h<7)return;
    Dice r(key,782);
    int rows=lot.h>grain*1.62&&zone<4?2:1;
    double part=lot.h*r(.414,.593);
    blocks.push_back({lot,key});
    for(int j=0;j<rows;j++){
        double h=rows==1?lot.h:j?lot.h-part:part;
        double y=rows==1?0:j?.5*part:-.5*(lot.h-part);
        int count=clamp(int(std::round(lot.w/(grain*r(.75,1.21)))),1,11);
        double x=-lot.w*.5;
        for(int i=0;i<count;i++){
            U houseKey=hash(key,i,j);Dice d(houseKey,2826);
            double w=(lot.w*.5-x)/(count-i)*(i<count-1?d(.708,1.241):1.);
            double depth=h*d(.711,.996),gap=d(.024,1.45);
            if(zone==4)gap=d(2.11,6.49);
            P c=lot.a(x+.5*w,y+(j==0?-1:1)*(h-depth)*.46);
            x+=w;
            if((zone==4&&d.chance(.14))||d.chance(.037))continue;
            Type kind=Type::Brick;
            double roof=height*(.47+.71*d()+.45*d());
            int cuts=0;
            if(zone==1){
                if(d.chance(.35))kind=Type::Stone;
                if(d.chance(.23))roof*=1.79;
                if(roof>52)cuts=1+d.pick(3);
                if(roof>55&&d.chance(.22))kind=Type::Glass,cuts=1;
            }else if(zone==2){
                kind=d.chance(.34)?Type::Stone:Type::Brick;
                if(d.chance(.066))roof*=2.6,cuts=1+d.pick(2);
            }else if(zone==3){
                kind=d.chance(.51)?Type::Flats:Type::Brick;
            }else if(zone==4)kind=Type::Warehouse;
            if(zone==5){
                kind=d.chance(.55)?Type::Brick:d.chance(.55)?Type::Stone:Type::Glass;
                if(d.chance(.18))roof*=1.739;
                cuts=roof>58?1:0;
            }
            structure({c,w-gap,depth,lot.u},floor(roof/3.51+.4)*3.51+.72,kind,cuts,houseKey);
        }
    }
}
Map::Map(){
    using enum Type;
    mass.reserve(40000);lots.reserve(30000);
    // Four different corners facing Liberty, Vesey and Church Streets.
    auto landmark=[&](double x,double y,double w,double d,double h,Type type,int step,int key,double yaw=0.){
        structure({{x,y},w,d,bearing(yaw)},h,type,step,hash(key,735),key);
    };
    gilbert::massPlan(*this);
    row({{-30.36,-188.42},32.12,52.8},16.73,22.33,8263,2);
    landmark(47.3,-169.75,100.2,82.2,172.4,Glass,1,5);
    landmark(-51.76,174.51,72.7,72.2,147.7,Telephone,5,3);
    landmark(55,172.74,107.1,66.2,43.5,Federal,1,4);
    landmark(189.,-63.3,99.4,85.7,226.9,Steel,1,7);
    landmark(181.33,33.47,76.2,64.4,169.4,Office,1,8);
    landmark(183.66,98.223,83.8,35.4,67.9,Stone,2,9);
    landmark(371.3,200.4,72.85,46.2,237.8,Limestone,4,11,-.034);
    landmark(535.,-293.,87.5,66.5,248.1,Office,1,12,-.147);
    landmark(447.2,-402.,68.2,50.4,282.,Stock,5,13,.138);
    landmark(595.4,-407.3,58.4,57.4,277.9,Stock,5,14,.0621);
    landmark(418.5,-982.,137.6,59.6,196.1,Office,1,15,.072);
    landmark(275.1,-823.,108.,72.,151.,Office,1,16,-.121);
    landmark(173.,-827.,47.6,77.,124.,Limestone,3,17,-.16);
    landmark(311.,-648.,63.,47.,158.,Limestone,3,18,.113);
    landmark(415.,-785.,78.,47.,178.,Stock,3,19,.076);
    // The last blocks before the Battery step up again. Different heights
    // mark the two halves of Whitehall and the narrow club towers.
    landmark(-68.9,-786.3,61.8,36.1,78.7,Brick,1,72,-.047);
    landmark(-64.4,-747.2,66.8,32.2,128.1,Brick,3,73,-.031);
    landmark(-47.3,-688.8,48.1,47.7,159.34,Stone,4,74,-.064);
    landmark(-85.4,-688.8,24.6,53.1,68.43,Brick,2,75,-.029);
    landmark(-60.3,-628.3,64.7,32.1,126.61,Brick,5,76,.019);
    landmark(-57.8,-596.4,69.1,22.9,42.5,Stone,1,77,.034);
    landmark(46.2,-767.6,72.45,63.4,116.3,Limestone,3,78,.029);
    landmark(70.1,-687.8,69.3,47.66,91.71,Stone,3,79,-.047);
    landmark(152.1,-765.,38.7,42.5,59.4,Brick,2,82,.084);
    landmark(206.4,-707.8,60.7,61.1,46.7,Brick,1,84,-.105);
    landmark(291.4,-738.1,79.3,58.7,93.77,Stone,3,85,-.104);
    landmark(349.8,-717.3,30.8,58.4,135.47,Stone,3,86,.0121);
    landmark(484.7,-715.5,67.9,63.8,176.,Stock,3,87,.067);
    landmark(385.1,-613.8,41.4,38.4,151.9,Stone,3,88,.061);
    landmark(509.1,-605.4,69.,39.3,124.62,Office,1,89,.137);
    landmark(350.3,-867.,61.83,68.,133.4,Stone,3,90,-.096);
    landmark(471.1,-881.2,69.,58.41,148.7,Office,1,91,.064);
    landmark(478.5,-810.,39.71,45.79,111.43,Stone,2,92,.112);
    // A roof atlas along the old West and Washington streets. Dark slits of
    // cross streets remain visible all the way to the warehouse district.
    constexpr double sides[]={-815,-728,-655,-581,-487,-396,-318,-230,-110,126,221,304,385,478,574,664,751,838,917,1022,1114,1237,1348,1442,1547,1653,1764,1866,1978,2069};
    constexpr double avenue[]={-110.,-3.,128.,244.,357.,472.,589.,719.,893.,1090.,1295.,1494.,1716.,1898.};
    for(int j=0;j+1<(int)std::size(sides);j++){
        double a=sides[j],b=sides[j+1];
        for(int i=0;i+1<(int)std::size(avenue);i++){
            double u=avenue[i],v=avenue[i+1];
            if(j<3&&i==0)continue;
            if(j<2&&i==1)continue;
            if((j==7||j==9)&&i<2)continue;
            if(j==8&&i<3)continue;
            if(j==9&&i==4)continue;
            if((j==8||j==9)&&i==3)continue;
            if(j==8&&i==4)continue;
            if(j==9&&i==2)continue;
            if(j==6&&i>=4&&i<=5)continue;
            if((j==4||j==5)&&(i==4||i==5||i==6))continue;
            if((j==0||j==1||j==2)&&i>=2&&i<=5)continue;
            Row coast=banks(island,a);
            if(v>coast.e-36.)continue;
            double wid=(v-u)-22.7,dep=(b-a)-19.;
            int zone=j<9?1:2;
            if(j<8&&i==0)zone=2;
            double high=zone==1?(i>1?48.4:32.7):25.3;
            if(j>15)high*=.77;
            U key=hash(i,j,323);
            row({{(u+v)*.5,(a+b)*.5},wid,dep},j<12?22.:34.,high,key,zone);
        }
    }
    // The first half mile of the waterfront including the trench below the
    // closed elevated road, then the familiar rhythm of the uptown grid.
    for(int i=0;i<(int)std::size(avenue);i++){
        double u=i==0?-112.5:avenue[i],v=i==0?-836:i<5?-819:-627;
        street({u,v},{u,2099},i==0?29.4:i==2?21.7:18.1,i==0?5:i==2?4:3,i==0?1:0);
    }
    for(int j=0;j<(int)std::size(sides);j++){
        double v=sides[j];
        if(j==8||j==9)street({-133.,v},{min(1550.,banks(island,v).e)-26.,v},18.4,3);
        else street({-125.,v},{min(1590.,banks(island,v).e)-26.,v},13.53,2);
    }
    // The long island narrows toward the north. Save individual plots near
    // the water and use roof masses farther back. Streets rotate uptown.
    for(int j=0;j<92;j++){
        double v=2118+j*100.;
        Row z=banks(island,v);
        double x=z.w+41.+36.*noise(j*.17,.23,96);
        while(x<z.e-76.){
            int i=(int)x;
            U key=hash(i,j,8);Dice r(key);
            double w=r(106.,239.);
            if(x+w>z.e-44.)break;
            double shift=v>3600.?-.185:-.093;
            double h=17.4;
            if(v>3850&&v<6700&&x>z.w+407.&&x<z.e-208.)h=r(33.,72.);
            if(v>6620&&v<8310&&std::abs(x-(z.e+z.w)*.5)<399.){x+=w+27.;continue;}
            row({{x+w*.5,v},w-9.,71.,bearing(shift)},58.,h,key,5);
            x+=w+24.;
        }
    }
    landmark(1012.66,4581.,103.,74.,381.,Limestone,5,60,-.2);
    landmark(1530.,5207.,64.,67.,314.,Stock,5,61,-.19);
    // A different scale of construction on the other side of the water.
    // The coast is filled with yards, transfer bridges and broad sheds.
    // Saw-toothed streets of Jersey City and the old waterfront. Allow
    // for the great gaps behind the long pier sheds, before office blocks.
    for(int j=-55;j<94;j++){
        double v=114.*j;
        Row land=banks(jersey,v);
        double right=land.e-(j>-16&&j<23?498.:215.);
        double x=right;
        for(int i=0;i<25;i++){
            U key=hash(i,j,334);Dice r(key);
            double wide=r(105.,212.),deep=r(81.,100.);
            double u=x-.5*wide;
            double angle=-.142-.147*noise(j*.24,i*.13,155)+.073*noise(j*1.12,i*1.42,732);
            double offset=r(-24.,24.)+47.*std::sin(.00137*u+j*.079);
            x-=wide+r(8.,26.);
            if((i>7&&r.chance(.23))||(v>370&&v<1500&&i<2)||r.chance(.041))continue;
            if(v<-1075&&v>-1585&&i<3)continue;
            if(v<-1390.&&v>-1748.&&u>-2952.&&u<-2130.)continue;
            if(std::abs(v+1240.)<253.&&std::abs(u+3263.)<326.)continue;
            if(v>1630.&&v<2532.&&i<2)continue;
            if(i<9&&v<1340&&v>-883){
                if(std::abs(u+3034)<258&&std::abs(v-580)<212)continue;
                if(std::abs(u+3671)<183&&std::abs(v+76)<314)continue;
            }
            int zone=(v<-797||i>12)?4:3;
            double h=zone==4?r(6.,12.):r(9.,18.7);
            if(zone==3&&r.chance(.084))h*=r(1.37,2.73);
            if(i<5&&j>13&&j<26)h*=1.383;
            if(i>11&&r.chance(.42))h*=1.89;
            if(r.chance(.21))deep*=r(.31,.84);
            double grain=zone==3?r(28.,61.):r(43.,103.);
            row({{u,v+offset},wide-8.,deep,bearing(angle)},grain,h,key,zone);
        }
    }
    // Colgate's eight-storey factory block and the clock on the waterfront.
    landmark(-1748.,-365.,72.,101.,33.41,Brick,0,301,-.202);
    landmark(-1817.,-351.,44.,98.,27.71,Brick,0,302,-.202);
    landmark(-1921.,-324.,117.,86.,22.84,Warehouse,0,303,-.202);
    landmark(-1792.,-457.,68.,46.,25.7,Warehouse,0,304,-.201);
    landmark(-1837.,-208.,152.,81.,30.72,Brick,0,305,-.201);
    landmark(-1768.,-84.,46.,89.,32.82,Stone,1,306,-.201);
    landmark(-1852.,-64.,90.,93.,19.01,Warehouse,0,307,-.201);
    landmark(-1816.,46.,149.,87.,36.11,Brick,0,311,-.212);
    landmark(-1831.,144.,141.,66.,28.57,Warehouse,0,312,-.212);
    landmark(-1903.,251.,110.,67.,19.3,Warehouse,0,313,-.212);
    landmark(-1803.,223.,70.,62.,26.04,Brick,0,314,-.212);
    // Downtown's two high brick and limestone towers, the power house.
    landmark(-1996.,-22.,62.,68.,93.14,Stone,3,320,-.201);
    landmark(-1912.,-151.,44.21,39.,79.6,Brick,2,321,-.206);
    landmark(-2026.,159.,49.2,57.,65.3,Stone,2,322,-.205);
    landmark(-1987.,-144.,62.,47.,42.71,Stock,2,323,-.206);
    landmark(-2068.,415.,72.,116.,38.92,Brick,0,324,-.212);
    landmark(-2129.,414.,43.,109.,19.5,Warehouse,0,325,-.212);
    landmark(-2126.,-144.,47.,48.,62.72,Brick,2,326,-.198);
    landmark(-1985.,-258.,52.,75.,34.12,Brick,1,327,-.198);
    int serial=410;
    for(int j=0;j<8;j++)for(int i=0;i<3;i++){
        double x=-2100.+i*64.+.223*(j-4)*100.,y=-310.+j*99.-i*11.;
        if(y<2.&&i>0)continue;
        if(y>3.&&i>0&&y<236.)continue;
        if(y>295.&&i==0)continue;
        row({{x,y},53.,72.,bearing(-.207)},31.,17.+4.*nrand(i,j,44),hash(++serial,134),2);
    }
    // Elevated ground over the railway cutting and the Art Deco hospital.
    for(int i=0;i<4;i++){
        double y=432.+i*78.;
        landmark(-3077.+i*23.,y,56.,61.1,101.+(i==2?41.:i*6.4),Stone,3,240+i,-.19);
        landmark(-2950.+i*23.,y-21.,137.,48.2,47.3+i*3.2,Brick,1,247+i,-.19);
        landmark(-3740.+i*27.,-285.+i*103.,106.,63.3,55.+7.5*i,Stone,2,254+i,-.185);
    }
    for(int i=0;i<14;i++){
        U key=hash(176,i);
        Dice r(key,94);
        double y=-1316.+i*371.5;
        landmark(-2822.+r(-1041.,229.),y,52.,64.,r(57.,90.),Brick,2,370+i,-.185);
    }
    for(int j=-70;j<58;j++){
        double v=126.*j;
        Row land=banks(brooklyn,v);
        for(int i=0;i<15;++i){
            U key=hash(i,j,2643);Dice r(key);
            double u=land.w+135.+(i+.5)*181;
            row({{u,v},151,95,bearing(.097)},73.,r(9.,j<-20?16.:32.),key,i%6==0?4:3);
        }
    }
    // Test the landings of the old iron fire escapes against adjoining
    // property. No stairs or platform rails inside a party wall.
    vector<int> neighbourhood;
    for(int i=0;i<int(lots.size());i++){
        P c=lots[i].p;
        if(c.x>-191.&&c.x<409.&&c.y>-743.&&c.y<614.)neighbourhood.push_back(i);
    }
    for(int i:neighbourhood){
        auto& b=lots[i];auto& m=mass[b.first];
        if(m.family||m.type!=Type::Brick||b.h>=62.||m.key%7>=4)continue;
        auto& r=m.lot;P q[]={r.l(),r.d(),r.q(),r.j()};
        for(int j=0;j<4;j++){
            P a=q[j],d=q[(j+1)&3],u=unit(d-a),n=-u.turn();
            P p=(a+d)*.5+n*1.47;bool free=true;
            for(int k:neighbourhood)if(i!=k){
                auto& bb=lots[k];P v=p-bb.p;
                if(norm2(v)>sq(bb.r+5.8))continue;
                auto& r0=mass[bb.first].lot;
                for(double x:{-2.81,.0,2.81}){
                    P hit=v+u*x;
                    if(std::abs(dot2(hit,r0.u))<r0.w*.5+.42&&std::abs(dot2(hit,r0.v()))<r0.h*.5+.42)free=false;
                }
                if(!free)break;
            }
            if(free)b.exposed|=1<<j;
        }
    }
}
inline const Map& plan(){
    static const Map m;return m;
}
}
