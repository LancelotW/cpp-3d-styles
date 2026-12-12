#pragma once
#include "well.hpp"
#include "botany.hpp"
namespace tide {
inline void bladderwrack(P root,double z,double t,unsigned seed,bool golden,bool near=false){
 // Ribbon blades fold alternately towards and away from the surface.
 // Thin bubbles catch in the hollows of the stems.
 Rand rng(seed);
 at(root,0,z);
 C leaf=near?0x092a47:golden?0x597c56:0x11506a;
 C edge=near?0x173650:golden?0x284d4b:0x0b3559;
 C vein=near?0x277075:golden?0xccad58:0x2b937d;
 for(int j=0;j<8;j++){
  double len=rng(.43,1.06),bend=rng(-.34,.29),phase=rng(-1.48,1.53),origin=rng(-.14,.14);
  double width=rng(.021,.047),rate=rng(1.33,2.21);
  auto f=[&](double u){
   double sway=sin(t*rate+root.x*1.34-3.*u+phase);
   double curve=.056*sin(12.21*u+.75*sway+phase);
   return P{origin+len*u*(bend+.157*sway)+u*curve,-len*u+.018*sin(4.44*u+phase)*u};
  };
  auto lip=[&](double u,double side){
   double a=(.64+.29*sin(19.11*u-t*2.1+phase)+.22*cos(37.31*u+phase+t*1.4));
   double f0=std::pow(max(.0,sin(u*pi)),.411);
   return f(u)+P{width*side*a*f0,.011*side*f0};
  };
  auto blade=[&]{
   follow([&](double u){return lip(u,1);},39);follow([&](double u){return lip(u,-1);},39,1.,0.,false);close();
  };
  blade();fill(j%3==0?edge:leaf,.976);blade();stroke(edge,.0041,.71);
  knife([&](double u){return lip(u,-.641);},36,.0031,vein,.93);
  knife([&](double u){return f(u);},27,.0048,vein,.69);
  for(int k=0;k<6;k++){
   double u=(k+.41)/6.;
   double light=smooth(.21,-.38,sin(19.11*u-t*2.1+phase));
   P p=lip(u,-.84),e=lip(u+.073,.84);
   nick(p,e,.015,vein,.53*light,.013);
  }
  if(j%3!=0)continue;
  for(int k=0;k<9;k++){
   double u=(k+.457)/9.;
   int s=(k%2)?-1:1;
   P p=f(u),q=p+P{s*rng(.066,.132),rng(-.142,-.024)};
   P start=mix(p,q,.28);
   nick(p,q,.006,vein,.94);
   sweep(start,start+P{.017*s,.012},q+P{-.024*s,.041},q,.044,j%2?leaf:vein,.96);
   nick(start,q,.004,edge,.74,.016);
   if(k%3==0){
    double z=rng(.009,.019);
    disk(mix(p,q,.73),z,vein);
    disk(mix(p,q,.73)+P{-.37*z,-.24*z},z*.35,golden?0xffd79d:0x70b699,.92);
   }
  }
 }
 restore();
}
inline void basaltStone(P p,double z,int seed){
 at(p,0,z);
 Rand r(seed);
 Rand form(seed*31);scale(form(.85,1.37)*(form.i(2)?1:-1),form(.54,1.18));
 CGContextConcatCTM(plate,CGAffineTransformMake(1.,form(-.076,.075),form(-.34,.41),1.,0.,0.));
 auto shape=[](){
  M(-.57,.04);L(-.51,-.14);Q(-.43,-.16,-.371,-.219);
  L(-.33,-.237);L(-.31,-.28);Q(-.186,-.383,-.06,-.354);
  L(.081,-.333);Q(.211,-.364,.293,-.29);L(.31,-.21);
  L(.396,-.19);L(.451,-.114);L(.603,-.085);L(.66,.012);
  Q(.151,.096,-.39,.067);close();
 };
 shape();fill(0x103d57);
 save();shape();clip();
 wash(-.37,-.016,0x3f9787,0x102e51);
 for(int i=0;i<47;i++){
  P a={r(-.51,.61),r(-.396,.062)},b=a+P{r(-.068,.183),r(.016,.27)};
  nick(a,b,r(.005,.029),r.pick({0x194565,0x0e314f,0x175e68,0x53977d}),.84,r(-.012,.03));
 }
 M(-.71,-.48);L(.65,-.48);L(.68,-.12);L(.261,-.166);L(.203,-.235);L(.069,-.236);
 L(.091,-.289);L(-.053,-.279);L(-.126,-.31);L(-.21,-.278);L(-.24,-.284);
 L(-.33,-.237);L(-.394,-.105);L(-.432,-.139);L(-.756,-.004);fill(0x74b699,.71);
 for(int i=0;i<19;i++){
  double x=r(-.54,.49),y=r(-.38,-.11);
  nick({x,y},{x+r(.013,.174),y+r(-.02,.014)},r(.004,.016),r.pick({0x40786a,0x356354,0x84b790}),.93);
 }
 restore();shape();stroke(0x0d2d4b,.011,.941);
 restore();
}
inline void fanShell(P p,double angle,double z,bool yellow){
 at(p,angle,z);
 auto line=[&](double a){return P{sin(a),-cos(a)};};
 M(0.,0.);
 for(int i=0;i<11;i++){
  double a=-1.1+.2*i;
  L(line(a));Q(line(a+.1)*1.14,line(a+.2));
 }
 L(0,0);fill(yellow?0xf0c66e:0xa4ccad);
 for(int i=0;i<11;i++){
  double a=-1.1+.2*i;
  nick({0.,0.},line(a),.071,ink,.78,.046);
 }
 restore();
}
inline void garden(const Lens&v,bool near=false){
 double t=v.t;
 if(t<8.917||t>12.664)return;
 double depth=v.follow.y;
 double y0=20.69;
 double centre=88.74+(v.follow.x-88.74)*(near?1.41:.87);
 double z=near?1.196:.88;
 at({v.x,v.y},v.angle,z*v.g);move(-centre,-depth);
 auto floor=[&](double x){return y0+.157*sin(.913*x)+.129*cos(x*1.967)+.13*cos(x*3.832);};
 // Hazy far shelves, the outlines of kelp in a tidal race.
 if(!near){
  for(int j=0;j<3;j++){

   double origin=85.91+(centre-85.91)*(.16+.09*j);
   auto line=[&](double x){return P{x,19.31+j*.61+.489*sin(x*1.297+j*.74)+.337*cos(x*2.93+j*.57)};};
   save();
   move(centre-origin,0.);
   follow(line,194,72,110);L(110,38);L(72,38);close();fill(j==0?0x186478:j==1?0x155373:0x0f4669,.484+.136*j);
   for(int k=0;k<46;k++){
    Rand q(1681+j*13777+k*337);
    double x=73.+k*.766+q(-.127,.23);P a=line(x);
    if(abs(x-origin)>9.51)continue;
    for(int m=0;m<9;m++){
     double dy=q(.246,.855)*(.77+.36*cos(k*1.53+j*.74)),dx=q(-.42,.391)+.16*sin(t*1.81+x);
     P b=a+P{dx,-dy};
     sweep(a+P{q(-.23,.21),.08},a+P{-.16,-.38*dy},b+P{.39,.41},b,q(.017,.078),j?0x103c5c:0x195572,.53);
    }
   }
   restore();
  }
  // A low field of silt with dark whorls and the moving net of light.
  auto ridge=[&](double x){return P{x,floor(x)};};
  follow(ridge,488,72,109);L(109,35.);L(72,35.);close();
  save();clip();wash(20.02,22.159,0x3e9d8f,0x0b3b5f);
  Rand r(3351);
  for(int k=0;k<522;k++){
   double x=r(76.,101.),y=r(20.25,23.17);
   P p={x,y},q={x+r(.027,.582),y+r(-.071,.082)};
   nick(p,q,r(.005,.05),r.pick({0x4c957d,0x1e6469,0x0b3f60,0x759972,0x328d83}),r(.41,.94),r(-.112,.12));
  }
  for(int row=0;row<13;row++)for(int j=0;j<24;j++){
   double x0=77.+.9*j+.32*cos(.86*row+t*1.41),y0=19.91+.188*row;
   if(abs(x0-centre)>9.)continue;
   auto beam=[&](double u){double x=x0+u*1.08;return P{x,y0+.159*sin(x*1.721+t*2.31+.79*row)+.107*cos(3.171*x+1.04*t)};};
   knife(beam,11,.012+.048*sq(sin(j*13.92+row*1.912-t*2.31)),row%2?0x8dc495:0x58ab8e,.64);
   sweep(beam(.23),beam(.31)+P{0.,.15},beam(.66)+P{-.09,.21},beam(.84)+P{.07,.18},.019,0xc1cf92,.54);
  }
  restore();
  for(int i=0;i<9;i++){
   double x=80.073+i*2.466+.581*sin(i*81.2);
   if(abs(x-centre)<8.)frond({x,floor(x)+.19},.46+.43*sq(cos(31.61*i)),t,71+i*33);
  }
  for(int j=0;j<44;j++){
   Rand r(13+j*1074);
   double x=77.3+j*.532+r(.03,.49),y=floor(x)+r(.014,.41);
   if(abs(x-centre)>7.9)continue;
   double s=r(.26,1.17);
   if(j%4==0)bladderwrack({x,y},r(.42,1.817),t,j*73+11,j%3==0);
   basaltStone({x,y},s,j*89+223);
   if(j%3==1)fanShell({x+.33,y+.056},r(-.61,.54),r(.073,.159),j%2);
   if(j%6==1){
    P a={x-r(.22,.31),y-r(.071,.133)};
    starburst(a,r(.084,.158),t,7381+77*j);
    starburst(a+P{.137,.029},r(.067,.116),t,7721+39*j);
   }
  }
  save();
  follow([&](double x){return ridge(x)-P{0.,.118};},419,72.,109.);
  L(109.,38.);L(72.,38.);close();clip();
  refracted(centre,t);
  restore();
 }else{
  for(int j=0;j<14;j++){
   Rand r(j*419+164391);
   double x=74.+2.06*j+r(-.39,.598),y=21.91+r(-.23,.78);
   if(abs(x-centre)>7.9)continue;
   double h=r(1.37,3.3);
   if(x>85.1&&x<91.23)h*=.41;
   bladderwrack({x,y},h,t,j*11647+71,j%2,true);
  }
 }
 restore();
}
} // tide
