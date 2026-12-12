#pragma once
#include "terraces.hpp"
namespace plate {
inline double lampOn(double elapsed){
 if(elapsed<0)return 0;
 if(elapsed<.075)return 1.65;
 if(elapsed<.148)return .09;
 return .94+.24*(1-E(.15,.39,elapsed))+.042*sin(14.5*elapsed);
}
inline void standWash(const Bowl& b,int side,double x,double now){
 double power=lampOn(now);if(power<=0)return;
 // Light gathers in discontinuous strokes on the upper edges of the stone.
 for(int r=0;r<43;r++){
  double center=x+(side?-1.:1.)*(84.+7.51*r);
  double radius=233.*sqrt(max(0.,1.-sq((r-19.)/24.)));
  if(radius<7)continue;
  double vertical=1-E(26.,43.,r);
  for(int sl=0;sl<4;sl++){
   double k=radius*(1.-sl*.205);

   vector<V> v;
   b.along(r,[&](double s,crowd::P p){
    double rr=k*(1.+.053*jitter(13.+s*.077,41+r));
    if(abs(p.x-center)<rr) v.push_back({p.x,p.y+.18+p.h*.077});
   },-1e5,1e5,1.18);
   if(v.size()>=2)line(v,max(1.,.152*b(b.center,r).h),sl==3?0xffb579:0xf56066,power*vertical*(.045+.011*sl));
  }
  for(int j=0;j<33;j++){
   int id=1543*r+477*j+side;
   double goal=center+sym(id,16)*radius*.9;
   double s=b.center+(goal-1000.)*2.07/b(b.center,r).h;
   auto pt=b.p(s,r,-.017);
   auto q=b.p(s+.18+u(id,92)*1.51,r,-.018);
   if(u(id,9)>.71)continue;
   seg(pt,q,max(.6,b(b.center,r).h*.042),j%4==0?paper:0xff9563,.38*power*vertical);
  }
 }
}
inline void outsideRim(const Bowl& b,double dusk){
 auto edge=b.edge(47.15,-.08);
 if(edge.empty())return;
 auto wall=edge;wall.push_back({2220,1260});wall.push_back({-240,1260});
 poly(wall,dye(0x70334c,0x15152f,dusk));
 auto band=[&](double a,double z,Ink c){
  auto v=edge;for(auto &q:v)q.y+=a;
  for(auto it=edge.rbegin();it!=edge.rend();++it)v.push_back(*it+V{0.,z});
  poly(v,c);
 };
 band(.0,32.,dye(0xce3744,0x2e1d44,dusk));
 band(34.,68.,dye(0x882745,0x1b1736,dusk));
 for(int j=0;j<4;j++)band(4.+j*5,6.9+j*5,dye(j==0?corn:paper,j==0?0xcf4c69:0x793258,dusk));
 for(int k=b.lo*42;k<=b.hi*42;k+=7){
   V p=b.p(k,47.15,-.08);if(p.x< -200||p.x>2200)continue;
   V q=b.p(k+6.5,47.15,-.08);
   double x=p.x;
   V shift={.059*(x-935),93};
   poly({p+V{0.,32},q+V{0,32},q+shift,p+shift},dye(0x301d41,0x100f28,dusk));
   seg(p+V{0,27},p+shift,4.3,dye(0x41254a,0x252344,dusk));
   seg(p+V{3,28},p+shift+V{3,0},1.66,dye(0xc5584b,0x52305b,dusk));
   if((k/7)%3==0){
    V u=mid(p,q),a=u+V{4,45};
    seg(u+V{-7,43},u+V{10,41},4,dye(0x582651,0xff884e,dusk));
    seg(a,a+V{1,8},2,0x221d43);
   }
 }
 band(26.,28.,dye(0x5f1b42,0x0f1126,dusk));
 band(86.,94.,dye(0xa7304c,0x211531,dusk));
 for(int k=b.lo*42;k<=b.hi*42;k+=3){
   auto q=b(k,47.03);
   if(q.x< -120||q.x>2120)continue;
   seg({q.x,q.y+3.},{q.x,q.y-q.h*.36},max(1.,q.h*.025),dye(bruise,0x15122b,dusk));
 }
 b.horiz(47.03,.34,dye(0x331c49,0x0c122b,dusk),2.35);
 b.horiz(47.03,.295,dye(corn,0xb7416c,dusk),.84);
}
inline void depart(){
 Lens dummy;Bowl b(dummy);
 double t=sec,k=E(-1.,8.8,t),dusk=b.color;
 flood(dye(0x01897b,0x164857,dusk));
 auto arc=[&](double offset,double phase=0){
  vector<V> pts;
  for(int i=-2;i<=104;i++){
   double x=i*20.,d=(x-1000.)/1000;
   double y=b.base+b.tilt*(x-1000)-b.bend*sq(d)+offset*(1+.201*sq(d)+phase*d);
   pts.push_back({x,y});
  }return pts;
 };
 auto arcFill=[&](double a,double z,Ink c){
  auto start=arc(a),end=arc(z);start.insert(start.end(),end.rbegin(),end.rend());poly(start,c);
 };
 for(int i=0;i<22;i++){
   double x=54+u(9725,i)*2000;
   double y=b.base-216+u(841,i)*130;
   brush({x,y},{x+183,y-23},2.5,i,pick({corn,pine,paper},i),.23);
 }
 for(int i=0;i<9;i++){
  double x=(i-1)*295.-83*k;
  poly({{x,-10},{x+166,-10},{x+416,216},{x+217,207}},dye(0x05645e,0x182843,dusk),.26);
 }
 for(int j=0;j<3;j++)line(arc(-246.+j*24),1.7,dye(0x80cb95,0x388377,dusk),.49);
 double dy=1.-k*.25;
 arcFill(-176*dy,-16,dye(0xea4722,0xaa2243,dusk));
 for(int i=0;i<9;i++){
  double y=-171*dy+i*(171*dy-21)/8;
  line(arc(y),i==0||i==8?3.4:1.91,dye(paper,0xf87f66,dusk));
  if(i%2==0)line(arc(y+4),1,dye(corn,0x7e1f44,dusk));
 }
 for(int i=0;i<=7;++i){
  double x=340+246*i+21*k,d=(x-1000.)/1000;
  double y=b.base+b.tilt*(x-1000)-b.bend*sq(d);
  seg({x-32,y-166*dy},{x-26,y-156*dy},3,dye(paper,0xf09573,dusk));
  seg({x+16,y-69*dy},{x+24,y-61*dy},3,dye(corn,red,dusk));
 }
 arcFill(-19,7,dye(0xffc64d,0x301b41,dusk));
 line(arc(-9),4,dye(0xd1214b,0xf0495c,dusk));
 line(arc(-4),1.6,paper);
 terraces(b);
 outsideRim(b,dusk);
 for(int i=0;i<2;++i){
   double x=i?1628.-88*k:179.+115*k;
   V base={x,b.base-24+b.tilt*(x-1000)-b.bend*sq((x-1000.)/1000)};
   double ignition=i?16.10:15.60,H=i?133-16*k:161-14*k;
   double lived=film-ignition;
   standWash(b,i,x,lived);
   tower(base,H,i+4,ignition,dusk,i?.053:-.081);
   if(lived>=0){
    V c=base+polar(-PI*.5+(i?.053:-.081),H*.94);
    double on=lampOn(lived);
    oval(c,H*.39,H*.142,0xffac4d,.118*on);
    spark(c+V{(i?-7.:8.),.5},14.+29*exp(-lived*12.),39+i,paper,.84*on);
   }
 }
 for(int n=b.lo;n<=b.hi;n++){
   double s=n*42.-.32;
   auto loc=b(s,47);
   if(loc.x< -240||loc.x>2020)continue;
   double H=247.+75.*u(n,7)-73.*k;
   flag({loc.x,loc.y+9},H,H*.57,622+n,1.-.94*E(.32+.093*n,5.6+.13*n,t),dusk);
 }
}
}
