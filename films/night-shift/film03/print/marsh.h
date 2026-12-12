#pragma once
#include "hills.h"
namespace edition::wood {
inline void dart(Ctx c,Pt a,Pt b,double width,double slope){
 Pt k=lerp(a,b,.32);M(c,a);Q(c,k.x,k.y-width*.84,b.x,b.y);
 C(c,b.x-(b.x-a.x)*.2,b.y+width*slope,k.x,k.y+width*.69,a.x,a.y);
}
inline void ripple(Ctx c,Pt a,double rx,double ry,double start,double end,double weight,double phase){
 auto wave=[&](double k,double sign){
  double q=mix(start,end,k);
  double fray=(.45*std::sin(q*4+phase)+.22*std::sin(q*11-phase)+.19*std::sin(q*16+phase*1.3))*std::min(ry*.08,2.3);
  return Pt{a.x+(rx+fray*2.)*cos(q),a.y+(ry+fray)*sin(q)+sign*weight*std::sin(pi*k)*(.63+.26*std::sin(5*q-phase))};
 };
 int n=std::max(7,std::min(50,int(rx*.22*std::abs(end-start))));
 M(c,wave(0,0));for(int i=1;i<=n;i++)L(c,wave((double)i/n,1));for(int i=n-1;i>0;i--)L(c,wave((double)i/n,-1));close(c);
}
inline void lake(Ctx c,const View& v){
 push(c); v.project(c,1);
 clip(c,-3150,655,8100,2000);
 wash(c,0x84b2bc,0x0c2b4e,659,1185);
 push(c);clip(c,-3150,655,8100,176);
 wash(c,0xbecfc7,0x608fa4,655,831,.72);pop(c);
 push(c);clip(c,-3150,831,8100,600);
 wash(c,0x608fa4,0x12365d,831,1114,.72);pop(c);
 Dice r(54279);
 // The mountains break into a veil of flat alternating blue strokes.
 for(int i=0;i<630;i++){
  double x=r(-500,2250),y=655+std::pow(r.u(),1.35)*154;
  double k=lim((y-650)/158),run=r(31,220);
  double alpha=lim(1-k)*r(.04,.45);if(i%4==1)alpha*=.55;
  fill(c,i%4?0x254968:0xd7dfcd,alpha);
  double a=sin(v.time*.7+x*.025+y*.29);
  double xa=x+7*a;
  linecut(c,xa,y+.75*a,run,r(.7,6.8),r(-.95,.95),r(-1.9,1.8));
  solid(c);
 }
 // A river of reflected fire. The glints gather in broken strata, broad close to shore.
 for(int j=0;j<176;j++){
  double k=j/176.,y=655+375*pow(k,1.34);
  double center=944+24*sin(y*.067)+11*sin(.19*y+v.time*.55);
  double w=(247.+32*sin(y*.25)-k*160)*r(.32,1.1);
  double drift=sin(.65*j-v.time*1.4);
  double left=center-w*r(.25,1.14)+drift*(2+k*13),right=center+w*r(.33,1.23);
  double opacity=sm(1.02,.18,k)*r(.28,.83);
  y+=2.1*k*cos(v.time*1.32+j*.42);
  fill(c,j%5==0?0xc76834:(j%3==0?0xf4aa57:0xf7ce80),opacity*.58);
  linecut(c,left,y,right-left,r(.9,6.4)*(1+.39*k),r(-.72,.73),r(-1.1,1.3));solid(c);
  if(j%3==0){fill(c,0xffefb5,opacity);double x=(left+right)*.5;
   linecut(c,x-w*.28+11*drift,y-.6,w*r(.05,.91),r(.8,2.7)+k,r(-.61,.6),0);solid(c);}
 }
 for(int i=0;i<550;i++){
  double x=r(-426,2122),y=r(691,1400),a=r(0,6.29);
  double s=lim((y-608)/593.,.12,1.29),b=v.time*r(-1.2,-.57)+y*.054;
  double amp=r(.33,.84)*s;
  double z=s*sin(b+a);
  double w=(32+s*158)*r(.19,1.26)*(1+.15*z);
  int which=r.range(5);Ink shade=which<3?0x102f50:which==3?0x91bbc6:0xd6e0d5;
  double alpha=amp*r(.27,.86)*(which==4?.55:1);
  fill(c,shade,alpha);x+=z*r(7,25);y+=z*r(.8,3.7);
  double dd=r(-3.2,2.4)*s;
  linecut(c,x,y,w,r(.73,5.46)*s+.43,r(-1,1),dd);
  if(i%4==0)linecut(c,x+w*.17,y+4.1*s,w*.81,r(.9,2.35)*s,0,dd*.6);
  solid(c);
 }
 for(int i=0;i<71;i++){
  double x=r(-430,2543),y=r(735,1355),a=r(-3.15,3.15);
  double s=(y-660)/461.,rx=r(52,246)*s;
  for(int j=0;j<3;j++){
   double f=r(.4,.8)*(1.+.032*sin(v.time*1.1+x*.07));
   fill(c,j==0?0xc2d5d3:0x102e49,r(.07,.27));
   ripple(c,{x+10*s*sin(y*.31+v.time*.39),y+2*s*sin(a+v.time*.5)},rx*f,rx*.088*f,a,a+r(.28,1.92),r(.45,2.68)*s,a);solid(c);
  }
 }
 pop(c);
}
inline void tussock(Ctx c,Pt root,double size,double spread,Ink color,Dice& r,double breeze,double snow){
 for(int j=0;j<13;j++){
  double h=size*r(.34,1.17),lean=r(-.55,.42)+breeze;
  double x=root.x+r(-spread,spread);Pt a={x,root.y+r(-1.,1.)},b={x+h*lean*.24,root.y-h*.61},d={x+h*lean,root.y-h};
  fill(c,color,r(.71,1));blade(c,a,b,d,std::max(.54,h*r(.015,.041)),.61);solid(c);
  if(j%3==1){fill(c,snow?Ink(0xf3e5c5):color,.76);
   cut(c,d,d+(d-b).unit()*h*.13,h*r(.012,.041),r(-.4,.4));solid(c);}
 }
}
inline void flat(Ctx c,double x,double y,double len,double high,Ink snow,Ink shade,int seed,double grass,const View&v){
 Dice r(seed);
 // Edges are inked first, so the snow field leaves a lower key line.
 fill(c,0x103250,.73);linecut(c,x-len*.52,y+2,len*1.038,high*.68,0,-high*.1);solid(c);
 fill(c,shade);linecut(c,x-len*.49,y,len,high*.69,0,-high*.12);solid(c);
 fill(c,snow);linecut(c,x-len*.5,y-high*.14,len*.99,high*.43,-.47,-high*.21);solid(c);
 for(int i=0;i<31;i++){
  double xp=r(-.44,.44)*len,ys=(1.-std::abs(xp)*1.9/len);
  double yq=y-r(.03,.49)*high*ys;
  fill(c,i%4==0?shade:snow,r(.4,.99));
  linecut(c,x+xp,yq,r(.01,.15)*len,r(.6,3.5),r(-.78,.8),r(-.97,.4));solid(c);
 }
 for(int i=0;i<9;i++){
  double j=r(-.49,.49);
  fill(c,i%4==1?0xf5ecd7:0x173a53,r(.4,.95));
  linecut(c,x+len*j,y+r(2.,high*.7+4),len*r(.01,.27),r(1,4),.16,r(-1,1));solid(c);
 }
 if(grass>0)for(int j=0;j<10;j++){
  double xq=x+r(-.4,.39)*len;
  double yq=y-high*.4*(1-std::abs(xq-x)*1.65/len);
  tussock(c,{xq,yq},grass*r(.29,1.1),grass*.3,j%3?0x4d4938:0x996b3e,r,
    .12+.14*sin(xq*.042-1.5*v.time)*v.live,j%3?1:0);
 }
}
inline void shoals(Ctx c,const View&v){
 push(c);v.project(c,.96);
 flat(c,1440,658,1680,15,0xf5ead0,0xbdcecc,341,0,v);
 flat(c,396,666,1210,20,0xf2edda,0xc5d4d0,587,0,v);
 flat(c,133,693,850,27,0xe9e9da,0x94b0bc,758,18,v);
 flat(c,1578,713,632,19,0xe7e8d9,0x8caabd,755,34,v);
 pop(c);
 push(c);v.project(c,1);
 flat(c,36,793,716,39,0xf8f0dc,0x8aa7b4,343,49,v);
 flat(c,463,819,176,6,0xe4e9df,0x7096a7,931,0,v);
 flat(c,1801,849,763,38,0xebe9d7,0x91abb5,348,45,v);
 flat(c,1453,855,185,6,0xece6cf,0x91adba,127,0,v);
 flat(c,193,841,282,9,0xd9e3df,0x88a5b2,128,0,v);
 pop(c);
}
}
