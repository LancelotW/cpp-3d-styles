#pragma once
#include "orchard.hpp"
namespace album {
// Buildings borrow their viewpoints from the page. Some turn to the left,
// others to the right. Their hinged walls are held square to the reader.
inline void flagstone(double x,double y,double w,double h,C fill,C edge,double d=28,int seed=1){
   if(!bounds(x,y,x+w,y+h))return;
   rect(x,y,w,h,fill,edge,.89);
   double s=d*1.67;
   int n=max(1,int(floor(w/s))),m=max(1,int(floor(h/d)));d=h/m;s=w/n;
   for(int j=0;j<m;j++){
       if(!bounds(x,y+j*d,x+w,y+(j+1)*d))continue;
       double where=x;
       for(int i=0;i<n+int(j%2);i++){
          double end=min(x+w,x+s*(i+1.-.5*(j%2)));
          if(bounds(where,y+j*d,end,y+(j+1)*d)){
            double k=rnd(i,j,seed);
            C fa=shade(fill,.967+.074*k);
            rect(where,y+d*j,end-where,d,fa,edge,.52);
            if(k>.64){
              pen(Stroke({mix(where,end,.06),y+d*(j+.63)}).Q({mix(where,end,.24),y+d*(j+.42)},{mix(where,end,.33),y+d*(j+.62)},4),tint(fa,edge,.36),.47);
              line({mix(where,end,.49),y+d*(j+.39)},{mix(where,end,.61),y+d*(j+.39)},tint(fa,white,.57),.50);
            }
          }
          where=end;
       }
   }
}
inline void pavilion(double x,double floor,double w,double h,int count,Enamel m,int seed,int pattern,bool rail,bool people,int facing=1){
   double y=floor-h;
   if(!bounds(x-h*.42,y-h*.42,x+w+h*.42,floor+h*.33))return;
   Dice g(seed);
   double depth=std::min(h*.292,w*.184);
   if(facing){
      Place wing({facing==1?x+w:x,y},{double(facing),-.631},{0,1});
      rect(0,0,depth,h,m.shade,ink,1.02);
      int n=max(1,int(round(depth/(h*.16))));
      for(int i=0;i<n;i++){
          double u=(i+.5)*depth/n;
          niche(u,h*.81,depth*.351/n,h*.50,m,seed+i,(pattern+2)%3,1,false);
      }
      band({0,.104*h},{depth,.104*h},.061*h,m.tile,m.trim,gold,0);
      band({0,.882*h},{depth,.882*h},.051*h,m.tile,leaf,m.trim,1);
      roofline(0,0,depth,h*.079,m,1);
   }
   if(facing)paint({{x,y},{x+w,y},{x+w+facing*depth,y-depth*.631},{x+facing*depth,y-depth*.631}},shade(m.wall,1.17),ink,1.07);
   double u=w/count,margin=min(u*.108,h*.047);
   rect(x,y,w,h,m.wall,ink,1.19);
   for(int i=0;i<count;i++){
      double cx=x+(i+.5)*u;
      if(!bounds(cx-.59*u,y,cx+.59*u,floor))continue;
      Enamel field=m;
      int light=(pattern==1?2:(pattern==3?6:((i+seed)%3==1?1:((i+seed)%4==0?5:2))));
      C wall=(pattern==4?m.wall:m.tile);
      rect(cx-u*.463,y+h*.126,u*.926,h*.80,wall,ink,.79);
      rect(cx-u*.445,y+h*.139,u*.89,h*.77,0,leaf,.91);
      if(pattern==4)field.tile=m.tile;
      niche(cx,floor-h*.084,u*.36,h*.739,field,seed+i,(i%3==1&&pattern==0)?3:pattern%3,light,true);
      for(int sign:{-1,1})roseWindow({cx+sign*u*.365,y+h*.197},min(u,h)*.052,m.trim,gold,m.tile,7);
      if(people&&(i+seed)%4!=0){
         double ht=std::clamp(min(h*.60,u*.81)*(.86+.23*rnd(seed,i,87)),43.,173.);
         double arrival=witnessAt({cx,floor},-.166+.25*rnd(i,seed,918));
         int face=(i+seed)%5;
         Office options[]={Office::Wave,Office::Wine,Office::Fan,Office::Music,Office::Perfume,Office::Talk,Office::Drum,Office::Fan,Office::Call};
         observer({cx+mix(-.106,.10,rnd(seed,i,691))*u,floor-.044*h},ht,rnd(i,seed,862)<.47,(seed*3+i*3+1)%10,face,options[(i+seed)%9],seed*29+i,arrival);
         if(u>1.69*ht&&i%2==0)observer({cx+u*.239,floor-.03*h},ht*.90,true,2,1,Office::Guest,seed*13+i,arrival+.15);
      }
   }
   for(int i=0;i<=count;i++){
       buttress({x+i*u,floor-.067*h},margin*1.77,h*.778,m,(seed+i%3)%3);
   }
   arabesque({x-1,y+h*.073},{x+w+1,y+h*.073},h*.077,m.tile,leaf,ivory,m.trim,seed);
   roofline(x-2,y,w+4,h*.108,m,pattern%3);
   if(rail)balcony(x-6,floor,w+12,h*.213,m,seed+12,pattern%2);
   else{
      band({x-1,floor-h*.047},{x+w+1,floor-h*.047},h*.079,m.tile,ivory,m.trim,pattern%4);
      rect(x-3,floor-1,w+6,h*.025,gold,ink,.93);
   }
}
inline void drum(double x,double b,double w,double h,Enamel m,int seed,bool formal){
    if(!bounds(x-w*.64,b-h*1.99,x+w*.68,b+4.))return;
    Place l(P{x-w*.5,b-h});
    rect(0,0,w,h,m.wall,ink,1.07);
    double o=.126*w;
    paint({{0,0},{o,-o*.67},{w-o,-o*.67},{w,0}},m.shade,ink,1.06);
    dome({.5*w,0},w*.496,min(.91*w,h*.843),m,seed,formal);
    int n=formal?5:3;
    for(int j=0;j<n;j++){
       double cx=(j+.5)*w/n;
       rect(cx-.463*w/n,.185*h,.926*w/n,.739*h,m.tile,ink,.81);
       niche(cx,.869*h,w*.336/n,.637*h,m,seed+j,1,1,false);
       if(j>0)buttress({cx-.5*w/n,.937*h},.064*w,h*.84,m,0);
    }
    band({0,h*.11},{w,h*.11},h*.102,m.tile,gold,m.trim,2);
    roofline(0,h*.031,w,h*.101,m,1);
    band({0,.953*h},{w,.953*h},h*.078,m.tile,m.trim,gold,4);
}
inline void portal(double x,double b,double w,double h,Enamel m,int seed,bool door,int face){
    if(!bounds(x-w*.79,b-h*1.17,x+w*.79,b+h*.11))return;
    double y=b-h;
    double depth=w*.14;
    if(face){
       Place side({x+face*w*.5,y},{double(face),-.701},{0,1});
       rect(0,0,depth,h,m.shade,ink,1.31);
       lattice(1,h*.10,depth-2,.763*h,depth*.54,m.shade,shade(m.shade,.97),shade(m.shade,1.17),m.tile,4,seed);
       band({0,.907*h},{depth,.907*h},h*.073,m.tile,leaf,m.trim,1);
       roofline(0,0,depth,h*.066,m);
    }
    rect(x-w*.50,y,w,h,m.wall,ink,1.46);
    double u=min(w,h);
    double border=.049*u;
    rect(x-w*.477,y+.023*w,.954*w,h-.046*w,m.tile,ink,1.21);
    rect(x-w*.463,y+.037*w,.926*w,h-.076*w,0,m.trim,1.25);
    rect(x-w*.404,y+.109*w,.808*w,h-.175*w,shade(m.tile,1.15),leaf,1.37);
    for(int j:{-1,1}){
       arabesque({x+j*w*.44,y+.047*w},{x+j*w*.44,b-.049*w},border*1.11,m.tile,gold,m.trim,white,seed);
       buttress({x+j*w*.48,b},w*.067,h,m,0);
       boss({x+j*w*.48,y},u*.142,m,1);
    }
    arabesque({x-w*.406,y+.072*w},{x+w*.406,y+.072*w},border*1.49,m.tile,leaf,ivory,turquoise,seed);
    niche(x,b-.065*w,w*.346,h-.218*w,m,seed,0,door?6:2,true);
    for(int j:{-1,1}){
        roseWindow({x+w*.31*j,y+w*.229},w*.064,turquoise,gold,ivory,8);
        star({x+w*.31*j,y+w*.229},w*.017,6,.6,gold);
    }
    roofline(x-w*.5,y,w,h*.064,m,1);
    band({x-w*.47,b-w*.04},{x+w*.47,b-w*.04},w*.049,m.tile,gold,m.trim,2);
    if(!door){
       const double hear=witnessAt({x,b},.035);
       enum {Rose,Concert,Banter,Reverie};
       int scene=seed==21?Rose:(seed==54?Concert:(seed==135?Banter:Reverie));
       constexpr Office left[]={Office::Perfume,Office::Drum,Office::Fan,Office::Music};
       constexpr Office right[]={Office::Wine,Office::Music,Office::Talk,Office::Fan};
       constexpr int lc[]={1,5,3,7},rc[]={7,3,1,2};
       double gap=scene==Rose?.139:scene==Concert?.163:.144;
       observer({x-w*gap,b-w*.043},min(151.,w*.473),false,lc[scene],scene==Concert?4:3,left[scene],seed+64,hear);
       observer({x+w*(gap+.009),b-w*.04},min(169.,w*.51),true,rc[scene],scene==Reverie||scene==Banter?1:0,right[scene],seed+88,hear+.084);
       balcony(x-w*.367,b,w*.734,h*.134,m,seed);
    }
}
inline void turret(double x,double b,double w,double h,Enamel m,int seed,int facing){
    if(!bounds(x-w,b-h*1.48,x+w,b))return;
    Place l(P{x-w*.5,b-h});
    rect(0,0,w,h,m.wall,ink,1.19);
    for(int sign:{-1,1}){
       double x=sign<0?0:w*.742;rect(x,0,w*.258,h,sign<0?shade(m.wall,1.09):m.shade,ink,.84);
       band({x+.129*w,h*.069},{x+.129*w,h*.93},w*.138,m.tile,leaf,m.trim,2);
    }
    lattice(.27*w,.045*h,.46*w,.85*h,w*.255,m.tile,m.trim,m.tile,ivory,1,seed);
    int n=max(1,int(round(h/(2.4*w))));
    for(int j=0;j<n;j++){
       double y=(j+1)*.86*h/n;
       niche(.5*w,y,.17*w,min(.75*w,.98*h/n),m,seed+j,1,2,false);
       band({0,y+.035*w},{w,y+.035*w},w*.089,m.tile,gold,ivory,1);
    }
    balcony(-.107*w,.083*h,w*1.214,w*.287,m,seed,0);
    rect(w*.13,-w*.17,w*.74,w*.236,m.tile,ink,.82);
   band({w*.09,-w*.086},{w*.91,-w*.086},w*.126,m.tile,leaf,m.trim,0);
   dome({.5*w,-.14*w},w*.54,w*.71,m,seed,0);
    if(facing)feathervane({.49*w,-.7*w},w*.95,w*.81,facing==1?claret:jade,seed);
}
inline void tallHall(double x,double b,double w,double h,Enamel m,int seed,int sign,bool doubleLights=true){
   if(!bounds(x-w*.21,b-h*1.19,x+w*1.31,b+8))return;
   double y=b-h;
   rect(x,y,w,h,m.wall,ink,1.26);
   if(sign){
       double d=min(h*.47,w*.16);Place l({x+(sign==1?w:0),y},{double(sign),-.66},{0,1});
       rect(0,0,d,h,m.shade,ink,1.07);
       lattice(0,.097*h,d,.832*h,d*.28,m.shade,shade(m.shade,1.09),shade(m.shade,.86),tint(m.shade,m.tile,.35),3,seed);
       band({0,h*.065},{d,h*.065},h*.052,m.tile,leaf,ivory,2);
       band({0,h*.946},{d,h*.946},h*.073,m.tile,leaf,m.trim,0);
   }
   int n=max(1,int(round(w/(h*.43))));double d=w/n;
   for(int i=0;i<n;i++){
      double p=x+i*d;if(!bounds(p,y,p+d,b))continue;
      rect(p+.053*d,y+h*.086,d*.894,h*.815,m.shade,m.tile,.96);
      rect(p+.069*d,y+h*.101,d*.862,h*.785,m.wall,leaf,.92);
      if(doubleLights){
          niche(p+.5*d,y+h*.731,d*.324,h*.502,m,seed+i,i%2,1,false);
          roseWindow({p+.5*d,y+h*.161},d*.096,m.trim,m.tile,gold,8);
      }else{
          lattice(p+.101*d,y+h*.133,d*.798,h*.728,d*.369,m.tile,m.trim,lapis,shell,i%2,seed+i);
      }
      if(doubleLights){
         rect(p+.108*d,y+.773*h,d*.784,h*.082,m.tile,ink,.67);
         arabesque({p+.12*d,y+.816*h},{p+.88*d,y+.816*h},h*.072,m.tile,gold,ivory,m.trim,seed+i);
      }
      for(int j:{-1,1})line({p+.5*d+j*d*.46,y+h*.097},{p+.5*d+j*d*.46,b-h*.103},m.tile,.86);
   }
   band({x,y+h*.049},{x+w,y+h*.049},h*.067,m.tile,leaf,m.trim,4);
   arabesque({x,b-h*.053},{x+w,b-h*.053},h*.078,m.tile,leaf,m.trim,ivory,seed);
   roofline(x,y,w,h*.073,m,seed%3);
}
// A low far arcade and garden, seen through the larger ascending terraces.
inline void palaceBeyond(){
    Place remote(cam.camera(1,1,{},.715));
    if(bounds(-760,-1410,4290,920)){
       flagstone(-730,-588,2850,820,0xa7c1a1,0x79977e,72);
       for(int j=0;j<11;j++)cypress({-595.+269.*j,-440.},442.+rnd(j)*266.,107.+rnd(j,9)*94.,53+j,0x367167);
       pavilion(-800,-314,1780,370,9,almondwall,9,4,false,false,1);
       pavilion(964,-391,1360,334,8,lilawall,3,1,false,true,-1);
       drum(1773,-654,384,278,lapislord,3,true);
       portal(1265,-301,495,572,mint,53,true,-1);
       tallHall(1772,-256,1422,459,almondwall,4,1);
       pavilion(2232,-717,1010,339,6,russet,33,1,true,true,-1);
       turret(2735,-812,149,601,mint,11,1);
       cypress({2516,-573},642,129,11);
       cypress({2998,-671},540,143,22);
       fruitTree({2050,-449},391,378,490,ivory,lilac);
       turret(3144,-185,193,1022,almondwall,931,0);
    }
    if(bounds(2980,-2566,6630,-412)){
       tallHall(3250,-785,1520,569,lilawall,23,1);
       dome({3555,-1489},269,266,mint,38,0);
       pavilion(3061,-1196,1033,314,6,almondwall,41,4,true,true);
       drum(4062,-1397,333,392,lapislord,51,false);
       portal(3760,-959,422,687,lapislord,74,true,-1);
       turret(3156,-992,136,714,mint,3,1);
       tallHall(4142,-1269,1233,526,russet,8,1);
       pavilion(4120,-1800,1244,260,8,almondwall,14,4,true,true);
       dome({4702,-2012},304,319,lapislord,1);
       turret(4129,-1397,172,711,mint,7,2);
       drum(4391,-1993,242,225,mint,23,false);
       portal(5169,-1478,469,653,mint,13,false,-1);
       turret(5405,-1648,154,581,lilawall,19,1);
       for(int i=0;i<6;i++)cypress({5295.+i*172,-1478.},669.+133.*sin(i*13.51),129.+17.*sin(i),71+i);
    }
}
inline void orchardBase(){
    if(!bounds(-1200,-923,3590,761))return;
    rect(-1316,-350,5034,1100,0xacc58f);
    flagstone(-1066,-351,4192,96,0xe4d4a0,0xc9af86,31,152);
    meadow(-592,-242,3320,224,28.6,315,0xb4c98c,0x627a4b);
    band({-611,-253},{3210,-253},13.7,lapis,ivory,turquoise,4);
    band({-610,-237},{3210,-237},6.,gold,umber,ivory,1);
    for(int j=0;j<5;j++){
       double x=-382.+j*373.5;
       if(!bounds(x,-637,x+400,-154))continue;
       cypress({x+149,-269},315.+rnd(j)*217,109.+rnd(j,2)*34,j+21,j==2?pine:hunter);
    }
    for(int j=0;j<3;j++){
       double x=-382.+j*771.;
       if(!bounds(x,-533,x+792,-87))continue;
       pavilion(x,-247,722,224,4,palettes[(j*2+1)%6],19+j,4,false,true,j%2?1:-1);
    }
    // Plane of pale lawn. Tufts are deliberately spread more thinly in the
    // white strip where the animal will bolt between palace and runnel.
    meadow(-608,-99,3252,83,41.,813,0,0x6b8659);
    // A small upper rill is lost behind the musicians and the trees.
    if(bounds(1758,-417,2640,-244)){
        band({1738,-349.},{2651,-349.},15.6,lapis,leaf,turquoise,4);
        for(int i=0;i<9;i++){
           double x=1797.+i*98.4;
           rect(x-43,-337,86.,73.,0xb0baa4,0x5b7364,.83);
           rect(x-39,-334,78.,67.,0xf0dbac,leaf,.86);
           roseWindow({x,-301.},24.,0x6b9294,0xbba56c,0xf1e5bc,8,pi*.125);
           for(int j:{-1,1})for(int k:{-1,1})lotus({x+j*30.,-300.+k*23.},7.61,.29*j*k,0xa0b895,ivory,0x897251,false);
        }
        roofline(1770.,-357,878,27.,almondwall,1);
    }
    for(int j=0;j<9;j++){
       double x=-474.+j*387.;
       if(!bounds(x,-177,x+420,-102))continue;
       for(int k=0;k<8;k++){
          P a={x+k*46.,-118.-29.*rnd(j,k)};tuft(a,16.+rnd(k,j)*16.,1+(k*2+j)%5,j*78+k);
       }
    }
    fruitTree({-238,-94},318,351,677,ivory,0xf1aa9a);
    fruitTree({368,-109},334,358,89,0xffdfc8,rose);
    fruitTree({793,-146},277,191,268,ivory,0xf4c29b,1);
    fruitTree({1384,-103},435,442,54,0xffeddc,pink);
    fruitTree({2536,-193},402,362,184,ivory,rose);
    cypress({-323,-104},339,94,415);cypress({283,-177},412,111,113);
    cypress({929,-160},363,103,562);
    cypress({1191,-141},374,78,843);
    cypress({1579,-182},465,134,312);
    cypress({2386,-271},517,89,17);
    gardenSalon();
    openBranch(barkAnchor({-238,-94},318,351,677,.44),.638,4696,-.12,false,0xffefcf,0xf3b385);
    openBranch(barkAnchor({368,-109},334,358,89,.52),.69,9241,.11,true,0xffe6bd,0xf6b996);
    openBranch(barkAnchor({1384,-103},435,442,54,.57),.92,4926,-.21,true,0xffead7,rose);
    herbaceous({328,-110},.81,838,0x933f74);
    herbaceous({767,-115},.66,932,0x7c518e);
    observer({1096,-168},135,true,6,4,Office::Wave,391,.96);
    observer({1740,-122},156,false,3,1,Office::Parasol,614,2.49);
    observer({1854,-141},133,true,2,4,Office::Call,407,2.51);
    for(int j=-2;j<10;j++){
        P p={116.+j*269.+(j==0?19.:0.),-47.-34.*rnd(j,99)};
        if(j==9)p.y=-152.;
        double h=77.+41.*rnd(j);
        if(j%3==0)iris(p,h,j+56);else eglantine(p,h,183+j*52,j%2?0xbf4351:0xcf6e73);
    }
}
inline void terraces(){
    if(!bounds(2362,-2859,7410,375))return;
    if(bounds(2406,-1724,4660,312)){
       paint({{2401,-450},{4580,-450},{4580,296},{2674,296},{2632,-17},{2502,-115}},0xaec48a);
       meadow(2496,-237,444,193,27,936,0,0x6f8056);
       tallHall(2639,-92,1804,461,almondwall,71,-1);
       tallHall(3084,-496,1572,458,lilawall,17,-1);
       pavilion(2615,-460,1032,274,6,russet,21,4,true,true,-1);
       portal(2977,-417,394,497,lapislord,53,false,-1);
       pavilion(3240,-926,804,255,4,mint,14,1,true,true,-1);
       drum(3581,-1087,328,294,mint,71,true);
       turret(3284,-610,126,563,lilawall,16,2);
       turret(3909,-818,125,467,almondwall,42,1);
       for(int j=0;j<8;j++){
          double x=2512+j*189.;
          double y=j<=3?-228.:-602.;
          cypress({x,y},310.+105.*sin(91.4*j),82.+19.*rnd(j,68),j+718,hunter);
       }
       herbaceous({2477,-149},.87,458,0x674972);
       sherbetPot({2582,-201},31.,258,1);
       fruitTree({3145,-234},431,488,196,0xf7dcbd,0xe899ac);
       fruitTree({3606,-592},352,407,386,0xffedc8,0xf5808c);
       portal(3958,-722,369,456,almondwall,61,false,1);
       observer({3028,-385},162,true,4,3,Office::Call,31,3.91);
       observer({3445,-627},163,true,5,1,Office::Wave,44,4.91);
    }
    if(bounds(3756,-2430,6151,-371)){
       // A palace at the elbow of the stair, with seven upturned lamps.
       rect(4036,-1386,1986,1087,0xa0b979);
       meadow(4055,-1098,676,233,32,992,0,0x556c48);
       tallHall(4288,-1094,1321,451,almondwall,54,1);
       tallHall(4615,-1410,998,442,mint,77,1);
       pavilion(3985,-1080,912,285,5,almondwall,6,1,true,true,-1);
       drum(4358,-1304,415,363,lapislord,95,true);
       portal(4399,-1072,358,476,mint,21,false,1);
       turret(4739,-1183,135,626,almondwall,7,1);
       pavilion(4805,-1474,890,309,5,lilawall,26,4,true,true,-1);
       pavilion(5032,-1774,874,273,5,mint,86,1,true,true,1);
       turret(5114,-1591,152,579,russet,4,1);
       drum(5456,-1909,317,286,mint,3,true);
       portal(5026,-1359,373,449,lapislord,139,false,-1);
       fruitTree({4683,-907},285,263,481,0xffdfc7,rose);
       fruitTree({4824,-1127},409,319,915,0xfff3d3,pink);
       cypress({4155,-986},363,95,718);
       cypress({4759,-1059},379,94,579);
       cypress({5215,-1452},391,85,624);
       cypress({5266,-1568},427,89,386);
       cypress({5557,-1740},317,93,291);
       observer({4283,-1034},141,true,2,1,Office::Call,404,6.);
       observer({4350,-1048},122,false,4,3,Office::Perfume,719,6.32);
    }
    if(bounds(5440,-2840,7400,-1476)){
        double y=crest.y;
        cypress({5938,y-91},342,107,584);
        cypress({6719,y-49},512,142,912);
        cypress({7000,y-81},475,97,996);
        turret(5692,y+99,135,403,mint,79,2);
        dome({6175,y-316},302,334,mint,41,0);
        feathervane({5881,y-278},249,179,claret,61);
        feathervane({6529,y-270},201,141,jade,74);
        pavilion(5790,y-85,868,279,4,almondwall,41,0,true,true,1);
        portal(6217,y-97,369,388,lapislord,54,false,-1);
        fruitTree({6834,y-67},306,319,483,0xffecc9,pink);
        fruitTree({7162,y-93},351,297,168,0xf0bcaa,rose,1);
    }
}
}
