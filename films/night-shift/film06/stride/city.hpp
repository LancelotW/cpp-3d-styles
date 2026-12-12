#pragma once
#include "sky.hpp"
#include "camera.hpp"
namespace plate {
inline void diskSun(V a,double r,Ink c){
 disc(a,r,c);
 save();begin();CGContextAddEllipseInRect(g,CGRectMake(a.x-r,a.y-r,r*2,r*2));clip();
 for(int i=0;i<9;i++){
  double y=a.y+r*(.23+.14*i);
  rect(a.x-r,y,r*2,r*(.008+i*.008),fire,.68);
 }
 for(int i=0;i<52;i++){
   V q=a+V{sym(17,i)*r,sym(659,i)*r};
   rect(q.x,q.y,r*(.074+.35*u(751,i)),1+u(47,i),paper,.29);
 }
 restore();
}
inline void mountain(V loc,double w,double h,int seed,bool snow,Ink col,Ink flank){
 save();translate(loc.x,loc.y);scale(w/1000.,h/320.);
 const vector<V> cone={{0,319},{70,300},{145,283},{192,262},{266,225},{309,204},{348,173},{367,151},{389,124},{412,104},{442,62},{465,44},{473,28},{488,26},{502,13},{520,23},{537,25},{551,54},{566,69},{584,89},{616,140},{680,199},{763,249},{817,260},{864,281},{938,300},{1000,315}};
 const vector<V> ridge={{0,318},{83,285},{118,279},{161,249},{207,206},{218,175},{251,178},{278,142},{304,131},{347,91},{375,84},{396,67},{412,78},{426,99},{454,104},{462,138},{486,137},{501,120},{523,100},{568,103},{576,81},{597,87},{607,111},{626,115},{652,103},{665,74},{681,63},{706,78},{714,97},{726,101},{743,134},{802,163},{830,205},{858,213},{873,234},{940,270},{1000,310}};
 auto& outline=snow?cone:ridge;
 vector<V> vv;
 for(int i=0;i+1<(int)outline.size();i++){
  V a=outline[i],b=outline[i+1];int k=max(2,int((b-a).len()*.33));
  for(int j=0;j<k;j++){V p=mid(a,b,j/double(k));p.y+=2.8*jitter(p.x*.21,seed)+sym(31+j,i)*1.9;vv.push_back(p);}
 }
 vv.push_back({1000,343});vv.push_back({0,343});poly(vv,col);
 save();path(vv);clip();
 if(snow){
  poly({{532,8},{464,39},{342,214},{443,126},{460,134},{481,89},{609,115},{648,134},{673,171},{700,171},{721,218},{781,243},{745,238},{690,211},{615,181},{591,159},{568,154},{543,104},{490,224},{519,148},{502,60},{555,48}},flank);
  poly({{382,7},{619,27},{654,134},{611,116},{593,111},{565,76},{549,92},{524,74},{510,99},{486,71},{474,92},{456,83},{417,147},{429,97},{399,130}},0xffb178);
  poly({{447,84},{506,9},{528,15},{515,34},{537,67},{512,59},{495,42},{487,62},{470,66}},0xffe4a2);
  poly({{473,56},{449,79},{406,140},{429,115},{468,79}},paper);
  for(int i=0;i<43;i++){
   int id=seed+i*143;double s=sym(id),x=500+120*s,y=22+abs(s)*87+56*u(id,4);
   brush({x,y},{x+s*69+25*sym(id,3),y+30+97*u(id,9)},2+11*u(id,2),id,pick({col,flank,0xf57f63,0xdd5774},id),.74);
  }
 }else{
  for(int i=0;i<14;i++){
   V k=ridge[4+i*2];
   poly({k+V{3,-5},k+V{24,3},k+V{66+35*sym(seed,i),66+131*u(26,i)},k+V{21,43}},flank);
   if(i%3==1)brush(k,k+V{-25,65},8,i,0xf78871,.75);
  }
 }
 for(int i=0;i<46;i++){
  V p{18+i*22.,238+47*sym(i,3)};
  brush(p,p+V{19+32*u(i,7),55},5+20*u(i,8),i,dye(col,flank,u(i)),.8);
 }
 restore();restore();
}
inline void muralCity(double scroll,double drift){
 save();translate(-scroll,drift);
 for(int layer=0;layer<3;layer++){
  double y=539+layer*39.;
  double x=-310;
  for(int i=0;i<235&&x<2540;i++){
   int id=layer*1949+i*713;
   double w=8+(20+layer*21)*u(id,1);
   double r=hypot(1.,jitter(.008*x,7));
   double h=8+18*r+u(id,3)*(22+layer*11)+sq(u(id,13))*26;
   double base=y+sin(x*.0053+1.5*layer)*8;
   Ink side=pick({0x713064,0x652462,0x522157,0x783064,0x9a3867},id);
   Ink c=dye(side,0xff814d,.36-.11*layer);
   double f=.25+.49*u(id,14);
   rect(x,base-h,w+3,h+32,c);
   rect(x+w*f,base-h,w*(1-f),h+5,side);
   rect(x,base-h,w*f,2.7,dye(c,corn,.48));
   if(h>36&&w>24){
    rect(x+w*.23,base-h-8,w*.35,9,c);
    for(int j=0;j<5;j++)rect(x+w*.11,base-h+7+j*7,w*(f-.18),2.8,pick({side,side,0xff9563},id*33+j));
    for(int j=0;j<4;j++)rect(x+w*(f+.061),base-h+9+j*8,w*(.88-f),2.8,0x471d50,.71);
   }
   if(i%7==0){
    seg({x+w*.7,base-h},{x+w*.7,base-h-12},1.,side);
    seg({x+w*.7-4,base-h-11},{x+w*.7+5,base-h-11},1.,side);
   }
   x+=w-.7;
  }
 }
 restore();
}
inline void mosaicTower(V anchor,double m,int id){
 // Stepped library slab. A stone mosaic of sun, maize leaves and a flight of birds.
 save();translate(anchor.x,anchor.y);scale(m,m);turn(-.018);
 poly({{-73,-240},{67,-261},{121,-245},{119,-26},{-74,-11}},0x3e264f);
 poly({{-73,-240},{67,-261},{68,-37},{-76,-22}},0xa3475b);
 for(int i=0;i<15;i++){
  double y=-231+i*13.;
  seg({71,y-21},{116,y-9},3,0x583064);
  seg({78,y-22},{84,y-20},1.42,0xd36c61);
 }
 save();skew(1,-.142,0,1,-4,-141);
 rect(-62,-99,125,193,0x773159);
 for(int i=0;i<13;i++){
  double x=-58+i*9.;rect(x,-87,3,121,0xf7824c,.54);
  seg({x,36},{x+6,77},2,0xb65a56);
 }
 for(int j=0;j<24;j++){
  double a=j*PI/12.;
  V p{5,-38};
  poly({p+polar(a-.063,32),p+polar(a,43+(j%2)*7),p+polar(a+.073,32)},j%2?0xffb152:0xf8954f);
 }
 for(int j=0;j<4;j++)ring({5,-38},31.-j*6,4.1,j%2?0xba4051:0xff8b4c);
 disc({5,-38},9,corn);
 for(int j=0;j<8;j++){
  V a{-51.+j*14.,9+u(id,j)*11};
  line({a+V{-4,-3},a+V{1,4},a+V{9,-8}},3.2,0x442346);
 }
 line({{-53,86},{-53,38},{-35,38},{-35,67},{-20,67},{-20,34},{4,34},{4,60},{25,60},{25,29},{50,29},{50,76}},9,0x482150);
 line({{-53,86},{-53,38},{-35,38},{-35,67},{-20,67},{-20,34},{4,34},{4,60},{25,60},{25,29},{50,29},{50,76}},3.2,0xe66659);
 for(int i=0;i<300;i++){
  rect(sym(id,i)*59,sym(id+73,i)*94,1+2*u(id+38,i),1+u(id+9,i)*2,pick({0x462451,0xffc05b,0xe15947},i),.62);
 }
 restore();
 poly({{-112,-39},{91,-67},{148,-49},{-103,-12}},0x57325c);
 poly({{-107,-29},{143,-56},{143,-31},{-107,-2}},0x422450);
 for(int i=0;i<8;i++)seg({-94.+27*i,-27.-3*i},{-94.+27*i,-1.-3*i},5,0xb84d56);
 restore();
}
inline void agave(V p,double h,int id,Ink shade,Ink hi){
 save();translate(p.x,p.y);scale(h/100,h/100);
 for(int i=0;i<22;i++){
  int seed=id*97+i*37;
  double a=-PI*.5+1.48*sym(seed,4);
  V tip=polar(a,24+77*u(seed,9)),d=tip.norm().perp();
  V left=tip*.37+d*(14+u(seed,8)*9),right=tip*.63-d*5.3;
  begin();move({0,2});thru(left,tip);thru(right,{0,2});close();fill(shade);
  begin();move({0,2});thru(left,tip);thru(tip*.41+d*4,{0,2});close();fill(hi,.27+.49*u(seed,2));
 }
 restore();
}
inline void cypress(V p,double h,int id,Ink shade,Ink hi){
 save();translate(p.x,p.y);scale(h/100.,h/100.);
 double bend=7*sym(id,2);
 seg({0,0},{bend,-88},2.4,shade);
 for(int i=0;i<2;i++){
  begin();move({bend,-100});for(int j=0;j<=29;j++){
   double v=j/30.;
   double w=(.13+.87*pow(sin(v*PI),.67))*(10+sym(id,9)*3);
   to({bend*(1-v)+(-1.+2*i)*w*(.79+.27*u(id,j+i*53)),v*90-100});
  }
  to({0,-10});to({bend,-100});close();fill(i?shade:hi);
 }
 for(int j=0;j<14;j++){
  double z=u(id,j*43)*.77+.12;
  double w=sin(z*PI)*9;
  line({{bend*(1-z)+w*.42,-100+z*90},{bend*(1-z)+w*(1.04+.29*u(29+id,j)),-100+z*90-6}},1+u(id,19+j)*2,shade);
 }
 restore();
}
inline void jacaranda(V p,double h,int id,Ink shade,Ink hi){
 save();translate(p.x,p.y);scale(h/180.,h/180.);
 double lean=sym(id,9)*13;
 poly({{-6,6},{-4,-66},{lean-6,-149},{lean+7,-135},{5,-11},{13,4}},shade);
 for(int j=0;j<13;j++){
  int seed=id*911+j*317;
  double x=76*sym(seed,2),y=-165+abs(x)*.54+26*sym(seed,8);
  double R=12+18*u(seed,7);
  V p={x,y};
  V fork={x*.55+lean,-100+28*sym(seed,1)},start={3.,-50+16*sym(seed,4)};
  poly({start,fork,p,fork+V{6,6},start+V{6,4}},shade);
  for(int k=0;k<11;k++){
   V q=p+polar(k*2*PI/11.,R*(.46+.46*u(seed,18+k)));
   double r=R*(.39+.18*u(seed,k));
   if(k<6)oval(q+V{2,-3},r,r*.83,hi,.95);
   oval(q,r,r*.77,shade);
   for(int l=0;l<2;l++){
    V a=q+polar(l*PI+1.3+k,r*.87);disc(a,1+2*u(seed,k+l*4),hi,.73);
   }
  }
  oval(p,R*.93,R*.68,shade);
 }
 restore();
}
inline void treeBand(double shift,double ground){
 save();translate(-shift,0);
 for(int i=0;i<82;i++){
  double x=-300+i*34.+13*sym(971,i);
  double r=1.-.55*E(323,1020,x)*(1.-E(1162,1680,x));
  double y=ground+7.*sin(i*.28);
  if(i%5==0)jacaranda({x,y},(104+91*u(i,7))*r,i,0x2b2354,0x672e66);
  if(i%2==0)cypress({x,y},(67+180*u(i,1))*r,i,0x26234f,0x533575);
  if(i%3==1)agave({x,y},(39+46*u(i,23))*r,i,0x1b2548,0x254072);
 }
 rect(-400,ground-13,3020,100,0x25224b);
 restore();
}
} // namespace plate
