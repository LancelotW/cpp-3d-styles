#pragma once
#include "weather.h"
namespace edition::wood::valley {
struct P3{
 double x,y,z;
 P3 operator+(P3 p)const{return {x+p.x,y+p.y,z+p.z};}
 P3 operator-(P3 p)const{return {x-p.x,y-p.y,z-p.z};}
 P3 operator*(double k)const{return {x*k,y*k,z*k};}
};
inline P3 interpolate(P3 a,P3 b,double t){return a+(b-a)*t;}
struct Lens{
 double t,x,y,z,yaw,pitch,cs,sn,cp,sp,f,h,sun,sundisc;
 explicit Lens(double seconds):t(seconds){
  double rise=sm(-.22,4.43,t),bank=sm(4.86,9.89,t);
  x=251*(t-4.55)+8.2*sq(std::max(0.,t-5.06));
  z=145*(t-4.45)+67*sin(.93*t+.15);
  y=194+1025*rise+58*sin(.92*t-1.63)-466*bank;
  yaw=-.21+.465*sm(-1.85,9.9,t)+.049*sin(1.3+.73*t);
  f=1164.-116*rise+98*bank;
  h=619-382*sm(.32,4.69,t)+201*bank+22*sin(t*1.11);
  pitch=atan((600-h)/f);cs=cos(yaw);sn=sin(yaw);cp=cos(pitch);sp=sin(pitch);
  sun=963-1551*std::tan(yaw)-14.7*t;sundisc=281.-58*rise+24*bank;
 }
 Pt operator()(double X,double Y,double Z)const{
  double dx=X-x,dz=Z-z,down=y-Y,side=dx*cs-dz*sn,d=dx*sn+dz*cs;
  double den=std::max(89.,d*cp+down*sp);
  return {900+f*side/den,600+f*(down*cp-d*sp)/den};
 }
 Pt operator()(P3 p)const{return (*this)(p.x,p.y,p.z);}
 double factor(double X,double Y,double Z)const{
  return f/std::max(89.,((X-x)*sn+(Z-z)*cs)*cp+(y-Y)*sp);
 }
};
inline bool visible(Pt p,double margin=0){return p.x>-550-margin&&p.x<2340+margin&&p.y>-620-margin&&p.y<1640+margin;}
inline void airSky(Ctx c,const Lens& l){
 double h=l.h;
 CGFloat tint[]={.094,.231,.380,1., .542,.612,.638,1., .977,.86,.628,1.},stops[]={0,.529,1};
 CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();CGGradientRef gradient=CGGradientCreateWithColorComponents(rgb,tint,stops,3);
 CGContextDrawLinearGradient(c,gradient,CGPointMake(0,h-758),CGPointMake(0,h-29),kCGGradientDrawsBeforeStartLocation|kCGGradientDrawsAfterEndLocation);CGGradientRelease(gradient);CGColorSpaceRelease(rgb);
 double x=l.sun,y=h-177+26*pulse(l.t,3.65,1.12),r=l.sundisc;
 push(c);
 CGContextAddEllipseInRect(c,CGRectMake(x-r,y-r,2*r,2*r));CGContextClip(c);
 wash(c,0xd6422a,0xffbb66,y-r,y+r*.8);
 Dice q(9207);for(int i=0;i<110;i++){
  fill(c,i%5==0?0xf2b25d:0xffdc92,q(.06,.15));
  linecut(c,x+q(-1.2,.88)*r,y+q(-1,1)*r,q(.09,1.84)*r,q(.48,2.76),q(-1.33,.58),q(-1.,1.));solid(c);
 }
 pop(c);
 double dx=-1167*l.yaw-18.4*l.t;
 cloud(c,{-390+dx,h-478},1291,38,.002,-3,0xfff0cf,.47,636);
 cloud(c,{-102+dx,h-431},748,11,.002,-1,0xfff0cf,.37,138);
 cloud(c,{941+dx,h-322},1474,45,-.017,-2,0xf8e7cb,.66,724);
 cloud(c,{1170+dx,h-262},524,11,-.012,-2,0xffeecb,.63,62);
 cloud(c,{-817+dx,h-205},1695,48,-.004,-2,0xffe4b3,.64,441);
 cloud(c,{428+dx,h-176},738,19,-.011,-2,0xffdfa2,.5,284);
 cloud(c,{700+dx,h-116},1790,24,-.011,-1,0xffe5b5,.57,291);
 // Two long alpine walls leave a breach for the river.
 push(c);shift(c,-l.yaw*1177.-l.x*.048,h);
 range(c,{{-1690,-196},{-430,-71},{-76,-119},{63,-148},{121,-177},{195,-135},{268,-105},{317,-111},{455,-53},{529,-61},{673,-28},{895,-9},{1032,-55},{1062,-54},{1115,-79},{1215,-72},{1285,-116},{1316,-111},{1467,-192},{1509,-171},{1538,-179},{1584,-141},{1712,-105},{1839,-135},{2029,-55},{2351,-198},{3370,-211}},
 .96,721,0x7d98a4,0xd4c9aa,0xffedc7,0xcaD4c7,95,363);
 cloud(c,{-390-l.t*9.,-44},1327,18,.006,-1.8,0xffe9bf,.73,184);
 cloud(c,{362-l.t*9.,-13},1470,26,-.004,-2,0xffeac1,.72,283);
 pop(c);
 push(c);shift(c,-l.yaw*1332.-l.x*.093,h+37);
 range(c,{{-1820,-174},{-840,-117},{-70,-146},{82,-115},{143,-127},{195,-146},{287,-260},{329,-281},{351,-271},{371,-281},{393,-243},{434,-217},{508,-143},{573,-114},{652,-64},{715,-69},{861,-13},{939,-1},{1089,-36},{1133,-21},{1215,-57},{1317,-63},{1382,-81},{1570,-44},{1718,-128},{1788,-151},{1853,-176},{1919,-178},{1993,-211},{2190,-112},{2353,-182},{2900,-117},{3447,-218}},
 .99,1722,0x3b6480,0xafbcbb,0xfbe9c9,0xc2d2cc,137,480);
 cloud(c,{-447-l.t*6,17},1648,31,.001,-2,0xffecca,.61,714);
 cloud(c,{1113-l.t*6,4},1370,41,-.013,-3,0xffebbc,.68,716);
 pop(c);
 push(c);shift(c,-l.yaw*1462.-l.x*.13,h+53);
 woodline(c,{{-1700,-49},{-1000,-25},{-200,-77},{-50,-16},{110,-24},{250,-12},{535,24},{695,44},{942,48},{1098,43},{1293,34},{1597,2},{1679,5},{1772,-22},{1838,-14},{2010,-30},{2484,-62},{3444,-35}},0x587e91,0xadc2bc,0xb0c3b9,8.6,225,530);
 pop(c);
}
struct Bend{double z,x,w;};
inline Bend river(double z){
 // Width is measured across the current, not across the printed page.
 static constexpr Bend p[]={{-5100,-240,218},{-1900,496,231},{-750,-17,257},{0,-517,249},{618,-838,198},{1280,-428,212},{1921,566,209},{2180,628,161},{2610,309,144},{3140,-599,157},{3610,-812,171},{4130,-452,151},{4960,833,153},{5570,1171,122},{6030,926,119},{6880,-641,104},{7640,-1078,129},{8755,-203,109},{9600,650,126},{11180,223,111},{12610,-1170,75},{15188,-88,69},{19000,912,54},{23400,111,49},{28000,-916,33}};
 int i=1;while(i<20&&z>p[i+1].z)i++;
 auto a=p[i-1],b=p[i],c=p[i+1],d=p[i+2];double q=lim((z-b.z)/(c.z-b.z));
 double rate=c.z-b.z,b1=(c.x-a.x)/(c.z-a.z),c1=(d.x-b.x)/(d.z-b.z);
 double x=b.x+q*(b1*rate+q*(3*(c.x-b.x)-rate*(2*b1+c1)+q*(2*(b.x-c.x)+rate*(b1+c1))));
 double slope=(b1*rate+q*(6*(c.x-b.x)-rate*(4*b1+2*c1)+q*(6*(b.x-c.x)+rate*(3*b1+3*c1))))/rate;
 double w=mix(b.w,c.w,H(q))*std::sqrt(1+.81*sq(slope));
 return {z,x,w};
}
inline void edge(Ctx c,const Lens& l,double factor,double y,double offset=0){
 bool first=true;
 auto vertex=[&](double z,int side){
  Bend b=river(z);double rough=wrinkle(z*.012,13)*.029+wrinkle(z*.052,313)*.014+wrinkle(z*.158,212)*.009;
  double x=b.x+b.w*(offset+side*(factor+rough));
  Pt p=l(x,y,z);if(first){M(c,p);first=false;}else L(c,p);
 };
 for(double z=180;z<16700;z+=z*.0045+7.)vertex(z,1);
 for(double z=16700;z>180;z-=z*.0045+7.)vertex(z,-1);
 close(c);
}
inline void field(Ctx c,const Lens& l){
 // From low to high, rows of paddy ridges turn into broken ivory glints.
 double top=l(-36,0,15325).y;
 push(c);clip(c,-3200,top,7800,4000);
 wash(c,0x8da9b3,0xe4e5d9,top,top+690);
 Dice r(7123);
 for(int i=0;i<1300;i++){
  Dice r(84253u+i*991u);
  double z=r(420,11040),x=r(-5100,5600),size=r(47,294);
  Pt q=l(x,0,z);if(!visible(q,150))continue;
  double sl=wrinkle(z*.00083,94);
  double off=wrinkle(x*.002,67)*size*.57;
  Pt a=l(x-size,0,z),b=l(x+size,0,z+off),d=l(x+size+sl*size,0,z+size*.43+off),e=l(x+sl*size-size,0,z+.43*size);
  double dep=lim(1.-z/15590.);
  fill(c,i%3?0xd3dcd2:0x789eab,r(.051,.26)*dep);
  M(c,a);Q(c,lerp(a,b,.63)+Pt{0,-1.42},b);Q(c,d,lerp(d,e,.29));Q(c,lerp(e,a,.43),a);solid(c);
  if(i%3==2){fill(c,i%6==5?0xfffbdf:0x447995,r(.32,.72)*dep);cut(c,a,e,r(.57,2.1));cut(c,a,b,r(.68,1.8));solid(c);}
 }
 pop(c);
 // The narrow key lines are printed under a second, less perfectly registered off-white block.
 fill(c,0x537d8d,.88);edge(c,l,1.162,-6);solid(c);
 fill(c,0xfdf0d8);edge(c,l,1.148,0);solid(c);
 fill(c,0x35637f);edge(c,l,1.045,0);solid(c);
 push(c);edge(c,l,1.,0);CGContextClip(c);wash(c,0x79a5b3,0x10365b,top,top+913);
 for(int j=0;j<1450;j++){
  Dice r(284253u+j*917u);
  double z=r(720,11346);auto b=river(z);
  double q=r(-.99,.99),x=b.x+q*b.w,fac=l.factor(x,0,z);
  Pt p=l(x,0,z);double t=r(0,7.15);if(!visible(p,82))continue;
  double k=.49+.3*std::sin(t+l.t*1.91),glow=sm(385,0,std::abs(l.sun-p.x));
  double w=fac*r(20,246);
  double len=w*(.83+.3*k);
  fill(c,j%4==2?0x123559:j%4==1?0xc7dcd8:glow>.42?0xffbe66:0x7ba4b0,r(.22,.77)*(.23+std::min(1.,fac)));
  linecut(c,p.x-len*.5,p.y+fac*sin(t+l.t),len,r(.57,3.64)*std::max(.47,fac),r(-1.3,1.3),r(-1.1,1.2));solid(c);
 }
 for(int i=0;i<390;i++){
  double y=r(top-3,1321),x=l.sun+r(-154,154);
  double k=.42+.57*sq(std::cos(x*.061+y*.17+l.t*.71)),w=r(7,211)*k;
  fill(c,i%3==2?0xffedb5:0xf1a050,k*.72);linecut(c,x-w*.4,y,w,r(1.24,4.67),-.19,.13);solid(c);
 }
 pop(c);
 for(int i=0;i<622;i++){
  Dice r(684253u+i*293u);
  double z=r(1200,9640);auto b=river(z);double k=i%2?1:-1;
  double x=b.x+k*b.w*r(.87,1.22);Pt p=l(x,0,z);double sc=l.factor(x,0,z);
  if(!visible(p))continue;
  fill(c,i%4==0?0x396775:0xfff5dd,r(.53,.97));
  linecut(c,p.x,p.y,r(9,109)*sc,r(1.34,6.3)*sc,r(-1.,1.),r(-.97,.97));solid(c);
 }
}
inline void island(Ctx c,const Lens&l,double z,double pos,double length,double width,int seed){
 Dice r(seed);Pt p[2][33];
 for(int j=0;j<=32;j++){auto b=river(z+length*(j/32.-.5));double v=std::sin(pi*j/32.);
  double d=width*std::pow(std::max(0.,v),.78)*r(.71,1.23);
  p[0][j]=l(b.x+b.w*pos+d,0,b.z);p[1][j]=l(b.x+b.w*pos-d,0,b.z);
 }
 fill(c,0x527c88);M(c,p[0][0]);for(auto q:p[0])L(c,q+Pt{2,1});for(int j=32;j>=0;--j)L(c,p[1][j]+Pt{0,2});solid(c);
 fill(c,0xf9edd3);M(c,p[0][0]);for(auto q:p[0])L(c,q);for(int j=32;j>=0;--j)L(c,p[1][j]);solid(c);
}
inline void copse(Ctx c,const Lens&l,double x,double z,double reach,double radius,int count,int seed){
 Dice r(seed);
 for(int j=0;j<count;j++){
  double X=x+r(-reach,reach),Z=z+r(-radius,radius);auto b=river(Z);
  double h=r(5,39),fr=r(.31,1.03),a=r(.41,.77);
  if(std::abs(X-b.x)<b.w*1.1)continue;
  Pt p=l(X,0,Z);if(!visible(p,35))continue;
  double sc=l.factor(X,0,Z);h*=sc;
  fill(c,0x4f778f,.32);cut(c,p,p+Pt{h*.86,h*.41},std::max(.61,h*.15),.1);solid(c);
  fill(c,blend(0x143957,0x668b9b,fr*.47),a);
  firshape(c,p.x,p.y,h,h*.225,.041*h,fr*21);solid(c);
  if(h>=5){fill(c,0xe7ece0,.81);cut(c,{p.x-h*.12,p.y-h*.27},{p.x,p.y-h},h*.084);solid(c);}
 }
}
inline void hamlet(Ctx c,const Lens&l,double z,int side,double offset,double span,int count,int seed){
 Dice r(seed);
 for(int i=0;i<count;i++){
  double k=1.-(double)i/count;
  double Z=z+(k-.5)*span;auto b=river(Z);
  double X=b.x+(offset+1.17*b.w+r(-36,98))*side;
  double w=r(21,50)*l.factor(X,0,Z);
  Pt p=l(X,0,Z);if(!visible(p,120))continue;
  fill(c,0x7697a2,.62);M(c,p.x-w*.48,p.y);L(c,p.x+w*.42,p.y);
  L(c,p.x+w*.87,p.y+w*.18);L(c,p.x+w*.01,p.y+w*.23);solid(c);
  gable(c,p.x,p.y,w,0x24415a,0xfdf0d5);
  if(i%5==2){
   double u=l.t*.71+i;fill(c,0xfff5dc,.61);
   blade(c,p-Pt{-.13*w,.4*w},p+Pt{(.33+.11*cos(u))*w,-1.14*w},p+Pt{(1.12+.17*sin(u))*w,-1.42*w},.061*w,.19);solid(c);
  }
 }
}
inline void bridgeAcross(Ctx c,const Lens&l,double z,int arches){
 auto b=river(z);
 double x0=b.x-b.w*1.22,x1=b.x+b.w*1.187;
 auto rail=[&](double t,double dy,double dz=0.){
  double u=t*arches;double y=dy+6.+20*std::sin(pi*t)+6*sq(std::sin(u*pi));
  return l(mix(x0,x1,t),y,z+dz);
 };
 // Wooden piles stand in the stream below a snow-covered humpback bridge.
 for(int j=1;j<arches*6;j++){
  double t=(double)j/(6*arches);
  auto p=rail(t,-1.,0);Pt foot=l(mix(x0,x1,t),0,z);
  pen(c,0x253648,1.85);hair(c,p,foot);hair(c,p+Pt{3,.2},foot+Pt{3.,.3});line(c);
  fill(c,0xf7e7c9);linecut(c,foot.x-6,foot.y+.2,13,1.27);solid(c);
  if(j%2==1){pen(c,0x2d4354,.98);hair(c,p,l(mix(x0,x1,t+1./(6*arches)),0,z));line(c);}
 }
 pen(c,0x202e3b,5.6);M(c,rail(0,0));for(int j=1;j<=96;j++)L(c,rail(j/96.,0));line(c);
 pen(c,0xf4ecd2,3.21);M(c,rail(0,2.3));for(int j=1;j<=96;j++)L(c,rail(j/96.,2.3));line(c);
 pen(c,0x804322,1.87);M(c,rail(0,8));for(int j=1;j<=96;j++)L(c,rail(j/96.,8));line(c);
 pen(c,0x392e26,1.4);for(int i=0;i<39;i++){double t=i/38.;hair(c,rail(t,0),rail(t,10));}line(c);
 for(int i=0;i<3;++i){
  double k=i==1?.617:.332+i*.014;
  Pt p=rail(k+l.t*.002,2);fill(c,i==0?0xb53526:0x213444);M(c,p.x-2.4,p.y);L(c,p.x,p.y-6);L(c,p.x+2.6,p.y);solid(c);
  fill(c,0x452f26);dot(c,p.x,p.y-6.2,1.12,1.37);
  if(i==1){fill(c,0xb74a2e);drift(c,p.x-5,p.y-7,11,4);solid(c);}
 }
}
inline void basin(Ctx c,const Lens&l){
 field(c,l);
 island(c,l,1830,.33,380,38,337);island(c,l,2740,-.46,360,53,726);island(c,l,4174,.15,610,62,1071);island(c,l,5310,.45,540,47,641);
 Dice r(187);
 for(int j=0;j<142;j++){
  double z=r(1350,9570),side=(j%2?1.:-1.);auto b=river(z);
  double x=b.x+(b.w*r(1.32,1.69)+r(0,1170))*side;
  copse(c,l,x,z,r(80,280),r(12,89),r.range(39)+18,826+j*58);
 }
 hamlet(c,l,6202,1,93,510,19,774);
 hamlet(c,l,4962,-1,83,709,41,186);
 hamlet(c,l,3512,1,104,449,21,811);
 hamlet(c,l,2504,1,162,374,13,6941);
 hamlet(c,l,2183,-1,159,480,18,1784);
 hamlet(c,l,1341,1,131,409,23,4812);
 bridgeAcross(c,l,3461,3);bridgeAcross(c,l,2189,2);
}
} // valley
