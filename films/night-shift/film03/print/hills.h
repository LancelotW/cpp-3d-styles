#pragma once
#include "motion.h"
namespace edition::wood {
using Curve=std::vector<Pt>;
inline double at(const Curve& p,double x){
 auto i=std::upper_bound(p.begin(),p.end(),x,[](double a,Pt b){return a<b.x;});
 if(i==p.begin())return p[0].y;
 if(i==p.end())return p.back().y;
 Pt b=*i,a=*(i-1);return mix(a.y,b.y,(x-a.x)/(b.x-a.x));
}
inline void contour(Ctx c,const Curve& p,double bottom){
 M(c,p[0]);for(size_t i=1;i<p.size();i++)L(c,p[i]);L(c,p.back().x,bottom);L(c,p[0].x,bottom);close(c);
}
inline Curve tooth(const Curve& p,double roughness,int seed,double step=4){
 Curve out;
 for(double x=p.front().x;x<=p.back().x;x+=step){
  double y=at(p,x)+roughness*(wrinkle(x*.028,seed)*6+wrinkle(x*.11,seed+712)*3.5+wrinkle(x*.43,seed+354)*1.85+wrinkle(x*.9,seed+77)*.69);
  out.push_back({x,y});
 }
 return out;
}
inline void range(Ctx c,const Curve& profile,double rough,int seed,Ink deep,Ink low,Ink cap,Ink shade,double depth,double bottom=830){
 Curve p=tooth(profile,rough,seed,2.6);
 Dice a(seed);push(c);contour(c,p,bottom);CGContextClip(c);
 double high=1000;for(auto& q:p)high=std::min(q.y,high);
 wash(c,deep,low,high,high+280);
 // Individual rays of slate and ice sloping out from each ridge.
 for(size_t i=1;i+1<profile.size();i++){
  Pt summit=profile[i];
  if(summit.y>profile[i-1].y||summit.y>profile[i+1].y)continue;
  double scale=depth*a(.51,1.16),dir=summit.x<770?-1:1;
  double base=a(-.28,.23);
  for(int j=0;j<19;j++){
   double pos=-1.+j/9.+a(-.08,.08);
   Pt start=summit+Pt{scale*pos*a(.15,.35),a(-9,4)};
   double ang=pos*1.37+base-dir*.1;
   Pt kick={a(-.19,.19)*scale,0};
   Pt end=start+Pt{ang*scale,scale}*a(.49,1.64);
   double b=a(.074,.29)*scale;
   Pt d=start+Pt{b,0};
   Pt f=lerp(start,end,a(.21,.55))+kick;
   Pt g=lerp(f,end,a(.22,.79))-kick*a(.04,.52);
   fill(c,j%3==1?low:deep,a(.21,.7));
   M(c,start);L(c,f);L(c,g);L(c,end);L(c,lerp(d,end,.68)+Pt{b*.45,0});L(c,f+Pt{b*.32,0});L(c,d);solid(c);
  }
 }
 for(double x=p.front().x;x<p.back().x;){
  double bar=a(10,51);if(depth<60)bar*=.7;
  double y=at(p,x);double dir=x<780?-1:1;
  double hi=lim((high+200-y)/170,.08,1);
  double t=lerp(Pt{0,.3},Pt{0,1},hi).y*depth;
  double sl=lim((at(p,x+50)-at(p,x-50))/100.,-.92,.92);
  double dx=(sl*2.0-dir*.68+a(-.5,.41))*t;
  double dy=t*a(.34,1.24);
  Pt b={x+bar*.5+dx*.26,y+dy*.44};
  Pt end={x+bar+dx,y+dy};
  Pt start={x+bar*.5,y};
  fill(c,sl>-.12?cap:shade,a(.67,.99));
  M(c,x,y-18);L(c,x+bar+4,at(p,x+bar)-16);
  L(c,x+bar+2,at(p,x+bar)+6);
  L(c,b+Pt{bar*.55,0});L(c,lerp(b,end,.59)+Pt{bar*.28,2});
  L(c,end+Pt{bar*.19,0});L(c,lerp(b,end,.44));L(c,b+Pt{-bar*.08,3});
  L(c,b+Pt{-bar*.25,-3});L(c,lerp(b,start,.43)+Pt{-bar*.49,0});L(c,x,at(p,x)+6);solid(c);
  for(int j=0;j<5;j++){
   double off=a(-.7,.7)*bar,dl=a(.4,1.51);Pt st=start+Pt{off,3};
   Pt ed=lerp(st,end+Pt{off*1.5,0},dl);
   fill(c,j==0?deep:(j==1?shade:cap),a(.4,.91));blade(c,st,b+Pt{off+a(-11,11),0},ed,a(.43,j?2.7:6));solid(c);
  }
  x+=bar*.86;
 }
 // Run the cutting knife along the skyline to keep the snow cap unbroken.
 fill(c,cap,.91);M(c,p.front());
 for(auto q:p)L(c,q.x,q.y-3);
 for(auto i=p.rbegin();i!=p.rend();++i)L(c,i->x,i->y+2+(4+4*wrinkle(i->x*.029,seed))*lim((high+190-i->y)/152,.17,1.));
 solid(c);
 pop(c);
 pen(c,deep,.84,.6);M(c,p[0]);for(auto q:p)L(c,q);line(c);
}
inline void firshape(Ctx c,double x,double y,double h,double width,double lean,double jitter){
 M(c,x+lean,y-h);
 for(int sgn=1;sgn>=-1;sgn-=2){
  for(int k=0;k<6;k++){
   double t=sgn==1?k/6.:(5-k)/6.;
   double stretch=width*(.19+t*.75+.07*sin(jitter+k));
   double xx=x+lean*(1-t);
   if(sgn==1)L(c,xx+sgn*.37*stretch,y-h*(1.-t));
   L(c,xx+sgn*stretch,y-h*(.84-t));
   if(sgn==-1)L(c,xx+sgn*.35*stretch,y-h*(1.-t));
  }
  if(sgn==1)L(c,x,y-h*.06);
 }
 close(c);
}
inline void fir(Ctx c,Pt root,double h,Ink leaves,Ink snow,Dice& r){
 double w=h*r(.124,.211),lean=h*r(-.075,.055);r.u();
 double x=root.x,y=root.y;
 fill(c,leaves);cut(c,{x,y+h*.05},{x+lean,y-h},h*.034);solid(c);
 r.u(); // Maintain the grain sequence of the matched impression.
 for(int j=0;j<8;j++){
  double dist=j*.106;Pt p={x+lean*(1-dist),y-h*(1-dist)};
  for(int side:{-1,1}){
   Pt b=p+Pt{0,r(-.047,.04)*h};double length=(.17+dist)*r(.7,1.46)*w;
   Pt z=b+Pt{length*side,h*r(.07,.178)};
   Pt q=lerp(b,z,.62)+Pt{side*h*.015,r(.003,.047)*h};
   fill(c,leaves);M(c,b);Q(c,q,z);
   L(c,z+Pt{-side*length*.27,-.016*h});L(c,z+Pt{-.243*side*length,.037*h});
   Q(c,b+Pt{side*.11*length,.14*h},b+Pt{-side*.022*h,.045*h});solid(c);
   fill(c,snow,r(.25,.79));
   M(c,b.x,b.y-h*.009);Q(c,q+Pt{0,-.023*h},z+Pt{0,-h*.009});
   L(c,lerp(z,b,.21)+Pt{0,.015*h});L(c,lerp(z,b,.37)+Pt{0,-.002*h});
   Q(c,b+Pt{length*side*.71,.14*h},b+Pt{0,.018*h});solid(c);
  }
 }
}
inline void woodline(Ctx c,Curve profile,Ink dark,Ink pale,Ink snow,double h,int seed,double bottom=740){
 Curve p=tooth(profile,.37,seed,3);
 Dice r(seed);push(c);contour(c,p,bottom);CGContextClip(c);
 wash(c,dark,pale,p[p.size()/3].y-100,bottom);pop(c);
 fill(c,dark,.94);
 int i=0;
 for(double x=p.front().x;x<p.back().x;){
  double size=h*r(.29,1.13)*(.85+.38*wrinkle(x*.028,seed));
  firshape(c,x,at(p,x)+size*.23,size,size*r(.11,.28),r(-1.5,1.5),r(0,6.3));if(++i%64==0)solid(c);
  x+=r(.054,.18)*h+.65;
 }
 solid(c);
 for(int k=0;k<2;k++){
  fill(c,k?pale:snow,k?.41:.59);
  for(double x=p.front().x;x<p.back().x;){
   double y=at(p,x),d=r(.3,1)*h;
   cut(c,{x,y-d*.37},{x+r(-2,1),y+r(.12,1.7)*h},r(.26,1.7));
   x+=r(1.8,8);
  }solid(c);
 }
}
inline void gable(Ctx c,double x,double y,double w,Ink wall,Ink snow){
 double h=w*.45;
 fill(c,wall);rect(c,x-w*.43,y-h*.52,w*.87,h*.52);
 fill(c,0x8b8877);M(c,x-w*.37,y-h*.53);L(c,x-w*.14,y-h*.94);L(c,x+w*.09,y-h*.53);solid(c);
 fill(c,wall);M(c,x-w*.53,y-h*.43);L(c,x-w*.19,y-h*1.02);L(c,x+w*.25,y-h*1.02);L(c,x+w*.55,y-h*.43);L(c,x+w*.03,y-h*.43);L(c,x-w*.16,y-h*.86);solid(c);
 fill(c,snow);M(c,x-w*.59,y-h*.515);Q(c,x-w*.44,y-h*.62,x-w*.21,y-h*1.12);
 L(c,x+w*.22,y-h*1.12);Q(c,x+w*.35,y-h*.78,x+w*.52,y-h*.51);L(c,x+w*.012,y-h*.54);L(c,x-w*.18,y-h*.93);solid(c);
 fill(c,0xf6c47d,.92);rect(c,x-w*.23,y-h*.36,w*.085,h*.23);rect(c,x+w*.11,y-h*.34,w*.17,h*.15);
 fill(c,snow,.83);rect(c,x-w*.42,y-1,w*.79,1.8);
}
inline void mountain(Ctx c,const View& v){
 push(c);v.project(c,.57);
 range(c,{{-1100,480},{-540,316},{-196,440},{-71,365},{40,386},{142,319},{245,406},{322,387},{362,409},{378,401},{456,453},{549,426},{589,469},{618,456},{714,495},{814,545},{972,489},{1057,498},{1137,446},{1165,462},{1179,453},{1299,402},{1378,425},{1487,344},{1578,337},{1783,468},{1992,340},{2382,435},{2875,364}},
 .59,872,0x7c99a9,0xbfc6b8,0xf9e9ca,0xd1dcce,65);
 pop(c);
 push(c);v.project(c,.64);
 range(c,{{-900,370},{-470,294},{-175,384},{-52,404},{49,381},{135,426},{184,462},{242,434},{304,457},{359,473},{393,471},{488,517},{541,513},{652,567},{727,559},{820,590},{956,574},{1193,483},{1263,464},{1316,435},{1354,408},{1384,416},{1422,374},{1472,343},{1496,303},{1511,307},{1543,283},{1561,292},{1577,284},{1623,334},{1656,349},{1717,396},{1801,342},{1842,346},{1970,407},{2330,337},{2700,410}},
 .76,238,0x385f7c,0x98b0b6,0xf5edd5,0xb1c7cb,108);
 cloud(c,{-255.+v.time*2.3,459},866,26,-.003,-2,0xfdecd0,.73,862);
 cloud(c,{1093.+v.time*2.3,475},1072,27,.002,-2,0xf7e7c6,.59,1062);
 pop(c);
 push(c);v.project(c,.70);
 woodline(c,{{-920,465},{-121,543},{122,494},{183,508},{261,502},{365,542},{446,536},{559,582},{694,598},{911,614},{1117,565},{1296,516},{1331,508},{1419,495},{1546,511},{1657,449},{1716,458},{1800,438},{2690,430}},0x416987,0x9fb6bc,0x97afb7,13.7,598);
 cloud(c,{18.+v.time*3,553},788,16,-.001,0,0xf4e6cc,.42,985);
 cloud(c,{683.+v.time*3,567},752,23,-.001,0,0xffebc6,.46,845);
 pop(c);
 push(c);v.project(c,.78);
 woodline(c,{{-800,537},{-116,470},{-7,482},{74,515},{226,548},{341,557},{475,598},{523,601},{663,616},{751,627},{929,624},{1113,607},{1220,577},{1363,569},{1434,561},{1525,534},{1550,540},{1658,520},{1840,518},{2800,478}},0x214a6a,0x628ca0,0x8babb4,24.6,665);
 Dice r(6332);
 for(int j=0;j<6;++j){
  double x=r(1372,1540),y=633+r(-6,1);
  gable(c,x,y,r(15,54),0x254058,0xf7efd8);
 }
 for(int j=0;j<97;++j){
  double x=r(1020,1818);double h=r(24,67)*lim((x-1070)/580,.3,1.1);
  if(x>1250&&x<1470)h*=.39;
  fir(c,{x,r(625,639)},h,0x173b58,0xa6bdc3,r);
 }
 for(int j=0;j<55;j++){double x=r(-30,395);fir(c,{x,628},r(28,91),0x173b58,0xa3bac1,r);}
 // A snowy thread between mountain and evening water.
 fill(c,0xd3dcca);M(c,-960,642);Q(c,250,602,708,641);Q(c,1169,630,1303,627);Q(c,1550,633,2700,604);L(c,2700,790);L(c,-960,790);solid(c);
 fill(c,0xf7edd6);M(c,-960,653);Q(c,181,621,727,648);Q(c,1137,639,1491,634);Q(c,1694,635,2700,618);L(c,2700,740);L(c,-960,740);solid(c);
 pop(c);
}
}
