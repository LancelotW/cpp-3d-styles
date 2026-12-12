#pragma once
#include "camera.hpp"
namespace plate {
// Mown infield and distance circles in the same ground homography as the lane.
// The pitch is a very quiet plate. It gives a measure of the empty space.
inline void infield(const Lens& L,const Bowl& b){
 V left=L.world(L.X-120,-5.34),right=L.world(L.X+120,-5.34);
 if(left.y>1800&&right.y>1800)return;
 double late=b.color;
 save();path({left,right,{right.x,4800},{left.x,4800}});close();clip();
 Ink one=dye(0x008b76,0x104e50,late),two=dye(0x159a70,0x175f58,late);
 Ink under=dye(0x006860,0x112f41,late),light=dye(0xf4e3b1,0x61ac8c,late);
 for(int i=-15;i<=15;i++){
  double q=i*5.19;
  poly({L.world(q,-5.2),L.world(q+5.24,-5.2),L.world(q+8.45,-20.),L.world(q+3.21,-20.)},i%2?one:two);
  for(int j=0;j<16;j++){
   int id=489*i+j*71;
   double x=q+u(id)*6,d=-6.2-u(id,1)*12.4;
   auto a=L.world(x,d),z=L.world(x+2.72,d-.13);
   if(a.x<-400||a.x>2060||a.y>1040)continue;
   brush(a,z,2.8+u(id,2)*7,id,j%2?one:two,.62);
  }
 }
 for(int i=-8;i<=8;i++){
  double q=12.5*i;
  poly({L.world(q,-5.2),L.world(q+1.77,-5.2),L.world(q-11.,-19.),L.world(q-13.4,-19.)},under,.2+.13*late);
 }
 double cx=18.3;
 for(int j=0;j<3;j++){
  double r=27.68-4.5*j;
  vector<V> v;
  for(int i=0;i<=92;++i){
   double a=lerp(.68,PI-.68,i/92.);
   V q=L.world(cx+r*cos(a),-35.58+r*sin(a));
   v.push_back(q);
  }
  line(v,L.m*.035,light,.82-.21*j);
  if(j==0)for(int i=5;i<90;i+=5){
    V t=(v[i+1]-v[i-1]).norm().perp()*L.m;
    seg(v[i]-t*.026,v[i]+t*.108,L.m*.044,light,.83);
  }
 }
 for(int j=0;j<3;j++){
  double dx=11.36*j-.90;
  seg(L.world(dx,-6.27),L.world(dx+7.8,-19.07),L.m*.042,light,.54);
 }
 // Two tiny station pennants mark the throwing sector.
 for(int i:{0,1}){
  double x=i?27.78:-3.86,d=-7.83;
  V a=L.world(x,d),z=L.world(x,d,.76);
  if(a.y>1130||a.x>2140||a.x< -80)continue;
  seg(a,L.world(x-2.13,d+.47),.035*L.m,under);
  oval(a,.132*L.m,.037*L.m,under);
  seg(a,z,.03*L.m,dye(paper,0xb6bc92,late));
  poly({z,z+V{L.m*.46,L.m*(.02+.069*sin(film*2.9+i))},z+V{0,.267*L.m}},i?fire:corn);
 }
 for(int n=0;n<2900;n++){
  int id=n*1019+831;
  double x=-31.+82*u(id),d=-5.72-11.4*u(id,2);
  V p=L.world(x,d);
  if(p.x< -10||p.x>2020||p.y>1005)continue;
  double z=L.m*(.01+.064*u(id,3));
  seg(p,p+V{z*1.37,-z*.51},max(.45,z*.49),pick({light,under,one,two},id),.41);
 }
 restore();
}
inline void warningStripe(const Lens&L,const Bowl&b){
 auto lip=b.edge(0,-.86);
 if(lip.size()<2)return;
 save();lip.push_back({2340,1460});lip.push_back({-340,1460});path(lip);close();clip();
 double k=b.color;
 auto far=[&](double x,double d){return L.world(x,d);};
 // Gashes across the narrow service strip. A loose cable dips behind a low field rail.
 for(int j=-28;j<=28;j++){
  double x=j*2.81;
  auto q=far(x,6.4);if(q.x<-520||q.x>2500)continue;
  Ink shadow=dye(0x006650,0x163948,k);
  poly({far(x,8.75),far(x+.12,8.75),far(x-1.5,4.4),far(x-1.73,4.4)},shadow,.62);
  if(j%3==0){
   poly({far(x+1.8,8.75),far(x+2.28,8.75),far(x+.46,4.41),far(x+.07,4.41)},shadow,.41);
  }
  double m=L.m;
  if(j%5==2||j%5==-3){
   double d=6.02;
   V a=L.world(x,d),z=L.world(x,d,.305),zz=L.world(x+.224,d,.118);
   seg(a,L.world(x-.86,d+.22),m*.022,shadow);
   seg(a,z,m*.023,dye(paper,0x718c7f,k));
   poly({z,zz,L.world(x-.035,d,.095)},dye(0xffb532,0x99214b,k));
  }
 }
 double cable=7.33;
 for(int j=0;j<3;j++){
  seg(far(-135,cable+.28*j),far(141,cable+.28*j),j==0?L.m*.035:L.m*.012,j==0?dye(0x006659,0x1a3a48,k):dye(0x42b989,0x176465,k),.87);
 }
 restore();
}
}
