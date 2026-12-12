#pragma once
#include "splash.hpp"
namespace tide {
constexpr C malachite=0x1f9292,deep=0x092d59,bottle=0x0a4d67,pearlLight=0xe1f2ca;
inline double surfaceY(const Lens&v,double x){
 double q=v.inv({x,v.y}).x;
 for(int j=0;j<2;j++)q+=(x-v.map({q,water(q,v.t)}).x)/v.g;
 return v.map({q,water(q,v.t)}).y;
}
inline void basin(const Lens&v,double delta=0){
 // Keep all of the detail at the intersection with the surface. Far under
 // the wave a rectangle suffices. On the way back up, a refracting
 // film of green water hangs over the lens until the foam reaches it.
 if(v.t>9.35){clip(-10.,-10.,1940.,1100.);return;}
 follow([&](double x){return P{x,surfaceY(v,x)+delta};},280,-110.,2070.);
 L(2120,2370);L(-110,2370);close();clip();
}
inline void lightwell(const Lens&v){
 // Silver light in green water. The rays start on the ridges of the
 // surface. Faint lateral striations move through them as the air escapes.
 double t=v.t;
 double head=surfaceY(v,978);
 double fall=smooth(8.7,10.16,t)*(1-smooth(11.39,12.72,t));
 double cast=std::clamp((v.follow.x-77.29)*8.39,-300.,300.);
 C sky=dye(0xceedce,0x54bdaf,fall),sole=dye(0x086f82,0x073767,fall);
 wash(0,1148,sky,sole);
 wash({-105.,431.},{719.,513.},0x033e6e,0x116d86,.781,.0);
 wash({2111.,431.},{1324.,539.},0x074371,0x0a5579,.49,.0);
 double xo=1519.-cast+97*sin(t*.87),yo=max(-310.,head);
 // A slow movement of cold light behind the head and the little red sphere.
 for(int j=7;j>=0;j--){
  double w=286.+142*j,h=238.+88*j;
  oval({xo,218.+270.*fall},w,h,0x87dac2,.047+.028*sin(j*.37));
 }
 v.sky(.46);
 double u=t*1.52;
 for(int j=0;j<33;j++){
  Rand r(9231+j*173);
  double x=r(62.,2470.)-cast*1.65+85*sin(u+j*.71);
  double w=r(7.,134.)*(j%7==0?2.:1.),splay=x*.23-794;
  double level=yo+r(-167.,98.);
  double pulse=.69+.24*sin(t*2.18+j*2.81)+.07*cos(t*4.37+j*3.99);
  double op=(j%5==0?.32:j%3==2?.225:.123)*pulse;
  C top=j%4?0xc1edc8:0x7cd7bd;
  double stop=r(648.,1355.);
  double end=w*r(1.314,2.41);
  P a={x-w*.33,level},b={x+w*.667,level};
  P c={x+splay+end*.5,stop},d={x+splay-end*.5,stop};
  save();M(a);L(b);L(c);L(d);close();clip();
  wash(level,stop,top,0xa7ecbc,op,.0);
  restore();
  if(j%3==0){
   nick(a,d,r(.94,3.71),0xd7f1ca,.22*pulse);
   nick(b,c,r(1.1,8.),0xacedd3,.24*pulse);
   P p=mix(a,b,.73),q=mix(c,d,.27);
   nick(p,q,w*.071,0x9be0c9,.32*pulse);
  }
 }
 restore();
 // Cloudy ink at the sides and bottom, cut away in diagonal ranks.
 for(int j=0;j<12;j++){
  Rand r(5181+74*j);
  double x=r(-860.,2160.)+47*sin(1.3*t+j)-cast*.58;
  double y=r(482.,1224.);
  double thick=r(43.,194.);
  M(x-722,y+620);Q(x+42,y+31,x+thick,y-61);L(x-73,y+49);
  Q(x-264,y+398,x-654,y+421);close();
  fill(j%2?0x224f7e:0x0a6c80,.072*fall);
 }
 wash(740,1151,0x085374,0x05335f,0.,.42*fall);
}
inline void skylights(const Lens&v){
 // Irregular clear panes under a wind-ruffled surface. Their lower edges
 // slow almost to a standstill at the bottom of the dive.
 double t=v.t;
 double s0=surfaceY(v,960.);
 // Use relative distance to recede to the ceiling. The lower edge never
 // visibly reverses when the swimmer begins coming back up.
 double h=.5*(s0-237.+sqrt(sq(s0+237.)+sq(69.)));
 double pull=smooth(-237,-960,s0);
 h+=pull*(174.+47.*sin(1.41*t));
 double rate=.53+.47*(1.-pull);
 double skyShift=(v.follow.x-83.41)*74.;
 v.sky(1.);
 move(0.,h);
 for(int j=0;j<11;j++){
  Rand rng(21387+173*j);
  double wobble=t*rng(1.87,2.81);
  double y=j*(13.+.927*j)*rate;
  double A=(16.+2.21*j)*rate;
  double span=161.+j*18.;
  double drift=skyShift/(.65+.076*j)+t*rng(-32.,31.);
  auto f=[&](double x){
   double u=x+drift;
   return y+A*(.31*sin(.0094*u+wobble)+.53*cos(.0137*u-wobble*.71+1.76*j)+.156*cos(.0337*u+wobble*1.8));
  };
  double sheen=(1.-.75*pull)*(.87-.061*j);
  if(j>=2){
   follow([&](double x){return P{x,f(x)};},147,-327.,2339.);
   follow([&](double x){return P{x,f(x)+A*(.39+.21*cos(x*.013+t*2.3))};},147,2339.,-327.,false);
   fill(j%2?0x1a7f83:0x368e92,.61*sheen);
  }
  int first=int(std::floor((drift-873.)/span)),last=int(std::ceil((drift+2671.)/span));
  for(int i=first;i<=last;i++){
   Rand r((i+673)*277+j*19);
   double a=(i+r(-.371,.633))*span-drift;
   double len=r(.53,2.775)*span;
   double width=A*r(.211,.96);
   double phase=r(0.,tau);
   double tt=phase+.77*wobble;
   double depth=sin(tt)*A*.213;
   C k=r.pick({0xc8edcd,0x5dc7b6,0xe7f8d7,0x40aea2,0x2e94a0,0xb1e5c5});
   auto m=[&](double u){double x=a+len*u;return P{x,f(x)+depth+A*.134*sin(7.92*u+tt)};};
   auto low=[&](double u){P p=m(u);double d=sin(pi*u);
    return p+P{-32.*d,width*d*(1.06+.46*cos(5.33*u+tt))};
   };
   follow(m,22);follow(low,21,1.,0.,false);fill(k,sheen*r(.34,.98));
   if(i%3==2)knife(low,21,1.94+1.73*sin(tt),0xc7f8d9,sheen);
   if(i%2==0){
    for(int n=0;n<3;n++){
     double u=r(.012,.739),v=r(.12,.26);
     P p=m(u),q=low(u+v);
     nick(p,q,r(1.4,4.27),n%2?0x308d97:0xf0f7d6,r(.39,.72)*sheen,r(-9.,4.));
    }
   }
  }
 }
 restore();
}
inline void sparkle(P o,double radius,double roll,double strength=1.,bool shining=false){
 if(radius<.34||strength<.012)return;
 if(radius<3.81){
  double detail=smooth(1.43,3.81,radius);
  oval(o,radius,radius*(.88+.109*sin(roll)),shining?foam:0xe3f2d9,strength*(1.-detail));
  strength*=detail;
  if(strength<.017)return;
 }
 at(o,roll,radius);
 double r=.047*sin(roll*3.);
 auto lens=[&]{
  M(-.92,-.14);B(-.83,-1.17,.27,-1.25,.827,-.61);Q(1.31,.19,.64,.73+r);B(.096,1.18,-.89,.82,-.92,-.14);close();
 };
 lens();fill(0x0f7090,.23*strength);
 lens();stroke(0x06385f,.136,strength*.94);
 M(-.85,-.099);B(-.637,-1.13,.21,-1.16,.699,-.632);Q(.013,-.964,-.41,-.206);L(-.59,.118);Q(-.81,.171,-.85,-.099);fill(shining?white:0xe6f2d1,.91*strength);
 M(-.743,.33);Q(.5,1.19,.844,-.18);Q(.946,.67,.209,.831);Q(-.44,.924,-.743,.33);fill(0x8de0c5,.98*strength);
 nick({-.62,.51},{.711,.14},.146,0xbde9c9,.79*strength,.43);
 disk({-.161,-.33},.141,foam,strength);
 disk({.39,.527},.11,0xeaffd8,strength);
 restore();
}
inline void plankton(const Lens&v,int level){
 double t=v.t;
 int nx=level?27:79,ny=level?17:32;
 double depth=level?.68:.19;
 double glide=(v.follow.x-82)*43*depth,fall=(v.follow.y-17.)*47*depth;
 double sx=(2307./nx),sy=1549./ny;
 double fly=level?123.:41.;
 for(int j=-9;j<ny+16;j++)for(int i=-8;i<nx+11;i++){
  Rand r(1827+j*41341+i*17371+level*107941);
  double z=r(.41,1.716),wind=r(-5.,12.);
  double x=(i+r.next())*sx-glide*z+wind*(t-10)+8*sin(t*2.21+i+j);
  double y=(j+r.next())*sy-fall*z-fly*z*(t-10.)+6*cos(t*2.74+j-i);
  if(y< -41.||y>1121.||x< -50.||x>1970.)continue;
  double alpha=(.76+.24*sin(3.124*t+17.373*i+.474*j))*r(.14,.82);
  if(!level){
   double size=r(.43,1.51);
   nick({x-size*.64,y+1.75*size},{x+size*.74,y-size*2.},size,r.pick({0x9ee6c4,0xfff7cc,0x284c74}),alpha,r(-1.,1.)*size);
  }else{
   double f=r.next();
   if(f<.33)sparkle({x,y},r(1.31,5.86),r(-.71,.31)+.23*sin(t*2.+j),alpha);
   else nick({x,y},{x-r(2.,8.),y+r(1.,9.)},r(.64,2.41),f>.73?0xe4f1ce:0xace8c8,alpha);
  }
 }
}
} // tide
