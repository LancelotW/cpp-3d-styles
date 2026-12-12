#pragma once
#include "sky.hpp"
#include "camera.hpp"
namespace plate {
inline void rim(const Bowl& b){
 if(b.rear)return;
 double h=b.pitch*.66;
 for(int n=b.lo-1;n<=b.hi;++n){
  double s=n*42.+10.;
  auto u=b(s,48);
  if(u.x< -430||u.x>2430||u.y< -180)continue;
  if((n+1)%3==0)tower({u.x,u.y+9},u.h*7.6,n,15.6,b.color,sin(n*1.3)*.053);
 }
 b.along(47.95,[&](double s,crowd::P q){
  int id=int(round(s/6.));
  if(q.y< -70)return;
  double x=id*6.;auto K=b(x,48.22);
  flag({K.x,K.y+3},K.h*(1.85+.36*u(id,9)),K.h*(.84+.33*u(id,7)),id,b.victory?.9:.147,b.color);
 },floor((b.center-b.extent)/6)*6,ceil((b.center+b.extent)/6)*6,6.);
 b.strip(48.12,48.12,dye(0xef521f,0x282043,b.color),.57,-.64);
 for(int j=0;j<3;j++)b.horiz(48.12,.47-j*.105,dye(j?paper:corn,j?0xcd4770:corn,b.color),max(.85,h*.106));
 for(int i=b.lo*42;i<=b.hi*42;i+=3){
  auto q=b(i,48);if(q.x< -30||q.x>2030||q.y< -1)continue;
  b.panel(i,i+.22,48,48,dye(0xb63436,0x151326,b.color),.56,-.16);
 }
}
inline void concourse(const Bowl& b){
 double d=b.shade(22.);
 if(b.rear){
   b.strip(21.12,22.33,dye(0xf28737,0x6b2a5f,d));
   b.strip(21.27,21.69,dye(0xffce75,0x9f3a64,d));
   for(int i=0;i<4;i++)b.horiz(21.58+i*.092,0,dye(paper,0xde5262,d),max(.88,b.pitch*.19));
 }else{
   b.strip(21.18,22.15,dye(track,0x541f4d,d));
   for(int i=0;i<3;i++)b.horiz(21.38+i*.192,0,dye(paper,i==0?0xec6d52:0xbc355d,d),b.pitch*.139);
 }
 for(int id=b.lo;id<=b.hi;id++){
  double s=id*42.;
  for(int i=0;i<6;i++){
   double a=s+5.5+i*5.8;
   V q=b.p(a,21.6);
   if(q.x< -60||q.x>2080)continue;
   b.panel(a,a+.55,21.28,22,dye(0xb1134e,night,d));
  }
 }
}
inline void seatBank(const Bowl& b,int r){
 auto z=b(b.center,r);if(z.y< -400||z.y>1460)return;
 double d=b.shade(r),sz=z.h/2.93;
 Ink pale=dye(0xfcbf58,0x55417a,d),dark=dye(0x763149,0x191632,d);
 Ink lip=dye(0xffe5a1,0x78517d,d);
 Ink row=dye(0xe78242,0x2e2552,d);
 if((r%6==0)||(r%6==1)){pale=dye(pale,dye(0xfe7443,0x9e4165,d),.45);lip=dye(lip,dye(paper,0xdd5268,d),.26);}
 if(b.portrait){pale=dye(pale,night,.34);dark=dye(dark,night,.24);lip=dye(lip,0x783965,.59);}
 double sign=b.rear?-1.:1.;
 b.strip(r+.08*sign,r-1.11*sign,row);
 b.strip(r+.08*sign,r-.58*sign,dark);
 b.strip(r-.47*sign,r-.92*sign,pale);
 b.horiz(r-.45*sign,0,lip,max(.68,sz*.115));
 int gap=(b.rear?4:2);
 for(int id=b.lo;id<=b.hi;++id){
  double aisle=42.*id;auto center=b(aisle,r);
  double w=center.h*(b.rear?.49:.34);
  if(center.x< -46*w||center.x>2100+9*w)continue;
  if((id%4+4)%4==1||id%5==0){
    double a=aisle+2,bx=aisle+40;
    if(!b.rear)b.panel(a,bx,r-.19,r-.38,dye(0xbc4f3b,0x522550,d),0,0,.98);
  }
  for(int j=2;j<40;j+=gap){
   double s=aisle+j;
   if( (j==2||j==38) && ( (r>=9&&r<=12)||(r>=33&&r<=36) ) )continue;
   auto a=b(s,r);
   if(a.x<-60||a.x>2070||a.y< -11||a.y>1100)continue;
   int idx=73013*r+int(s)*470+19;
   double ht=.041+.068*u(idx);
   // poured concrete joints, painted reserve slashes, and alternating seat blocks
   b.panel(s,s+.046+ht,r-.01*sign,r-.87*sign,dark,0,0,.73);
   if(u(idx,94)>.77){
    b.panel(s+.19,s+.35+u(idx,11)*.91,r-.58*sign,r-.43*sign,dye(paper,0xee8d7b,d),0,0,.58);
   }
   if(w>17){
    b.panel(s+.11,s+.21,r-.3*sign,r-.57*sign,night,0,0,.42);
    b.panel(s+.26,s+1.87,r-.82*sign,r-.89*sign,dark,0,0,.56);
   }
  }
  double l=aisle-2.22,q=aisle+2.22;
  Ink tread=dye(0xffd276,0x855379,d),side=dye(0xba3a34,0x3c214a,d);
  b.panel(l,q,r+.06,r-1.06,side);
  for(int j=0;j<2;j++){
   double a=r-j*.5;
   b.panel(l+.16,q-.15,a,a-.32,tread);
   b.panel(l+.16,q-.04,a-.11,a-.19,dye(paper,0xce6d77,d));
  }
  b.panel(q-.64,q-.24,r+.04,r-1,dye(0xfff2b4,0xb94872,d));
  b.panel(l+.06,l+.28,r+.04,r-1,dye(0xfff2b4,0xce5568,d));
  if(r%4==0)b.panel(l-.44,l-.22,r,r-.77,dye(blue,lagoon,d));
 }
}
// Concrete stadium entrances in parallel relief, chamfered outer edges.
inline void portal(const Bowl& b,int id,int k){
 double x=42.*id;
 auto center=b(x,k);
 if(center.x< -3*center.h||center.x>2000+3*center.h||center.y<-3*center.h||center.y>1000+3*center.h)return;
 double d=b.shade(k),w=center.h/(b.rear?2.36:2.93);
 double a=k-3.7,bk=k+.05;
 Ink rail=dye(corn,0xc45274,d),cove=dye(0x941c4e,0x302053,d);
 auto shape=[&](double dx,double v,Ink c){
  double m=4.1+dx,h=a-v,end=bk+v;
  poly({b.p(x-m,h+.58),b.p(x-m+.67,h),b.p(x+m-.67,h),b.p(x+m,h+.58),b.p(x+m,end-.59),b.p(x+m-.67,end),b.p(x-m+.67,end),b.p(x-m,end-.59)},c);
 };
 shape(.61,.42,cove);shape(.38,.28,rail);shape(.11,.09,cove);shape(-.18,-.13,night);
 double landing=b.rear?a+.35:bk-.39;
 for(int j=0;j<3;++j){
  double m=3.85-j*.36,r=landing+(b.rear?1:-1)*(.10+j*.26);
  seg(b.p(x-m,r),b.p(x+m,r),max(.59,w*.11),dye(red,0x572654,d));
 }
 for(int j:{-1,1}){
  double i=x+j*4.21;
  line({b.p(i,k-4),b.p(i,k-3.75,.39),b.p(i,k,.37),b.p(i,k)},max(.6,w*.114),dye(paper,0xe77073,d));
  seg(b.p(i,k-2),b.p(i,k-2,.39),max(.6,w*.10),cove);
 }
}
inline void terraces(const Bowl& b){
 if(!b.rear)rim(b);
 // A broad backing plate keeps all hairline joins in the shade of the seats.
 if(!b.rear)b.strip(48.1,0,dye(0x9c3436,0x211a3f,b.color),.012,-.7);
 else b.strip(0,50,dye(0x94483b,0x181532,b.color),.0,-.7);
 for(int k=0;k<48;k++){
  int r=b.rear?k:47-k;
  seatBank(b,r);
  if((b.rear&&r==21)||(!b.rear&&r==22))concourse(b);
 }
 for(int n=b.lo;n<=b.hi;n++){portal(b,n,12);portal(b,n,36);}
 // Spectator rows are drawn back to front so the person in front occludes knees behind.
 for(int k=0;k<48;k++){
  int r=b.rear?k:47-k;
  auto middle=b(b.center,r);
  if(middle.y<-300||middle.y>1500)continue;
  double den=b.rear?2.03:2.93;
  int n=int(ceil((1270./middle.h)*den+12));
  crowd::drawRow(g,b,scene,film,r,int(b.center)-n,int(b.center)+n);
 }
}
inline void rails(const Bowl& b){
 if(b.rear)return;
 double d=b.color;
 double h=b(b.center,0).h;
 auto edge=b.edge(0,.025);
 if(edge.size()<2)return;
 vector<V> base=edge;base.push_back({2220,1400});base.push_back({-220,1400});
 poly(base,dye(0xca473d,0x211836,d));
 b.strip(0,0,dye(0xb82942,0x321b42,d),.04,-.845);
 b.strip(0,0,dye(0xff6040,0x371d4b,d),-.054,-.55);
 for(int j=0;j<4;j++)b.horiz(0,-.156-.104*j,dye(j==3?corn:paper,j==0?0xa93659:0x763258,d),h*.043);
 for(int i=b.lo*42;i<b.hi*42;i+=3){
  auto p=b(i,0);if(p.x< -110||p.x>2080)continue;
  double w=p.h*.048;
  b.panel(i,i+.19,0,0,dye(0x721a41,night,d),.13,-.89);
  if(i%12==0){
   double l=i+.31,r=i+2.85;
   b.panel(l,r,0,0,dye(0xbd2852,0x54224a,d),.01,-.58);
   for(int j=0;j<3;j++){
    double v=.055+j*.081;
    line({b.p(l+.32,0,-.38+v),b.p(l+1.14,0,-.19+v*.66),b.p(r-.32,0,-.38+v)},w*.56,dye(paper,0xc35060,d));
   }
  }
  seg(b.p(i,0,-.02),b.p(i,0,.38),w*.73,dye(0x172c54,night,d));
 }
 b.horiz(0,.38,dye(0x244478,night,d),h*.041);
 b.horiz(0,.39,dye(paper,0xd95368,d),h*.01);
 b.horiz(0,-.029,dye(corn,0xce5367,d),h*.073);
 b.horiz(0,-.64,dye(0x721a41,night,d),h*.10);
}
inline void stadiumGate(const Bowl& b,V foot){
 if(!b.far)return;
 V sill=b.p(0,0),crown=b.p(0,7.44),a=b.p(-7.32,7.88),q=b.p(7.26,7.88);
 double half=b.pitch*6.61,deep=foot.y-crown.y,axis=sill.x-b.pitch*1.14;
 double x=axis-half,h=foot.y;
 V upper={x+9.,crown.y},upperR={axis+half+9.,crown.y};
 V left={x,h},right={axis+half,h};
 // The two cheek walls project from the long rake of the seats onto the track.
 poly({b.p(-7.25,0),a,q,b.p(7.44,0),right,left},0x251a40);
 poly({upper+V{7,-4},a,q,upperR+V{8,11},upperR+V{0,31}},0x73305d);
 poly({upperR+V{-8,7},q,b.p(7.44,0),right},0x331c42);
 line({a,q,b.p(7.48,0),right},2.48,0x993b5a);
 for(int i=0;i<4;i++){
  double u=i/4.;seg(mid(upperR+V{-8,6},q,u),mid(right,b.p(7.44,0),u),1.22,0x76305a);
 }
 save();translate(axis,h);scale(half/67.,deep/124.);
 auto arch=[](double inset){
  double w=67.-inset,v=-124.+inset;
  begin();move({-w,4});to({-w+3,v+18});thru({-w+4,v+2},{-w+19,v+2},{-w+24,v});
  to({w-19,v});thru({w-4,v+1},{w+4,v+9},{w+4,v+20});
  to({w+.12,4});close();
 };
 arch(-5);fill(0x271a43);
 for(int j=0;j<6;j++){
  arch(j*3.24);stroke(j==0?0xff804c:j==1?0xe54462:j==4?0x6c3772:0x432252,j==0?2.7:1.83);
 }
 arch(14);fill(night);
 save();arch(14);clip();
 // Crosslight in the exit repeats the angle of the previous tunnel cut.
 poly({{-45,-4},{-14,-93},{57,-93},{65,9},{-39,9}},0x006562);
 poly({{-27,0},{12,-88},{55,-88},{55,0}},0x20b488);
 poly({{-16,2},{25,-83},{59,-83},{27,2}},0xffd462);
 poly({{29,1},{56,-65},{64,2}},0x123143);
 for(int j=0;j<4;j++)seg({-56,-29.+j*3.},{9,-39.+3.*j},1.13,j%2?0x132344:0x178f77);
 restore();
 poly({{-68,-2},{67,-2},{83,9},{-103,9}},0x612047);
 poly({{-42,-4},{33,-4},{48,8},{-61,8}},0x075e60);
 poly({{-16,-4},{26,-4},{19,8},{-51,8}},0xffca62);
 for(int j=0;j<3;j++){
  double x= -47.-9*j;
  seg({x,10.+2*j},{x+61-11.*j,10.+2*j},.87,0xf79d47);
 }
 restore();
}
}
