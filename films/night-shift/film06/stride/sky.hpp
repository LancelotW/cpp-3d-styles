#pragma once
#include "ink.hpp"
namespace plate {
// Hot bands, scumbled at the edges. All shapes are drawn in the sky's own coordinates.
inline void cloud(double x,double y,double w,double h,int seed,Ink c,double a=1){
 save();translate(x,y);scale(w/1000,h/100);
 begin();move({0,47});to({100,43});
 for(int i=1;i<20;i++){
   double p=i/20.;double d=sin(p*PI);double z=25-58*d*(.19+.95*u(seed,i));
   V b{p*1000+62,z};
   thru({p*1000-4,50.+(z-50)*.58},{p*1000+21,z-7},b);
 }
 to({1092,44});to({862,55});to({946,62});to({240,72});to({425,60});to({51,54});close();fill(c,a);
 for(int i=0;i<10;++i){
  double sx=70+u(seed,50+i)*700,sy=58+u(seed,i+70)*29;
  brush({sx,sy},{sx+80+155*u(seed,99+i),sy-2},1+6*u(seed,123+i),i+seed,c,a*.69);
 }
 restore();
}
inline void sky(double moveX,double sunset,double horizon=610,double offsetY=0){
 Ink high=dye(0x168bbb,0x41277a,sunset),sunlit=dye(0xfde5ad,0xffd17b,sunset);
 flood(high);save();translate(moveX,offsetY);
 auto band=[&](double y,Ink c,int k,double amp){
  begin();move({-600,1240});to({-600,y});for(int i=0;i<=140;i++){
   double x=-600+25*i;to({x,y+amp*(.68*sin(.0034*x+k)+.49*jitter(x*.008,k))-.046*x});
  }to({2900,1240});close();fill(c);
 };
 band(horizon*.30,dye(0x2d9fbe,0x764185,sunset),8,27);
 band(horizon*.47,dye(0x53b7c4,0xb83b76,sunset),12,33);
 band(horizon*.54,dye(0x83cbca,0xee4968,sunset),15,21);
 band(horizon*.61,dye(0x99d1c3,0xfc7650,sunset),19,24);
 band(horizon*.71,dye(0xf7e3a5,0xfda455,sunset),9,18);
 band(horizon*.78,sunlit,1,19);
 for(int i=0;i<66;i++){
   int z=583+i*129;
   double x=-300+2400*u(z,13),y=horizon*(.2+.58*u(z,1))-.046*x;
   brush({x,y},{x+40+338*u(z,2),y-2-22*u(z,6)},2+5*u(z,7),z,pick({corn,red,paper,bruise},z),.05+.13*u(z,9));
 }
 cloud(-226,horizon*.22,581,66,13,dye(paper,0xe67579,sunset),.92);
 cloud(64,horizon*.32,410,29,17,dye(paper,0xf77a63,sunset),.84);
 cloud(1176,horizon*.18,1010,58,21,dye(paper,0x53257c,sunset),.97);
 cloud(953,horizon*.32,816,25,24,dye(0xf7f0cf,0xf49168,sunset),.96);
 cloud(425,horizon*.49,520,43,28,dye(paper,0xffb46c,sunset),.94);
 cloud(632,horizon*.59,760,17,25,dye(paper,0xffcb6c,sunset),.98);
 cloud(1120,horizon*.64,1130,37,55,dye(paper,0x9c396d,sunset),.68);
 for(int i=0;i<13;i++){
  double x=400+1.3*i*27+u(212,i)*62,y=76+32*sin(i*.44)+sym(41,i)*18;
  double w=4+4*u(4,i),h=w*.18+w*.54*sin(8.2*film+i*1.42);
  x+=14*sec+i*2.1*sec;y-=sec*2.5+2*sin(.83*sec+i);
  begin();move({x-w,y-h});thru({x-w*.3,y-h*.66},{x,y});thru({x+w*.4,y-h*.8},{x+w,y-h*1.12});stroke(dye(blue,bruise,sunset),1.08,.78);
 }
 restore();
}
// Folded pennants on the rim. Each family has its own seams and a second shaded plate.
inline void flag(V foot,double pole,double w,int id,double wind,double nightness,bool bare=false){
 if(w<.01)return;
 V apex={foot.x+pole*sym(87,id)*.023,foot.y-pole};
 double mast=std::max(.55,pole*.014);
 Ink iron=dye(bruise,night,nightness);
 seg(foot,apex,mast*1.5,iron);
 seg(foot+V{mast*.58,0},apex+V{mast*.58,0},mast*.5,dye(paper,corn,nightness));
 disc(apex,1.22*mast,corn);
 if(bare)return;
 double h=w*(.50+.064*sym(12,id)),a=id*11.5+film*4.2;
 double b=std::clamp(wind*(.945+.055*sin(9*id+film*1.1)),.0,1.);
 auto proj=[&](double p,double v){
  double f=2.2*PI*p+a+.65*p*p;
  return apex+V{w*(p*(.16+.84*b)+(.038+.035*b)*sin(f)*sin(PI*p)+.1*v*(1-b)*sin(f)),h*(v+.08+.15*p+(1-b)*p*1.16+(.05+.132*b)*sin(f)*p+.024*cos(f*.7)*v)};
 };
 static constexpr Ink pattern[][3]={{pine,paper,track},{red,red,red},{corn,corn,fire},{blue,blue,blue},{fire,paper,fire},{blue,paper,red},{lagoon,paper,lagoon},{red,corn,pine},{corn,blue,track},{fire,fire,fire},{paper,paper,paper}};
 int n=int(u(id,52)*11);
 for(int i=0;i<15;i++){
  double l=i/15.,r=(i+1.08)/15.;
  double sh=.17*E(.0,1.,-cos(a+PI*(l+r)*1.1));
  Ink m=pattern[n][int(l*3+.05)%3];
  m=dye(m,night,sh+.22*nightness);
  poly({proj(l,0),proj(r,0),proj(r,1),proj(l,1)},m);
  if(n==1||n==3||n==10){
    double midY=(.22+.05*sin(l*PI));
    poly({proj(l,midY),proj(r,midY),proj(r,midY+.10),proj(l,midY+.10)},n==10?red:paper,.85);
  }
  if(n==0&&l>.39&&r<.64)disc(proj(l,.52),.06*h,corn);
 }
}
// Lattice masts rise behind the bowl. Late ignition leaves the filament geometry visible.
inline void tower(V foot,double H,int id,double ignition,double dusk,double tilt=0){
 save();translate(foot.x,foot.y);scale(H/300,H/300);turn(tilt);
 Ink frame=dye(0x18305e,0x18162f,dusk),rail=dye(0xffdd85,0xae4168,dusk);
 poly({{-13,5},{-5,-262},{5,-262},{14,5}},frame);
 poly({{8,5},{3,-260},{6,-260},{14,5}},rail);
 for(int i=0;i<15;i++){
  double y=-6-i*16,w=12.5-i*.56;
  line({{-w,y},{w,y-16},{-w+.3,y-16}},1.4,dye(0x2f92a6,0x43336a,dusk),.9);
  seg({-w-3,y},{w+3,y},2,frame);
 }
 for(int j:{-1,1}){
  double k=j;line({{k*8,-205},{k*40,-265},{k*7,-254},{k*64,-278}},4,frame);
  line({{k*3,-236},{k*52,-265}},2,rail);
 }
 for(int n=0;n<5;n++)seg({-73.,-253.+n*2.4},{73.,-253.+n*2.4},n==0?3.6:1.4,frame);
 for(int i=-6;i<=6;i++)seg({i*11.,-252},{i*11.,-242},1.42,frame);
 skew(1,-.03+.04*sym(id),.08,1,0,-281);
 rect(-71,-26,142,54,frame);
 for(int r=0;r<4;r++)for(int i=0;i<11;i++){
  V p{-61.+12.17*i,-18.+r*12.25};
  int q=id*13+i*21+r*273;
  double d=film-ignition-.073*u(q);
  bool lit=d>=0&&(d<.06||d>.126||u(q)>.89);
  Ink lens=dye(0xe8d599,0x674069,dusk);
  disc(p,4.96,lit?0xffac45:lens);
  disc(p+V{-.7,.79},3.45,lit?paper:dye(lens,frame,.62));
  if(lit&&u(q,11)>.807)spark(p,9+13*u(q,8),q,paper,.75);
 }
 if(film>ignition){for(int i=-2;i<=2;i++)disc({i*27.,0},34,dye(corn,paper,.3),.13);}
 rect(-73,-29,146,2,rail);
 restore();
}
} // namespace plate
