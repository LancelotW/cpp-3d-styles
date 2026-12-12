#pragma once
#include "marsh.h"
namespace edition::wood {
inline Pt arc(Pt a,Pt b,Pt d,double t){return a*sq(1-t)+b*(2*t*(1-t))+d*sq(t);}
inline Pt bend(Pt a,Pt b,Pt c,Pt d,double t){
 double m=1-t;return a*(m*m*m)+b*(3*m*m*t)+c*(3*m*t*t)+d*(t*t*t);
}
inline void tuft(Ctx c,Pt begin,double length,double theta,double curling,double open,int seed){
 Dice r(seed);Pt axis=polar(theta,length),tip=begin+axis,b=begin+polar(theta-curling,length*.63);
 // A slender arch, then seed laterals spring off it in pairs.
 fill(c,0x402e24);blade(c,begin,b,tip,length*.014,.64);solid(c);
 for(int i=0;i<23;++i){
  double k=(i+r(.14,.9))/24.,spread=(i%2==1?-1:1)*r(.041,.164)*open;
  double f=std::min(1.19,k+r(.23,.46));
  Pt core=arc(begin,b,tip,k),dir=(arc(begin,b,tip,k+.04)-core).unit();
  Pt end=arc(begin,b,tip,f)+dir.perp()*(length*spread*(1.31-k));
  Pt q=lerp(core,end,.48)-Pt{0,length*r(.02,.069)};
  fill(c,i%3==2?0xaf7342:0x684325,.93);
  blade(c,core,q,end,length*.013,.32);solid(c);
  for(int h=0;h<7;++h){
   double u=(h+r(.07,.9))/7.;
   Pt at=arc(core,q,end,u),t=lerp(q-core,end-q,u).unit();
   Pt z=at+(t+t.perp()*r(-.5,.5))*(length*r(.042,.132)*(1.05-.32*k));
   int j=r.range(8);
   Ink ink=(j<=1?Ink(0x784922):(j<=3?Ink(0xc68d46):(j<=6?Ink(0xe5ba72):Ink(0xffedb5))));
   if((at.y-core.y)*.12<0&&j>3)ink=0xf4d99e;
   fill(c,ink,r(.76,1));
   blade(c,at,lerp(at,z,.36)+Pt{.5,-.13},z,length*r(.007,.02),.42);solid(c);
  }
  if(i%3==1){
   fill(c,0xffefcf,.89);
   blade(c,core+Pt{0,-length*.014},q-Pt{0,length*.014},end,length*r(.005,.014));solid(c);
  }
 }
}
inline void reed(Ctx c,const View&v,Pt root,Pt ctrl,Pt head,double plume,double angle,double flex,double width,int seed,double motion=1){
 Dice r(seed);double phase=root.x*.019+head.x*.005,q=sin(v.time*1.58+phase)+.42*sin(v.time*2.713+phase+1.2)+.3*sin(v.time*5.39+phase*.65);
 double y=root.y-head.y,a=(v.live*q*.041+v.wind*.058)*motion;
 head.x+=a*y;head.y+=a*(head.x-root.x)*.89;
 ctrl.x+=a*y*.2;
 auto u=(head-root).unit().perp();
 fill(c,0x443524);blade(c,root,ctrl,head,width*1.04,.71,.19);solid(c);
 fill(c,0xc79c59);blade(c,root+u*(width*.29),ctrl+u*(width*.26),head,width*.27,.7,.13);solid(c);
 if(plume>0){
  tuft(c,head,plume,angle+a*1.04,flex,1.15,seed+198);
 }
 for(int i=0;i<4;i++){
  double f=i*.178+r(.02,.16);
  Pt p=arc(root,ctrl,head,f);
  double s=i%2==0?-1:1;
  double len=r(.23,.47)*y*(1.-f*.38);
  Pt e=p+Pt{len*(s*r(.39,.97)+a),-len*r(-.16,.71)};
  Pt k=lerp(p,e,.5)+Pt{-s*.19*len,-len*r(.27,.71)};
  Ink colour=i%3?0x6f502c:0x493927;
  double sw=width*r(.94,2.47);
  fill(c,colour);blade(c,p,k,e,sw,.08);solid(c);
  fill(c,i%3?0xdfb870:0x987340);blade(c,p,k+Pt{0,-sw*.09},e,sw*.47,.1);solid(c);
  fill(c,0x3e3021);cut(c,p,lerp(p,e,.13),width*.81,s*.7);solid(c);
  if((i+seed)%3==1&&sw>2.3){
   fill(c,0xefe6ce,.94);
   Pt snowA=arc(p,k,e,.21),snowE=arc(p,k,e,.93);
   Pt mid=arc(p,k,e,.56);
   blade(c,snowA-Pt{0,sw*.34},mid*2.-(snowA+snowE)*.5-Pt{0,sw*.9},snowE,sw*.66,.12);solid(c);
  }
 }
}
inline void scattergrass(Ctx c,const View&v,Pt root,double tall,double along,int count,int seed,double scale){
 Dice r(seed);
 for(int i=0;i<count;++i){
  double z=r(.3,1.03),x=root.x+r(-along,along),y=root.y+r(-8,11);
  double lean=r(-.55,.43)*z*tall;
  double d=(r(-.2,.2)+.36*sin(.01*x+1.))*.26*tall;
  double tilt=lean*.42+z*.11*tall;
  Pt b={x+tilt,y-z*tall*r(.51,.84)},e={x+lean+d,y-z*tall};
  int s=(e.x>b.x)?1:-1;
  double theta=-pi/2+s*r(.28,1.24);
  double k=(i%4==3)?r(.11,.23)*tall*z:0;
  reed(c,v,{x,y},b,e,k,theta,s*.38,r(1,3.5)*scale,seed+143*i,1.35);
 }
}
inline void windbank(Ctx c,const View&v){
 push(c);v.project(c,1.12);
 scattergrass(c,v,{-5,994},350,162,22,941,.93);
 scattergrass(c,v,{1770,967},301,135,26,942,.87);
 flat(c,-68,1000,652,36,0xe0e1d5,0x6c8c9b,168,0,v);
 flat(c,1810,978,549,28,0xe7e7dd,0x7493a2,169,0,v);
 pop(c);
}
inline void shore(Ctx c,const View&v){
 push(c);v.project(c,1.24);
 // A screen of tall silvergrass on the near side of the inlet.
 scattergrass(c,v,{-70,1260},432,249,25,409,1.15);
 scattergrass(c,v,{1965,1210},485,194,23,119,1.3);
 fill(c,0x466683);M(c,-1200,1016);Q(c,1,1021,168,1086);Q(c,210,1092,294,1103);Q(c,382,1137,470,1141);L(c,409,1155);L(c,601,1182);L(c,865,1207);L(c,864,1820);L(c,-1200,1800);solid(c);
 fill(c,0x89a9b8);M(c,-1200,1000);Q(c,-30,1006,160,1072);Q(c,299,1099,444,1135);Q(c,354,1142,410,1143);
 L(c,608,1178);L(c,544,1180);L(c,759,1203);L(c,918,1238);L(c,918,1800);L(c,-1200,1800);solid(c);
 fill(c,0xf6edda);M(c,-1200,936);Q(c,-121,960,71,1022);Q(c,197,1046,328,1113);L(c,289,1111);L(c,409,1132);Q(c,282,1119,293,1133);Q(c,370,1153,526,1172);L(c,483,1176);L(c,732,1205);L(c,860,1240);L(c,876,1800);L(c,-1200,1800);solid(c);
 fill(c,0xb6c7c5,.59);drift(c,-287,1136,710,46);drift(c,114,1213,606,30);solid(c);
 fill(c,0x517a92);M(c,1278,1196);Q(c,1459,1169,1533,1124);L(c,1452,1129);Q(c,1552,1103,1629,1095);L(c,1587,1092);Q(c,1857,1040,1978,1009);L(c,2800,1111);L(c,2800,1800);L(c,1194,1800);solid(c);
 fill(c,0x9eb9c4);M(c,1149,1238);Q(c,1297,1162,1514,1130);Q(c,1540,1118,1481,1123);Q(c,1573,1098,1651,1097);L(c,1629,1087);Q(c,1857,1014,1963,989);L(c,2800,1085);L(c,2800,1800);L(c,1194,1800);solid(c);
 fill(c,0xf6edda);M(c,1283,1221);Q(c,1350,1169,1554,1139);L(c,1513,1138);Q(c,1578,1120,1531,1116);Q(c,1609,1096,1668,1095);L(c,1670,1083);Q(c,1819,1016,1958,961);L(c,2800,1034);L(c,2800,1800);L(c,1112,1800);solid(c);
 fill(c,0xb3c8cb);linecut(c,1487,1181,512,27,-32,-18);linecut(c,1373,1173,301,9,-26,-7);solid(c);
 // The strongest arch is on the left, answering a shorter stem on the right.
 reed(c,v,{116,1159},{35,808},{112,577},131,-.37,.83,5.2,12);
 reed(c,v,{21,1084},{87,742},{30,520},113,-1.25,.6,3.98,913);
 reed(c,v,{38,1134},{107,785},{221,696},129,.058,.74,4.6,97);
 reed(c,v,{123,1142},{178,955},{353,887},97,.28,.68,3.9,109);
 reed(c,v,{219,1190},{173,958},{293,805},76,-.36,.69,4.2,102);
 reed(c,v,{96,1147},{69,873},{191,713},106,-.99,.76,3.6,98);
 reed(c,v,{1770,1189},{1850,859},{1721,480},154,-2.6,-.69,4.6,45);
 reed(c,v,{1799,1124},{1739,847},{1575,666},121,-2.74,-.65,5.9,111);
 reed(c,v,{1903,1141},{1748,952},{1612,812},103,-3.12,-.68,5.6,123);
 reed(c,v,{1689,1141},{1832,835},{1773,626},121,-1.84,-.62,4.11,38);
 scattergrass(c,v,{57,1199},225,245,20,114,1.3);
 scattergrass(c,v,{1812,1230},203,149,13,154,1.35);
 pop(c);
}
}
