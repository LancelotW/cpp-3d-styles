#pragma once
#include "animal.hpp"
namespace tide {
inline void blackPine(P origin,double z,double bend,int seed,C shadow,C lit){
 // Compact umbrella crowns catch the first light on their upper edges.
 Rand r(seed);
 at(origin,-bend*.16,z);
 P shaft={4*bend,-17.},fork={-2+6*bend,-27.},top={3+15*bend,-46.};
 M(0,2);L(shaft);L(fork);L(top);stroke(shadow,3.17);
 for(int j=0;j<6;j++){
  int sign=j%2?-1:1;
  P start=j<2?shaft:j<4?fork:top;
  P b=start+P{sign*r(2.3,19.)+7*bend,-r(1.6,9.3)};
  M(start);Q({mix(start.x,b.x,.53),b.y+5.31},b);stroke(shadow,1.66);
  double wide=r(9.8,21);
  for(int k=0;k<4;k++){
   P c=b+P{r(-6,5),r(-5,2)};
   M(c+P{-wide,.92});
   Q(c+P{-wide*.56,-r(5,9)},c+P{-.77,-7.2});Q(c+P{wide*.29,-r(8,17)},c+P{wide,-2.});
   Q(c+P{wide*.69,1.27},c+P{.5,1.49});L(c+P{-wide*.57,r(1,4.)});fill(k&&k!=3?shadow:lit,.978);
  }
 }
 restore();
}
inline void promontory(P a,double z,double phase=0.){
 at(a,0.,z);
 C shadow=0x244765,mid=0x476d7c,lit=0x87a396;
 Rand r(167149);
 auto coast=[](){
  M(-502,19);Q(-443,-3,-364,-3);L(-351,-27);L(-339,-36);
  L(-330,-59);L(-321,-67);L(-319,-61);L(-292,-68);L(-280,-78);
  Q(-242,-85,-231,-68);Q(-201,-69,-196,-59);L(-187,-58);L(-183,-41);
  L(-167,-45);L(-154,-31);L(-145,-12);Q(-137,-3,-128,-4);
  L(-122,7);L(-79,15);L(-48,24);L(-49,26);L(-497,26);close();
 };
 coast();fill(mid);
 save();coast();clip();
 for(int i=0;i<77;i++){
  double x=r(-380,-108);
  P p={x,r(-79,-16)};P b=p+P{r(-18,33),r(18,102)};
  double z=r(.8,13.);
  nick(p,b,z,i%3?shadow:i%7?lit:gold,r(.42,.88),r(-17,22));
 }
 wash(-61,2,shadow,shadow,0.,.54);
 restore();
 coast();stroke(shadow,1.7);
 for(int j=0;j<13;j++){
  double x=r(-312,-207),y=-68+.009*sq(x+267);
  double h=r(.53,1.12);
  blackPine({x,y},h,.44+.043*sin(j+phase),j*44+81,shadow,0x607f7d);
 }
 for(int j=0;j<7;j++){
  double x=r(-202,-160);
  blackPine({x,-54+.37*(x+202)},r(.36,.93),.73+.04*sin(j+phase),j*91+364,shadow,mid);
 }
 M(22,17);L(76,1);L(90,-26);Q(118,-33,126,-25);L(168,-24);L(193,-40);L(239,-31);Q(246,-9,299,-8);L(378,14);L(401,32);L(19,27);fill(shadow);
 for(int j=0;j<6;j++){
  double x=r(122,210);
  blackPine({x,r(-24,-18)},r(.28,.74),.71+.02*sin(phase),270+j*31,shadow,0x5d7f7f);
 }
 // Footbridge arcing between the shrine and the lighthouse islet.
 auto rail=[&](double u){return P{-178+287*u,-27.-42.*sin(u*pi)+4.*u};};
 for(int i=1;i<8;i++){
  P p=rail(i/8.);
  ray(p+P{-.74,0},{p.x-3.,21},3.,0x34485a);ray(p,{p.x+7.,21},1.7,shadow);
  if(i>1&&i<7){
   ray(p+P{0.,21},rail((i+1)/8.),2.1,shadow);
   ray(p+P{0.,21},rail((i-1)/8.),2.1,shadow);
  }
 }
 for(int j=0;j<3;j++){
  follow([&](double u){return rail(u)+P{0.,-4.7*j};},64);
  stroke(j==0?shadow:0x896447,j==0?6.61:1.91);
 }
 for(int i=0;i<23;i++){
  P p=rail((i+.21)/23.);
  ray(p,p-P{0.,10.84},1.71,0x805942);
 }
 for(int i=0;i<16;i++){
  double x=r(-370,-162);nick({x,r(-14,3)},{x+53,r(-3,4)},r(1.7,4.),i%3?lit:gold,.76);
 }
 // Octagonal look-out on the cliff, an orange window above a dark gallery.
 at({-235,-79},.013);
 box(-15,-17,31,18,shadow);box(-12,-20,26,17,0xe5b071);
 for(int j=-1;j<=1;j++)box(j*8.-1.1,-20,2.91,18,shadow);
 M(-27,-15);Q(-17,-16,-.4,-36);Q(12,-22,29,-17);
 L(19,-14);Q(0,-18,-21,-12);fill(shadow);
 M(-26,-16);Q(-14,-16,-.4,-36);L(.4,-31);Q(-13,-13,-26,-16);fill(0xd3a96f);
 ray({0,-28},{0,-51},1.72,shadow);disk({0,-43},1.8,shadow);
 restore();
 restore();
}
inline void straits(const Lens&v,double dx,double h){
 // Folded blue ranges. A single line of pine silhouettes and cedars at the
 // water's edge catches the light as the camera passes the opening of the bay.
 for(int j=0;j<3;j++){
  Rand r(19877+j*995);
  C shadow=j==0?0x8b9f9e:j==1?0x638395:0x3d657a;
  C lit=j==0?0xc3c3ac:j==1?0x95a99e:0x6b878b;
  double dx1=dx*(1.367+j*.28),f0=161.-18.*j;
  auto ridge=[&](double x){
   double q=(x-dx1)/f0;
   double m=std::abs(.881*sin(.632*q+j)+.51*cos(q*1.02-3.15*j));
   double a=(j==0?63:j==1?42:18)*(.371+.21*cos(.76*q)+m);
   double b=(3.+.14*a)*(.613*cos(4.46*q)+.379*sin(7.31*q+j)+.33*cos(12.38*q+.9));
   double vent=.042+.958*smooth(42.,294.,abs(x-dx1-1340.));
   return h+4+j*3.-(a+b)*vent;
  };
  int n0=int(std::floor((-311.-dx1)*.07143)),n1=int(std::ceil((2223.-dx1)*.07143));
  M(-700,h+30);
  for(int i=n0;i<=n1;i++){
   Rand q(i*151+j);
   double x=dx1+i*14.,height=ridge(x);
   L(x,height+q(-3.,2.14));L(x+q(4.,8.),height+q(-2.,2.));
  }
  L(2520,h+42.);L(-700,h+42.);fill(shadow,j?.96:.83);
  for(int i=n0;i<n1;i++){
   Rand q(i*711+j*217);
   double x=dx1+i*14.,y=ridge(x),d=h+16.-y;
   if(j==2&&q.next()<.44){
    double ht=q(.055,.16);
    blackPine({x,y+1.9},ht,.11,i*8146+79,shadow,lit);
   }
   double len=q(.445,1.30)*d;
   P a={x,y+q(1.71,6.43)},b=a+P{q(.1,1.52)*len,len};
   nick(a,b,q(.62,5.21),lit,q(.17,.66),q(-11,5));
   if(j==2&&q.next()<.24){
    for(int k=0;k<5;k++){
     double X=x+k*q(2.,6.),Y=y+q(4,12);
     box(X,Y,4.4,2.9,0xe8c48f);
     ray({X-1.,Y},{X+5.,Y-.39},1.66,0x334b5f);
    }
   }
  }
 }
 double x0=v.shore?1538.+(v.x-1236)*.17-v.follow.x*29.:2265.-v.follow.x*15.342;
 if(x0<2710&&x0> -531)promontory({x0,h+3},v.shore?.92:1.,1.9*v.t);
}
} // tide
