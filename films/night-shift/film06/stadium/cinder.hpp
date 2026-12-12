#pragma once
#include "terraces.hpp"
#include "focus.hpp"
#include "field.hpp"
#include "tape.hpp"
namespace plate {
inline void earth(const Lens& L,const Bowl& b){
 auto outline=b.edge(0,-.839);
 if(outline.size()<2)return;
 outline.push_back({2300,1450});outline.push_back({-300,1450});
 Ink field=dye(lagoon,0x125c5c,b.color);
 poly(outline,field);
 b.horiz(0,-.799,dye(bruise,night,b.color),4.3);
 b.horiz(0,-.926,dye(0xf3e496,0x159781,b.color),2.1);
 b.horiz(0,-1.08,dye(0x0d705d,0x132f4a,b.color),4.4);
 save();path(outline);clip();
 for(int i=0;i<300;++i){
  int id=773+997*i;
  double x=(u(id,1)*2.-1)*49.+9.;
  double z=3.4+u(id,43)*13.3;
  V v=L.world(x,z);
  if(v.x<-70||v.x>2110||v.y<0||v.y>1010)continue;
  double w=(.14+u(id,7)*1.1)*L.m/(1.+z/L.vanish);
  poly({v,v+L.right()*w,v+L.right()*(w*.83)+V{0,w*.013}},pick({pine,night,lagoon,corn,paper},id),.39);
 }
 restore();
}
inline void dust(const Lens& L,Ink warm,Ink dark,Ink flake){
 double m=L.m;
 double beginX=L.X-(L.at.x/m)-10.,endX=L.X+(2000-L.at.x)/m+11.;
 int start=int(floor(beginX)),n=int(ceil(endX));
 int count=int(clamp(12.+m*.36,23.,180.));
 for(int x=start;x<n;x++){
  for(int i=0;i<count;i++){
   int id=x*7297+i*57+987503;
   double X=x+u(id,0),z=-5.5+u(id,1)*9.95;
   auto a=L.world(X,z);
   if(a.x< -45||a.x>2050||a.y<0||a.y>1000)continue;
   double size=std::max(.64,m*(.004+.0098*u(id,2)+.016*u(id,32)*u(id,8)));
   double l=size*(1+u(id,4)*2.7);
   Ink c=u(id,3)>.88?flake:u(id,4)>.42?dark:warm;
   double alpha=.13+u(id,31)*.61;
   poly({{a.x-l*.3,a.y},{a.x+l*.34,a.y-size*.41},{a.x+l*.77,a.y-size*.21},{a.x+l*.56,a.y+size*.28},{a.x-l*.17,a.y+size*.15}},c,alpha);
   if(i%13==0){
    V r=a+V{l*1.45,.3*l};
    seg(r,r+L.right()*(l*(1.4+1.93*u(id,8))),size*.36,c,.51);
   }
  }
  for(int i=0;i<4;i++){
   int seed=x*881+347*i+31870;
   double d=-5.45+9.66*u(seed,19);
   V a=L.world(x+u(seed),d);
   if(a.x< -260||a.x>2040||a.y>1010)continue;
   double w=(.07+.82*u(seed,29))*m;
   brush(a,a+L.right()*w,std::max(1.,w*.024),seed,i%2?warm:dark,.28);
  }
 }
}
inline double ribbonArc(double x){
 return .00092*sq(std::max(.0,-x-4.5))+.00042*sq(std::max(0.,x-21.));
}
inline void lane(const Lens& L,double d,double w,Ink c,double alpha=1){
 double rx=L.X+(2000-L.at.x)/L.m+24,lx=L.X-L.at.x/L.m-24;
 int n=36;
 begin();
 for(int i=0;i<=n;++i){
  double x=lerp(lx,rx,i/double(n)),z=d+ribbonArc(x);
  V a=L.world(x,z);if(i==0)move(a);else to(a);
 }
 for(int i=n;i>=0;--i){double x=lerp(lx,rx,i/double(n));to(L.world(x,d-w+ribbonArc(x)));}
 close();fill(c,alpha);
}
inline void lanes(const Lens& L,const Bowl& b){
 double m=L.m;
 double light=b.color;
 Ink cinder=dye(0xeb3c21,0xc82a3a,light),chalk=dye(paper,0xffcb89,light),shadow=dye(0xa61835,0x742043,light);
 double dmax=4.27;
 lane(L,dmax+.45,10.14,shadow);
 lane(L,dmax+.24,9.96,cinder);
 lane(L,-5.18,.18,night);
 lane(L,-5.24,.052,0xf5b54d);
 for(int i=0;i<8;i++){
  double z=dmax-1.22*i;
  lane(L,z,.11,dye(0xff7752,0xe3473c,light),.62);
  lane(L,z-.11,.28,dye(0xff6741,0xf43e3c,light),.23);
  if(i%3==1)lane(L,z,1.18,shadow,.12);
 }
 dust(L,dye(0xff9c40,0xf65e49,light),dye(0x9d1a3a,0x661e41,light),chalk);
 double fp=paintMark(b.victory);
 if(!b.far){
  for(int i=-4;i<=3;i++){
   double d1=(i+.48)*1.22;
   double a=fp-6.7;
   poly({L.world(a-.34,d1),L.world(a+.05,d1),L.world(a+.02,d1-.16),L.world(a-.34,d1-.11)},dye(corn,0xef7455,light));
   poly({L.world(a-2.28,d1-.16),L.world(a-2.15,d1-.16),L.world(a-2.13,d1-.83),L.world(a-2.26,d1-.89)},dye(blue,0x692260,light));
  }
  double near=-5.32,far=dmax+.14;
  poly({L.world(fp-.049,near),L.world(fp+.084,near),L.world(fp+.084,far),L.world(fp-.049,far)},dye(0x902244,0x882144,light));
  poly({L.world(fp-.046,near),L.world(fp+.042,near),L.world(fp+.042,far),L.world(fp-.046,far)},paper);
  for(int i=0;i<286;++i){
   double z=lerp(near,far,u(173,i));
   auto p=L.world(fp+.079*sym(298,i),z);
   if(p.x<-10||p.x>2010||p.y>1010)continue;
   double r=max(.38,(.0018+u(186,i)*.0057)*m);
   oval(p,r,r*.61,(i%4==0)?shadow:paper,.7);
  }
 }
 for(int i=0;i<9;i++){
  double z=dmax-1.22*i;
  lane(L,z+.041,.107,shadow,.74);
  lane(L,z+.03,.062, i==8||i==0?paper:chalk,i==8||i==0?.99:.94);
  if(i==8||i==0)lane(L,z+.22,.052,dye(0xffd463,0xf0634c,light));
 }

}
inline void mast(const Lens&L,int side){
 double d=(side?1.:-1.)*3.87,x=paintMark(true);V p=L.world(x,d),q=L.world(x,d,1.48);
 double w=L.m/(1+d/L.vanish);
 line({p,p+V{-1.43*w,-.13*w}},.056*w,0x9e1b3d);
 oval(p,.111*w,.041*w,night);
 seg(p,q,.039*w,bruise);
 seg(p+V{w*.015,0},q+V{w*.015,0},.016*w,paper);
 disc(q,.055*w,corn);
 for(int i=0;i<5;i++)seg(mid(p,q,.54+i*.08),mid(p,q,.58+i*.08),.04*w,red);
}
inline void flashPaper(const Lens& L){
 for(int i=0;i<125;i++){
  int id=i*1983;
  double a=sec-(.47+u(id,7)*1.68);
  if(a<0)continue;
  double d=2.5+u(id,5)*3.8;
  double x=paintMark(true)+sym(id,4)*4.3+a*(.8+.84*u(id,2))+.17*sin(7*a+id);
  double y=1.05+u(id,3)*.94+(4.6+3.83*u(id,1))*a-3.5*a*a;
  if(y<0)continue;
  auto c=L.world(x,d,y);
  auto q=polar(6*a+id,L.m*.04*(.55+.96*u(id,8)));
  poly({c-q,c+q,c+q+q.perp()*(cos(a*18.+id)*.81),c-q+q.perp()*(cos(a*18.+id)*.81)},pick({paper,corn,paper,blue,red},id));
 }
}
inline void trackShot(){
 auto p=actor::sample(scene,sec);auto L=bowlLens(p);Bowl b(L);
 sky(-b.center*1.3,b.color,b.far?462:384);
 terraces(b);rails(b);
 if(b.portrait){
   double held=E(2.2,3.4,sec)*(1-E(3.86,5.9,sec));
   focus(3.28+held*2.18-1.96*E(5.26,7.86,sec),0x64324f,.164+held*.075-.028*E(5.5,7.91,sec),.075);
 }else if(b.last)focus(1.23,0x472141,.067);
 if(!b.portrait){
  earth(L,b);warningStripe(L,b);infield(L,b);lanes(L,b);
  if(b.far){
   V gate=b.p(0,0);gate.y=667+12*E(0,4,sec)+17*E(2,10,sec);
   stadiumGate(b,gate);
  }
  if(b.victory){
   mast(L,1);FinishTape farTape(1,sec),nearTape(0,sec);farTape.draw(L,true);nearTape.draw(L,true);
   flashPaper(L);partyStreamers(L);farTape.draw(L,false);
  }
  L.shade(p,b.victory?.88:b.far?2.525:1.893,b.victory?.186:.142,b.victory?0x82203d:0x451a42);
 }
 L.draw(p,b.victory?2:4);
 if(b.victory){mast(L,0);FinishTape(0,sec).draw(L,false);}
}
}
