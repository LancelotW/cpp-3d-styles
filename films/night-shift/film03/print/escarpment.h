#pragma once
#include "valley.h"
namespace edition::wood::valley {
struct Spur{
 int side;double toe,at,run,depth,rise,slant;int seed;double haze;
 double broad(double u)const{return sm(-.018,.47,u);}
 P3 point(double u,double v)const{
  double b=broad(u),a=seed*.163;
  double ridge=(.76+.121*sin(u*17.+a)+.061*std::sin(34*u+a*3)+.13*wrinkle(u*9.1,seed+42)+.055*wrinkle(u*42,seed+24)+.018*wrinkle(u*131,seed+68));
  double flank=(.26+.74*b)*(.88+.12*std::cos(u*27+a));
  double open=sm(0,.13,u),reefs=.27*std::sin(u*13+a)+.16*wrinkle(u*17,seed+58)+.034*wrinkle(u*77,seed+92);
  double dz=depth*open*(flank*(1.-v)+.076*std::sin(u*19-a)*std::sin(v*pi)-(.27+reefs)*v);
  double Z=at+slant*u+dz;
  double fold=.081*std::sin(21*u+a+v)+.096*wrinkle(u*9,seed+4);
  double Y=rise*b*ridge*(1-v)*(1+fold*v)*open;
  double X=toe+side*(run*u+rise*(.12*b+.07*std::sin(14*u+a)+.12*std::cos(v*2+u*8))*b*(1-v)*open);
  return {X,Y,Z};
 }
};
inline void relief(Ctx c,const Lens&l,const Spur&spur){
 const auto& s=spur;Dice r(s.seed);
 double haze=s.haze;
 Ink black=blend(0x0e293e,0x8da8af,haze),dark=blend(0x173e62,0x97b4b7,haze),blue=blend(0x345f7d,0xc5cdc1,haze),paper=blend(0xc3d5d2,0xf8e8cc,haze),shadow=blend(0x407791,0xdedfc9,haze*.79);
 auto proj=[&](double u,double v){return l(s.point(u,v));};
 auto clipper=[&]{
  M(c,proj(0,0));for(int i=1;i<=320;i++)L(c,proj(i/320.,0));for(int i=201;i>=0;i--)L(c,proj(i/201.,1));close(c);
 };
 Pt top=proj(.44,0),foot=proj(.44,1);
 push(c);clipper();CGContextClip(c);
 wash(c,blue,blend(dark,blue,.36),std::min(foot.y-20,top.y),foot.y);
 for(int i=0;i<65;i++){
  Dice r(513u*s.seed+91u*i);
  double u=(i+.22)/65.,width=r(.008,.078),sway=r(-.03,.039),v=r(.56,1.13);
  Pt a=proj(u,0),b=proj(u+width,0),d=proj(u+sway+width*.6,v),e=proj(u+sway,.5*v);
  if(!visible(a,720)&&!visible(d,760))continue;
  fill(c,i%4==2?shadow:black,r(.13,.6));
  M(c,a);L(c,b);L(c,proj(u+width*.97,.27));Q(c,proj(u+sway+width,.51),d);L(c,e);solid(c);
 }
 // Banded sweeps of cutting light, each with attendant flakes of slate.
 for(int i=0;i<40;i++){
  Dice r(922u*s.seed+119u*i);
  double u=r(.04,.97),wide=r(.009,.083),v=r(.36,1.17);
  double drift=r(-.06,.033),bend=r(-.039,.068);
  Pt a=proj(u,0),b=proj(u+wide,0),g=proj(u+drift,v),e=proj(u+bend,.35*v);
  if(!visible(a,750)&&!visible(g,750))continue;
  double intensity=r(.03,.29);
  fill(c,i%6==0?paper:blue,intensity);M(c,a);L(c,b);Q(c,proj(u+wide+bend,.29*v),g);L(c,e);solid(c);
  for(int j=0;j<6;j++){
   double q=r(.0,wide);
   Pt p=proj(u+q,r(.0,.24)*v),f=proj(u+q+drift,r(.45,1.12)*v);
   fill(c,j%3==1?black:paper,r(.13,.55));
   blade(c,p,proj(u+q+bend,.36*v),f,r(.45,2.46),.41);solid(c);
  }
 }
 // Snow just catches the windward shoulder. Large facets are cut by hand-shaped channels.
 for(int j=0;j<43;j++){
  Dice r(624u*s.seed+491u*j);
  double u=j/43.,w=r(.014,.077),v=r(.14,.32),off=r(-.021,.028);
  Pt a=proj(u,-.03),z=proj(u+off,v),d=proj(u+w,-.02);
  if(!visible(a,610))continue;
  fill(c,j%3?paper:shadow,r(.16,.67));
  M(c,a);L(c,d);Q(c,proj(u+w*.61,v*.29),proj(u+w*.22,v*.19));L(c,z);L(c,proj(u+.008,v*.42));solid(c);
 }
 pop(c);
 // Snowy spurs disappear into a pale horizontal veil low on the valley floor.
 pen(c,blue,.93,.73);M(c,proj(0,.98));for(int i=1;i<=180;i++)L(c,proj(i/180.,1));line(c);
 fill(c,black,.76);
 int trees=0;
 for(int i=0;i<924;i++){
  double u=i/924.,v=.05*r.u();
  auto z=s.point(u,v);Pt p=l(z);
  double m=r(.29,1.34),h=m*(14.+19*sq(std::sin(35*u+s.seed)))*l.factor(z.x,z.y,z.z);
  if(!visible(p,h+124))continue;
  double high=std::max(.84,h);firshape(c,p.x,p.y+high*.24,high,high*.224,.02*h,u*225.);
  if(++trees%63==0)solid(c);
 }solid(c);
 Dice g(s.seed+3411);
 for(int h=0;h<2;h++){
  int count=0;
  fill(c,h==0?black:paper,h==0?.71:.51);
  for(int j=0;j<685;j++){
   Dice g(20973u*h+71u*s.seed+119u*j);
   double u=j/684.,k=1.-h*.012;
   P3 z=s.point(u,k);Pt p=l(z);
   double tall=l.factor(z.x,0,z.z)*g(3.1,18.7);
   if(!visible(p,34))continue;
   firshape(c,p.x,p.y+g(.15,.64)*tall,tall,tall*g(.17,.37),.02*tall,21*u);
   if(++count%60==0)solid(c);
  }solid(c);
 }
 for(int i=0;i<13;i++){
  double group=g(.028,.94),height=g(.11,.92),extent=g(.014,.22),border=g(.018,.18);
  fill(c,i%3?black:shadow,i%3?.72:.75);
  for(int j=0;j<106;j++){
   double u=lim(group+g(-extent,extent)),v=lim(height+g(-border,border)+sin(26*u)*.07);
   auto z=s.point(u,v);Pt p=l(z);
   double high=g(8.,32.)*l.factor(z.x,z.y,z.z);
   if(!visible(p,60))continue;
   firshape(c,p.x,p.y,high,.24*high,.03*high,u*238.);
  }solid(c);
 }
}
inline void gauze(Ctx c,const Lens&l,double z,double x,double y,double width,int seed,double strength){
 Pt a=l(x-14*l.t,y,z);double sc=l.factor(x,y,z);
 cloud(c,a,width*sc,std::min(57.,121*sc),-.003,-1.75,0xf7ecda,strength,seed);
 cloud(c,a+Pt{width*.22*sc,55*sc},width*.6*sc,std::min(13.,32*sc),-.003,-2,0xffefcf,strength*.8,seed+3);
}
inline void walls(Ctx c,const Lens&l){
 relief(c,l,{-1,-576,9307,14700,2655,1746,513,167,.72});
 relief(c,l,{1,936,8805,15530,2317,1945,1150,512,.72});
 gauze(c,l,8508,-10090,157,15871,915,.56);
 relief(c,l,{-1,-1394,6910,9685,1010,1251,-995,824,.605});
 relief(c,l,{1,1433,6291,9482,1554,1581,-1601,618,.61});
 gauze(c,l,6720,851,244,11236,833,.57);
 relief(c,l,{-1,-997,4971,7085,1357,1429,2079,851,.51});
 relief(c,l,{1,1293,4713,6500,1027,1150,1027,153,.485});
 gauze(c,l,4692,-7401,176,7856,114,.74);
 relief(c,l,{1,194,3220,6137,1060,1151,1187,251,.36});
 relief(c,l,{-1,-1200,3054,4255,930,931,453,741,.36});
 gauze(c,l,3331,638,201,5503,746,.64);
 relief(c,l,{-1,-911,2230,4236,704,837,580,385,.25});
 relief(c,l,{1,1113,1931,4660,904,895,501,119,.27});
 gauze(c,l,2120,-4564,133,4694,645,.71);
 relief(c,l,{-1,-1238,1131,4124,691,771,-209,433,.12});
 relief(c,l,{1,837,1387,3920,541,709,145,36,.11});
}
} // namespace
