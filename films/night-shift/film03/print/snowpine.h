#pragma once
#include "escarpment.h"
namespace edition::wood::valley {
inline void bar(Ctx c,Pt a,Pt b,Pt d,double w1,double w2,Ink ink){
 Pt p=(b-a).unit().perp()*w1,q=(d-b).unit().perp()*w2;
 Pt m=(p+q)*.47;fill(c,ink);
 M(c,a+p);Q(c,b+m,d+q);L(c,d-q);Q(c,b-m,a-p);solid(c);
}
inline void crown(Ctx c,Pt base,double width,double thickness,double skew,Dice&r,Ink dark,Ink snow){
 double w=width*.5,h=thickness;
 Pt q={base.x,base.y};
 std::array<Pt,21> ridge;
 double t=r(0,7.);
 for(int j=0;j<=20;j++){
  double u=j/20.,a=2*u-1;
  double k=(.06+.86*std::pow(std::max(0.,sin(u*pi)),.58))*(.84+.12*sin(t+u*17)+r(-.13,.11));
  ridge[j]={q.x+w*a,q.y-h*k+skew*a};
 }
 fill(c,dark);M(c,ridge[0]);for(auto p:ridge)L(c,p);
 for(int j=19;j>=0;j--){auto p=ridge[j];L(c,p.x,q.y+skew*(j/10.-1.)+h*r(-.07,.21));}
 solid(c);
 fill(c,dark,.98);
 for(int i=0;i<31;i++){
  double deg=r(-1,1),x=q.x+w*deg,k=r(.2,.6);
  Pt a={x,q.y+skew*deg-h*r(.03,.21)},b=a+Pt{w*(r(-.19,.17)+.16*deg),k*h};
  cut(c,a,b,std::max(.61,h*r(.031,.122)),r(-.8,.8));
 }solid(c);
 fill(c,0x72919f,.72);
 for(int i=0;i<15;i++){
  Pt a=ridge[r.range(20)];a.y+=r(.33,.72)*h;Pt b=a+Pt{r(-.16,.08)*w,-r(.17,.33)*h};
  cut(c,a,b,std::max(.5,h*.061));
 }solid(c);
 fill(c,snow,.98);
 M(c,ridge[0]-Pt{1,.08*h});for(int j=1;j<=20;j++){auto p=ridge[j];Pt mid=lerp(p,ridge[j-1],.5);Q(c,mid.x,mid.y-.1*h,p.x,p.y-.056*h);}
 for(int j=19;j>=0;j--){Pt p=ridge[j];double lo=h*std::sin(pi*j/20.)*r(.25,.62);
  Q(c,p.x+w*.027,p.y+lo*1.1,p.x,p.y+lo);}
 solid(c);
 fill(c,0xfdf3dc,.82);
 for(int k=0;k<6;k++){
  Pt a=ridge[r.range(13)+3];linecut(c,a.x-w*.2,a.y+h*.085,w*r(.14,.41),r(.038,.106)*h,-h*.03,.46);
 }solid(c);
}
inline void blackPine(Ctx c,Pt root,double h,double lean,int seed,double far=0){
 if(h<3||!visible(root,1.43*h)||h>2530)return;
 Dice r(seed);
 Ink dark=blend(0x112332,0x40637b,far),bark=blend(0x292b28,0x566673,far),light=blend(0x85765c,0x74909c,far),snow=blend(0xf1e9d7,0xbececb,far);
 push(c);shift(c,root.x,root.y);scale(c,h/300.,h/300.);
 Pt nodes[7]={{0,0},{-5+r(-11,11),-65},{lean*.16+r(-18,18),-118},{lean*.38+r(-16,16),-149},{lean*.68+r(-20,10),-201},{lean*.74+r(-11,11),-251},{lean,-288}};
 for(int i=0;i<6;i++){
  Pt a=nodes[i],b=nodes[i+1],p=lerp(a,b,.41)+Pt{r(-9,9),r(-2,3)};
  double k=10.1-i*1.54;
  bar(c,a,p,b,k,k*.83,bark);
  fill(c,dark);dot(c,a.x,a.y,k*.93,k*.87);
  fill(c,light,.78);blade(c,a-Pt{k*.51,0},p-Pt{k*.72,0},b-Pt{k*.56,0},k*.34);solid(c);
  fill(c,dark,.7);
  for(int j=0;j<5;j++){
   Pt q=lerp(a,b,r(.03,.53));q.x+=r(-.57,.57)*k;cut(c,q,lerp(q,b,r(.36,.71)),r(.49,1.34),r(-1,1));
  }solid(c);
 }
 int offset=r.range(2);
 for(int i=0;i<10;i++){
  int k=i/2+1;double t=k/6.,side=((i+offset)%2?1:-1);
  double len=r(72,164)*(1.16-.62*t);
  Pt a=lerp(nodes[k],nodes[k+1],r(.01,.79));
  Pt e=a+Pt{len*side,r(-41,16)*(1.-t*.27)};
  Pt joint=lerp(a,e,.43)+Pt{r(-8,5),r(6,27)},f=lerp(joint,e,.68)+Pt{0,r(-17,7)};
  double thickness=1.27+3.26*(1-t);
  bar(c,a,lerp(a,joint,.58)+Pt{0,6},joint,thickness,thickness*.89,bark);
  bar(c,joint,f,e,thickness*.9,.99,bark);
  fill(c,light);cut(c,a,joint,thickness*.63,2);solid(c);
  for(int j=0;j<3;j++){
   Pt p=arc(joint,f,e,r(.07,.97)),q=p+Pt{side*r(1,25),r(-32,-9)};
   bar(c,p,lerp(p,q,.58)+Pt{2,-3},q,1.83,.65,dark);
   crown(c,q,r(39,96)*(1.13-t*.34),r(14,28),r(-7,7),r,dark,snow);
  }
 }
 for(int j=0;j<4;j++)crown(c,nodes[6]+Pt{r(-21,21),r(-10,13)},r(53,94),r(13,27),r(-5,5),r,dark,snow);
 pop(c);
}
inline void ridgeStart(Ctx c,const Lens&l){
 if(l.t>6.19)return;
 for(int band=0;band<3;++band){
  double baseZ=528.-band*196.;
  if(l.z>baseZ-38)continue;
  double mean=194.-band*68.;
  auto ground=[&](double x){
   double a=sin(x*.003+band*.37);
   return P3{x,mean+69*a+39*wrinkle(x*.0021,139+band)+17*wrinkle(x*.008,1887+band)+5*wrinkle(x*.096,887),baseZ+59*a+19*cos(x*.012)};
  };
  bool seen=false;for(int i=-2900;i<2100;i+=106)if(visible(l(ground(i)),330)){seen=true;break;}
  if(!seen)continue;
  Ink base=band==0?0x315c75:band==1?0x17384e:0x132b3c,light=band==0?0xa0b6bf:band==1?0x6a8e9e:0x40637b;
  Dice r(821+band);
  M(c,l(ground(-4100)));for(double x=-4100;x<=3300;x+=8)L(c,l(ground(x)));L(c,12000,9800);L(c,-12000,9800);close(c);
  fill(c,base);solid(c);
  for(int j=0;j<6;j++){
   fill(c,j%2?light:base,.28);
   for(int i=0;i<240;i++){
    Dice r(1295u*band+423u*j+731u*i);
    P3 a=ground(r(-3100,1900));double h=r(11,75);Pt p=l(a);
    double sc=l.factor(a.x,a.y,a.z),dx=r(-12.,59.);
    if(!visible(p,170))continue;
    blade(c,p,{p.x-sc*dx*.39,p.y+sc*h*.6},{p.x-sc*dx*.45,p.y+sc*h*1.21},sc*r(.28,2.36),.27);
   }
   solid(c);
  }
  for(int i=0;i<370;i++){
   Dice r(2771u*band+401u*i);
   double X=-3400.+i*14.,h=r(9,68);auto a=ground(X);
   Pt p=l(a);double sc=l.factor(X,a.y,a.z);
   if(!visible(p,h*sc+30))continue;
   fill(c,i%3?base:blend(base,0x112638,.49));
   firshape(c,p.x,p.y+6,h*sc,.21*h*sc,r(-2,2),X*.04);solid(c);
   fill(c,light,.83);
   for(int j=0;j<5;j++){
    double d=j/5.,y=p.y-(1-d)*h*sc;
    cut(c,{p.x,y},{p.x-h*sc*(d*.19+.04),y+h*sc*.14},sc*1.73);
    cut(c,{p.x,y},{p.x+h*sc*(d*.16+.04),y+h*sc*.13},sc*2.11);
   }solid(c);
  }
  for(int j=0;j<11;++j){
   Dice r(877u*band+113u*j);
   double X=-2530.+j*280+73*cos(j*5.1);
   P3 p=ground(X);Pt a=l(p);double sc=l.factor(p.x,p.y,p.z);
   if(visible(a,454))blackPine(c,a,sc*(j%4==1?141.:76.)*r(.71,1.35),r(-83.,68.),437+j+band*19,.75-.24*band);
  }
 }
}
inline void nearRush(Ctx c,const View&v){
 if(v.t>1.9)return;
 // The nearest stems are so close to the lens that only the tips cross.
 push(c);v.project(c,1.38);
 shift(c,-1060*v.t,503*v.t+188*v.t*v.t);scale(c,1.22,1.22);
 reed(c,v,{8,1297},{53,717},{66,452},168,-.27,.74,7.1,138,1.4);
 reed(c,v,{226,1330},{139,948},{381,715},155,-.15,.65,5.7,838,1.4);
 reed(c,v,{995,1310},{989,921},{1183,860},184,.08,.62,6.1,238,1.5);
 reed(c,v,{1562,1197},{1612,903},{1570,596},146,-2.04,-.61,5.29,338,1.4);
 reed(c,v,{1981,1250},{1885,785},{1984,532},211,-.41,.87,6.3,368,1.5);
 reed(c,v,{2247,1345},{2086,904},{2219,661},192,-1.04,.71,6.3,379,1.5);
 pop(c);
}
} // namespace
