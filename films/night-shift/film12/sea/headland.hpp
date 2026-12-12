#pragma once
#include "spindrift.hpp"
namespace tide {
inline void susuki(P p,double z,double t,int seed,bool bright){
 // Wind through grass on the ledge. The golden awns are grouped into
 // distinct plumes and each blade uses the bend of its own stem.
 at(p,0,z);Rand r(seed);
 C blade=bright?0x4a6755:0x324855;
 for(int j=0;j<47;j++){
  double q=r(-1.,1.),v=r(.13,.94),a=r(-.13,.07);
  double gust=sin(4.31*t+p.x*3.17+j*.049);
  P root={a,0};
  P crown={a+q*v*.82-v*.33+gust*.067,-v*(1.-.4*abs(q))};
  P e=crown+P{.29*q-.16,.087+q*q*.128};
  C k=r.pick({blade,0x998947,0x626f51,0x293d43,0xc39241});
  sweep(root,{a,-.28*v},crown,e,r(.008,.034),k,.98);
  if(j%3==2)nick(mix(root,crown,.46),crown,.005,0xf9df98,.82);
 }
 for(int j=0;j<8;j++){
  double q=r(.5,1.53),bend=r(-.44,-.18)+.072*cos(4.71*t+j*.464+p.x);
  P a={r(-.156,.16),.041},b={a.x+bend*.19,-.46*q},c={a.x+.59*bend,-.78*q},e={a.x+bend*1.23,-q};
  auto f=[&](double s){return bez(a,b,c,e,s);};
  M(a);B(b,c,e);stroke(blade,.0096);
  for(int m=0;m<23;m++){
   double u=r(.69,.99),side=m%2?1.:-1.;
   P v0=f(u),v1=f(u+.09);
   P hair=mix(v0,v1,1.3)+(v1-v0).perp().unit()*(r(.027,.086)*side);
   C col=r.pick({0xb58747,0xe6b455,0xeacf85,0xffe4ae,0xa77d39});
   nick(v0,hair,r(.009,.021),col,.98,.013*side);
  }
 }
 restore();
}
inline void basalt(P p,double z,int seed){
 Rand r(seed);
 at(p,0,z);
 double y=r(.18,.53),depth=r(1.11,3.93),slant=r(-.072,.315);
 P top={0.,0.},a={.95,y*.13},b={.87,y+.07},c={1.04+slant,depth-.09};
 P d={-.17+slant,depth+.018},e={.06,.52*y};
 M(top);L(a);L(b);L({b.x+.183,b.y+.31});L({c.x-.096,c.y-.61});L(c);L(d);L(e);close();
 fill(r.pick({0x2b3c51,0x26374b,0x1e3548,0x1a3041}));
 M(top);L(a);L({.77,y*.33});L({.41,y*.29});L({.39,y*.417});L({.27,y*.42});L({.14,y*.58});L({.29,y*.7});L({.19,y*.74});L(e);fill(0x5b6963,.98);
 M(.17,y*.48);L(.39,y*.47);L(.61,y*.76);L(.71,depth-.76);L(.49,depth-.24);L(.27,depth+.03);L(.35,depth*.77);fill(r.pick({0x344653,0x3f4e59,0x475359}));
 M(.44,.06);L(.53,.079);L(.64,.25);L(.61,.91);L(.493,.414);fill(0xa48c65);
 for(int i=0;i<23;i++){
  double x=r(.083,.89),u=r(.1,.91),y0=r(.13,1.)*y;
  P a={x,y0},b={x+.107+u*slant,u*(depth-y)+y0};
  if(i%3==0)b.y*=.44;
  nick(a,b,r(.006,.057),r.pick({0x354655,0x12293f,0x7d7b66,0x182b41,0x8c7b62,0x10273d}),r(.46,.81),r(-.128,.144));
 }
 for(int i=0;i<9;i++){
  double x=r(.05,.8),y=r(.3,depth-.2);
  P a={x,y};
  M(a);L({x+.173,y+.054});L({x+.206,y+.121});L({x+.321,y+.142});stroke(0x152b3f,r(.005,.019),.9);
  nick(a,{x+.21,y+.061},.012,0xa98c65,.57);
 }
 restore();
}
inline void bluff(const Lens&v){
 if(v.t>3.1)return;
 v.begin();
 double left=v.follow.x-(v.x+239)/v.g;
 double right=v.follow.x+(2192-v.x)/v.g;
 if(left>13){restore();return;}
 // Warm exposed sandstone across the tops of black columnar basalt.
 auto profile=[](){
  M(-12,-.12);L(11.792,-.046);L(12.018,-.033);L(12.23,.084);L(12.27,.15);
  L(12.12,.223);L(12.131,.671);L(12.073,.876);
  L(12.084,1.833);L(11.88,2.147);L(11.94,3.516);L(12.12,3.71);L(12.29,3.743);
  L(12.38,4.28);L(12.68,4.72);L(12.46,5.11);L(12.75,5.176);L(13.39,7.06);
  L(13.21,7.14);L(13.44,8.63);L(14.38,8.8);L(14.79,10.47);L(14.76,28.6);
  L(-12,28.6);close();
 };
 save();profile();clip();
 wash(.061,8.36,0x40414b,0x0d243a);
 for(int k=5;k>=0;k--){
  double scale0=1.38+.32*k;
  for(int i=-12;i<=13;i++){
   double x=i*scale0+.51*k;
   if(x<left-4.3||x>right+2.)continue;
   Rand r(i*74+k*147);
   basalt({x,k==0?r(.124,.326):k*1.824+r(-.51,.36)},scale0*r(.94,1.17),1834+131*i+k*51);
  }
 }
 M(-12,-1);L(12.4,-1);L(12.35,.14);
 Rand r(861436);
 for(int i=0;i<102;i++){
  double x=12.326-i*.219;double y=.227+.117*cos(2.79*x)+r(-.092,.14);
  L(x,y);L(x-.072,y+r(-.011,.094));
 }
 L(-12,.37);close();fill(0x9b7654);
 M(-12,-1);L(12.5,-1);L(12.29,.129);
 for(int i=0;i<139;i++){
  double x=12.32-i*.172;double y=.15+.079*cos(2.97*x)+r(-.048,.063);
  L(x,y);L(x-.064,y+r(-.023,.081));
 }
 L(-12,.27);close();fill(0xe9b560);
 M(-12,-1);L(12.1,-.94);L(12.29,.108);
 for(int i=0;i<221;i++){
  double x=12.34-i*.106;double y=.074+.041*cos(2.58*x)+r(-.035,.037);
  L(x,y);L(x-.021,y+r(-.018,.037));
 }
 L(-12,.19);close();fill(0xf4d692);
 for(int i=0;i<701;i++){
  double x=r(-7.5,12.21),y=r(-.113,.259);
  double width=r(.028,.619);
  P a={x,y},b={x+width,y+r(-.037,.021)};
  C col=r.pick({0x966d42,0xf8d97a,0xffe9b4,0xa48252,0xe4a659,0xffeba3,0x7e643e});
  nick(a,b,r(.002,.018),col,r(.43,.91),r(-.035,.033));
 }
 for(int j=0;j<76;j++){
  double x=r(-8.79,12.15),y=r(.072,.193);
  M(x,y);L(x-.097,y+.014);L(x-.098,y+.043);L(x-.179,y+.063);L(x-.217,y+.126);
  stroke(0x724f3e,.0067,.91);
  nick({x-.032,y+.004},{x-.092,y+.037},.018,0xffdb79);
 }
 restore();profile();stroke(0x1c3148,.017);
 // Slender shelf of light on the seaward edge.
 sweep({12.23,.081},{12.09,.52},{12.182,.89},{12.063,1.97},.057,0xe1af68);
 sweep({12.19,.28},{12.075,.627},{12.154,1.64},{11.876,2.147},.027,0xf1cb73);
 // A puddle catches the sun before it skips away.
 double ur=firstBounce,bx=ballPath(ur).x;
 auto pool=[&]{
  M(bx-.71,.061);L(bx-.412,.043);Q(bx-.409,.006,bx+.04,.016);
  Q(bx+.1,-.011,bx+.37,.011);Q(bx+.51,.023,bx+.711,.027);
  Q(bx+.84,.059,bx+.35,.076);L(bx+.469,.097);L(bx-.086,.086);Q(bx-.548,.082,bx-.71,.061);close();
 };
 pool();fill(0x7e957f,.73);pool();stroke(0xb28049,.007);
 nick({bx-.371,.032},{bx+.37,.034},.018,0xffe7a6,.87);
 P q=ballPath(v.t);
 if(v.t<jump1){
  double w=.169-.081*sat(abs(q.y));
  double hit=1.-smooth(.107,1.08,max(0.,-q.y));
  nick({q.x-w,.055},{q.x+w,.052},.044,0x9b4f33,.45*hit,.001);
  nick({q.x-w*.71,.063},{q.x+w*.78,.062},.029,0xf47336,.79*hit,.001);
  if(v.t>=ur){
   double age=v.t-ur;
   for(int j=0;j<28;j++){
    double s=r(.027,.147),u=r(-1.5,1.5),g=r(.21,1.23);
    P p={bx+age*u,-g*age+2.36*age*age};
    if(p.y<.03)drop(p,std::atan2(4.72*age-g,u),.13*s,.073*s,paper,0x927554);
   }
  }
 }
 restore();
}
inline void cliffGrass(const Lens&v){
 if(v.t>2.66)return;
 v.begin();Rand r(78696);
 for(int i=0;i<22;i++){
  double x=-7+.84*i+r(-.27,.27),z=r(.238,.783);
  if(i%5==1)z*=1.28;
  if(x<v.follow.x-(v.x+390)/v.g||x>v.follow.x+(2270-v.x)/v.g)continue;
  susuki({x,r(.28,.65)},z,v.t,150+i,i%2);
 }
 susuki({11.756,.53},.512,v.t,118,true);
 susuki({12.127,3.78},.719,v.t,128,false);
 susuki({12.34,4.127},.417,v.t,137,true);
 restore();
}
} // tide
