#pragma once
#include "snowpine.h"
namespace edition::wood::valley {
inline void frostTwig(Ctx c,Pt a,double theta,double len,double w,Dice& r,int level){
 Pt end=a+polar(theta,len),bend=a+polar(theta+r(-.19,.25),len*.64);
 bar(c,a,bend,end,w,w*.57,0x362d28);
 fill(c,0xf3ecd9,.9);blade(c,a-Pt{0,w*.84},bend-Pt{0,w*1.39},end-Pt{0,w*.5},w*.74,.65);solid(c);
 if(level<1)return;
 frostTwig(c,end,theta+r(-.54,.6),len*r(.53,.9),w*.61,r,level-1);
 double turn=r(.54,1.22)*(r.u()<.5?-1:1);
 frostTwig(c,arc(a,bend,end,.75),theta+turn,len*r(.44,.89),w*.7,r,level-1);
}
inline void home(Ctx c,const Lens&l){
 const P3 site={1550,520,1090};auto R=[&](double x,double y,double z=0){return l(site+P3{x,y,z});};
 Pt base=R(0,0);double mag=l.factor(site.x,site.y,site.z);if(!visible(base,396*mag))return;
 auto quad=[&](Pt a,Pt b,Pt d,Pt e,Ink k,double f=1){
  fill(c,k,f);M(c,a);L(c,b);L(c,d);L(c,e);solid(c);
 };
 auto face=[&](double x,double y,double w,double h,Ink k,double distance=0,double alpha=1.){
  quad(R(x,y,distance),R(x+w,y,distance),R(x+w,y+h,distance),R(x,y+h,distance),k,alpha);
 };
 auto beam=[&](Pt a,Pt b,double w,Ink k){
  pen(c,k,w*mag);hair(c,a,b);line(c);
 };
 // The eaves sit on a broad rocky bench. Its dark stone core continues down
 // the scarp while the snow overhang makes a broken light line at the rim.
 const P3 rim[]={{-171,-42,90},{-152,-16,76},{-141,-12,36},{-128,-16,1},{-141,-20,-17},{-114,-13,-39},{-93,-10,-47},{-48,-12,-42},{-27,-14,-51},{15,-11,-53},{60,-12,-44},{79,-18,-53},{103,-22,-49},{139,-22,-27},{164,-25,5},{164,-39,58}};
 auto rock=[&](int i,double down){
  P3 a=rim[i];return R(a.x+down*(24.+9*sin(i*2.2)),a.y-down*(84.+23.*sin(i*4.29)),a.z-down*16.);
 };
 fill(c,0x263f55);M(c,rock(0,0));for(int i=1;i<16;i++)L(c,rock(i,0));
 L(c,R(142,-321,-12));L(c,R(-73,-261,-23));L(c,R(-161,-192,27));solid(c);
 for(int i=0;i<15;++i){
  quad(rock(i,0),rock(i+1,0),rock(i+1,1),rock(i,1),i%3==2?0x29435a:(i%2==1?0x3e5e75:0x243e52));
  quad(rock(i,0),rock(i+1,0),rock(i+1,.29+.18*cos(i)),rock(i,.31+.13*sin(i)),i%2?0x627f8f:0x506e80,.82);
  fill(c,0xb8c9c6,.83);blade(c,rock(i,.11),rock(i,.2)+Pt{1,2},rock(i,.632),mag*1.6,.42);solid(c);
  fill(c,0x1f3549,.81);cut(c,rock(i,.31),rock(i,.83),mag*2.73,-1.7);solid(c);
 }
 fill(c,0x9eafb2);M(c,rock(0,.24));for(int i=1;i<16;i++)L(c,rock(i,.17+.05*cos(i*3.6)));L(c,R(107,-10,126));L(c,R(-146,-25,122));solid(c);
 fill(c,0xf4e9d2);M(c,rock(0,.02));for(int i=1;i<16;i++){Pt a=rock(i-1,.034),b=rock(i,.038);Q(c,lerp(a,b,.62)+Pt{0,-2.1*mag},b);}L(c,R(107,-8,126));L(c,R(-146,-23,122));solid(c);
 quad(R(-93,-8,86),R(-126,-9,66),R(-106,-12,-23),R(103,-8,-37),0x90a2a7,.55);
 quad(R(-90,3,0),R(-89,3,89),R(-89,-10,91),R(-90,-12,0),0x3d352c);
 quad(R(-92,-2,-32),R(89,-2,-32),R(86,-11,-32),R(-90,-13,-32),0x554839);
 for(double x:{-87.,-49.,-16.,18.,51.,82.})beam(R(x,-2,-29),R(x,-17,-29),4.6,0x352724);
 // Half-hidden below the bluff. Five shoji panels, the narrow transom, and
 // three nearly weightless sheets catch the winter sun outside the eaves.
 quad(R(-89,0,0),R(-89,0,87),R(-89,55,87),R(-89,55),0x382e29);
 quad(R(-87,3),R(89,3),R(89,-6,-32),R(-87,-6,-32),0x817154);
 face(-89,0,178,57,0x362e29);
 for(int i=0;i<5;i++){
  double x=-80+i*32;
  if(i!=3){
   face(x+1,7,30,33,0xf3bf75,-1.);
   face(x+1,8,30,19,0xfceabd,-1.,.48);
   for(int j=1;j<4;j++)face(x+8*j,7,.72,33,0x71492f,-2);
   for(int j=1;j<8;j++)face(x+1,7+4.125*j,30,.48,0x81583a,-2);
   face(x+1,32,30,8,0x6b402d,-2,.3);
  }else{
   face(x+2,7,28,33,0x5e4734,-1);
   face(x+2,9,28,6,0xc88442,-2);
   face(x+18,15,3,8,0xffda8e,-3);
  }
  face(x+1,43,30,7.5,0xc98c4b,-1);
  for(int j=1;j<3;++j)face(x+1,43+2.47*j,30,.54,0x4d3625,-2);
  for(int j=1;j<8;++j)face(x+4*j,43,.63,8,0x4d3625,-2.3);
  face(x-1.7,4,3.2,48,0x261f20,-3);
 }
 for(int i=0;i<13;i++)beam(R(-89,1,i*6.8),R(-89,54,i*6.8),.94,0x655344);
 quad(R(-89,18,26),R(-89,18,67),R(-89,38,67),R(-89,38,26),0xc7894c);
 for(int i=0;i<8;i++)beam(R(-90,18,25.+6*i),R(-90,39,25.+6*i),1.62,0x3d3227);
 for(int i=0;i<4;i++)beam(R(-90,18.+7*i,26),R(-90,18.+7*i,67),1.02,0x332721);
 beam(R(-91,40,22),R(-91,40,72),3.81,0x152331);
 for(double x:{-86.,-15.,81.})face(x,0,4.3,57,0x2c2421,-13);
 for(int k=0;k<3;k++)face(-89,2+k*1.8,178,1.09,0x71533e,-14);
 // Curve and weight of the grey tile roof.
 Pt ridgeL=R(-97,88,45),ridgeR=R(98,88,45),eaveL=R(-105,52,-22),eaveR=R(105,52,-22);
 quad(R(-91,47,0),R(-91,47,91),R(-97,88,44),R(-97,88,44),0x45362a);
 quad(eaveL,ridgeL,R(-104,52,107),R(-91,49,50),0x31485b);
 fill(c,0x182b3b);M(c,eaveL);Q(c,R(0,46,-22),eaveR);L(c,ridgeR);Q(c,R(0,83,45),ridgeL);solid(c);
 for(int i=0;i<43;i++){
  double a=i/42.;Pt p=lerp(eaveL,eaveR,a)+Pt{0,mag*std::sin(pi*a)*2.8};
  fill(c,0x95a6a5);dot(c,p.x,p.y,mag*1.29,mag*.86);
  beam(p,lerp(ridgeL,ridgeR,a),.37,0x526679);
 }
 fill(c,0x8ea8ba);M(c,eaveL-Pt{0,1.5*mag});Q(c,R(0,52,-22),eaveR-Pt{0,1.5*mag});
 L(c,ridgeR-Pt{0,6*mag});Q(c,R(0,88,45),ridgeL-Pt{0,6*mag});solid(c);
 fill(c,0xfef2d6);M(c,eaveL-Pt{2,4.4*mag});Q(c,R(-9,54,-22),eaveR-Pt{0,5.1*mag});
 L(c,ridgeR-Pt{0,7.6*mag});Q(c,R(-4,90,45),ridgeL-Pt{1,7.3*mag});solid(c);
 beam(ridgeL-Pt{2,7.3*mag},ridgeR-Pt{0,7.6*mag},2.8,0x6e8794);
 beam(ridgeL-Pt{1,9*mag},ridgeR-Pt{0,9.4*mag},3.1,0xf3ead2);
 Dice wood(8318);
 for(int i=0;i<51;i++){
  double x=wood(-93,90),k=wood(.1,.89);Pt a=lerp(lerp(ridgeL,ridgeR,(x+96)/192.),lerp(eaveL,eaveR,(x+96)/192.),k);
  Pt b=lerp(a,lerp(eaveL,eaveR,(x+96)/192.),wood(.07,.74));
  fill(c,i%4?0xbccaca:0xfffbed,wood(.13,.58));cut(c,a,b,mag*wood(.37,2.8));solid(c);
 }
 for(int j=0;j<16;j++){
  double k=j/16.;Pt a=lerp(eaveL,eaveR,k);
  fill(c,0xfbeed6,.9);drift(c,a.x-mag*3,a.y-mag*3.7,mag*15,mag*2.81);solid(c);
 }
 // A miniature of the day’s work, swaying on the same string.
 Pt left=R(-81,40,-18),right=R(84,41,-18);
 pen(c,0x251f1f,.74*mag);M(c,left);Q(c,R(0,34,-18),right);line(c);
 for(int i=0;i<4;++i){
  double k=.152+i*.219;Pt p=arc(left,R(0,34,-18),right,k);
  push(c);shift(c,p.x,p.y);scale(c,mag*1.14,mag*1.07);CGContextRotateCTM(c,-.03+.044*sin(l.t*2.1+i*1.3));
  fill(c,0xf7e3bc);rect(c,-10,0,20,13.33);fill(c,0xd46938);dot(c,.1,5.3,3.73,3.73);
  fill(c,0x628899);rect(c,-9.37,7.1,18.74,5.45);fill(c,0x173956);rect(c,-9.37,10,18.74,2.43);
  fill(c,0xf5edd5);dot(c,-3.1,7.4,2.,1.1);dot(c,3.1,7.4,2.,1.1);fill(c,0x463524);rect(c,-.54,-1.9,1.16,3.4);
  pop(c);
 }
 Dice r(651);
 frostTwig(c,R(102,-2,-20),-1.93,21*mag,2.83*mag,r,5);
 frostTwig(c,R(104,-2,-20),-1.36,35*mag,3.64*mag,r,4);
}
inline void shoulder(Ctx c,const Lens& l){
 if(l.t<1.23)return;
 static const Curve shape={{804,0},{871,91},{947,126},{988,193},{1034,209},{1091,302},{1166,320},{1238,366},{1325,397},{1402,498},{1441,512},{1452,521},{1545,520},{1663,520},{1690,507},{1818,459},{1953,397},{2012,373},{2275,364},{2836,276},{3610,212},{4424,53}};
 auto world=[&](double x,double f=0.){
  double noise=wrinkle(x*.026,178)*5.3+wrinkle(x*.126,149)*2.7;
  double z=1040+45*std::sin(x*.0082)+.15*(x-1550)-f*269;
  return P3{x-112*f,at(shape,x)*(1-f*.92)+noise,z};
 };
 auto pt=[&](double x,double v){return l(world(x,v));};
 if(!visible(pt(1312,0),730)&&!visible(pt(1581,0),680))return;
 M(c,pt(806,0));for(int x=806;x<=3806;x+=5)L(c,pt(x,0));L(c,15000,10300);L(c,pt(806,1.9));close(c);
 push(c);CGContextClip(c);wash(c,0x365878,0x102839,pt(1514,0).y,pt(1514,.61).y);
 Dice r(44188);
 for(int j=0;j<93;j++){
  double x=r(810,2560),w=r(8,106);Pt a=pt(x,0),b=pt(x+w,0),u=pt(x-r(60,190),r(.39,1.1));
  fill(c,j%4==0?0x85a4aa:0x0e2336,r(.09,.57));M(c,a);L(c,b);Q(c,pt(x+w,.28),u);L(c,pt(x,.21));solid(c);
 }
 for(int j=0;j<187;j++){
  double x=r(810,2273),s=r(.018,.58);
  Pt a=pt(x,s),b=pt(x-17,s+.067),e=pt(x-51,s+r(.09,.37));
  fill(c,j%3?0x7999a9:0xdee6d6,r(.13,.56));blade(c,a,b,e,r(.5,3.3),.32);solid(c);
 }pop(c);
 for(int i=0;i<61;i++){
  double x=872+i*22.+7*std::sin(i*.91);P3 z=world(x);Pt p=l(z);
  if(!visible(p,446))continue;Dice q(i+128);
  double ht=l.factor(z.x,z.y,z.z)*q(26,73);fir(c,p,ht,0x143048,0x94acaf,q);
 }
 for(double x:{1096.,1254.,1377.,1443.,1713.,1828.,1900.,2046.}){
  P3 p=world(x);double h=(x==1828?173.:x==1377?146.:92.)*l.factor(p.x,p.y,p.z);
  blackPine(c,l(p),h,44*sin(x),int(x+16),.34);
 }
 // Lit shelf on which the shop sits. The cutting edge turns into a trail.
 for(int k=0;k<2;k++){
  fill(c,k?0xf8ebd0:0x8da9b5);
  M(c,pt(844,0));for(int x=856;x<=2560;x+=8)L(c,pt(x,-.008));
  for(int x=2560;x>=844;x-=13)L(c,pt(x,k?.022:.058)+Pt{0,2.7*sin(x*.06)});solid(c);
 }
 home(c,l);
 for(int j=0;j<11;j++){
  double x=1141+j*37,mag=l.factor(x,at(shape,x),1050);Pt p=pt(x,.04);
  fill(c,0xf8ecd6,.91);linecut(c,p.x,p.y,mag*53,mag*4.6,-3,0);solid(c);
 }
}
} // namespace
