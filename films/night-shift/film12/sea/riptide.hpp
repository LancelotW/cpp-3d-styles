#pragma once
#include "spindrift.hpp"
namespace tide {
// Cross-seas break on the outcrops below the cliff. These crests are on
// another plane from the long rails under the dog, and run the other way.
struct Roller{
 double x,y,span,height,instant,speed;
 int side,seed;
 double profile(double a,double t)const{
  double u=(a-2.43*t);
  double wave=.027*cos(4.71*u+1.81*t)+.042*sin(2.84*u+4.36*t)+.012*sin(u*17.1+t*31.);
  double front=bump(.046,.96,a);
  double back=bump(-1.81,1.46,a);
  return .049*std::cos(a*1.63-t+.37*seed)+(.33*back+.893*front+.142*bump(1.12,.341,a))*-.94+wave;
 }
 void breakAt(const Lens&v,bool distant=false)const{
  double age=v.t-instant;
  double rate=age*speed;
  double pulse=rise(-1.116,-.19,.03,1.13,rate);
  if(pulse<.001)return;
  P p=v.map({x+age*1.023*side,y});
  double h=height*(.82+.21*(1.-age));
  double upper=p.y-h*pulse*v.g;
  if(upper>1525||p.x+span*v.g*4.< -250.||p.x-span*v.g*4.>2320.)return;
  v.begin();
  move(x+age*1.023*side,y);
  scale(span*side,h*pulse);
  double t=v.t+.23*seed;
  auto rim=[&](double u){return P{u,profile(u,t)};};
  auto edge=[&](double u){P a=rim(u);return a+P{0.,.052+.023*sin(11.7*u-5.74*t)};};
  auto within=[&](double u,double d){
   double f=u-d*(.37+.48*std::exp(-u*u*.64));
   double k=d*(1.+.1*sin(2.71*u-2*t)-.34*bump(.84,.353,u));
   return P{f,profile(u,t)*(1.-.54*d)+k*.51};
  };
  auto front=[&]{
   follow(rim,230,-3.61,3.91);L(3.91,2.791);L(-3.61,2.791);close();
  };
  C dark=distant?0x285d79:0x143f72;
  C lapis=distant?0x318c9e:0x24739a;
  save();front();clip();wash(-1.06,.23,0x5fb5b5,dark);
  for(int j=0;j<13;j++){
   double d=j*.097;
   auto a=[&](double u){return within(u,d);};auto b=[&](double u){return within(u,d+.061);};
   C k=j%4==0?0x7bc0bd:j%4==1?lapis:j%4==2?dark:0x3f9caa;
   follow(a,141,-4.,4.31);follow(b,141,4.31,-4.,false);fill(k,.84);
   follow(b,149,-4.,4.31);stroke(j%3==0?0xb7d8c8:dark,.006,.91);
  }
  Rand r(seed*133);
  for(int i=0;i<157;i++){
   double t0=fra(r.next()+v.t*.175)*7.2-3.72;
   double x0=r(.19,.72),d=sq(r.next())*1.53;
   auto f=[&](double u){return within(t0+x0*u,d);};
   knife(f,16,r(.002,.009),i%4?r.pick({0x0b4166,0x5ca9ab,0xd0e2cf}):foam,r(.5,.92));
  }
  restore();
  follow(rim,186,-3.61,3.91);stroke(dark,.038);
  follow(rim,203,-3.61,3.91);follow(edge,203,3.91,-3.61,false);fill(0xd6ead7);
  follow([&](double u){return within(u,.018);},223,-3.61,3.91);stroke(foam,.041);
  // A fringe of hanging foam peels off the unsheltered edge.
  for(int j=0;j<63;j++){
   Rand r(seed*16+j*714);
   double a=r(-2.84,2.24)+.116*sin(2.141*t+j);
   P p=rim(a);double mag=(.086+.196*bump(-.06,.74,a))*(.97+.36*sin(3.18*t+j));
   double ang=std::atan2(profile(a+.01,t)-profile(a-.01,t),.02);
   double open=r(.11,.58);
   digit(p,ang-r(.17,.761),mag,.122,r(.13,.47),open,1841+131*j,t,r.i(4),foam,.97);
   for(int k=0;k<5;k++){
    double u=fra(t*r(.73,1.83)+r.next()),op=rise(0,.09,.86,1.,u);
    double z=mag*r(.83,2.51);
    P f=p+P{z*u,-z*4.*u*(1.-u)*r(.19,.63)};
    double radius=r(.003,.016)*op;
    drop(f,std::atan2(2*u-1.,.553),radius*r(1.,3.26),radius,foam,dark,op*.96);
   }
  }
  restore();
 }
};
inline void crossSea(const Lens&v){
 double t=v.t;
 if(t>=1.156&&t<3.53){
  Roller{30.61,11.715,3.68,3.453,2.193,1.22,-1,7527}.breakAt(v,true);
  Roller{16.62,11.367,3.79,4.611,2.103,1.26,1,2781}.breakAt(v);
 }
 if(t>=6.322&&t<9.28){
  Roller{87.67,10.82,4.181,3.41,8.216,1.004,-1,72819}.breakAt(v,true);
  Roller{74.06,10.793,3.63,1.48,8.281,1.14,1,17381}.breakAt(v);
 }
}
inline void shatter(const Lens&v){
 double t=v.t;if(t<7.612||t>8.97)return;
 auto w=Breaker(2,t);v.begin();
 double phase=smooth(7.612,8.39,t);
 if(phase>.01){
  // Long ravelled sheets on the falling lip, spilling into a second,
  // low advancing roller. Droplets part company with the tearing edge.
  for(int pass=1;pass<=3;pass++)for(int i=0;i<11;i++){
   Rand r(9117+i*987);
   P p=w.edge(3.67+.117*i);double ang=1.19+.25*phase+r(-.29,.26);
   double span=phase*r(1.49,4.44);
   double fall=r(.091,.46);
   double height=water(p.x,t);
   span=min(span,abs(height-p.y)+.2);
   digit(p,ang,span,.089+.023*sin(6.31*t+i),.14,fall,1711+i*36,t,r.i(6),i%4?foam:0xd5e6d4,1.,pass);
   if(pass!=3)continue;
   for(int j=0;j<16;j++){
    double delay=r(.07,.93);
    double u=fra(1.32*t+delay);
    double vis=rise(.02,.137,.67,1.,u);
    P q=p+polar(ang+r(-.58,.63),span*(.21+u)*r(.43,.98));
    double rad=r(.014,.081)*phase*vis;
    drop(q,ang,r(1.,3.93)*rad,rad,foam,ink,vis*(1.-smooth(height-.16,height,q.y)));
   }
  }
 }
 restore();
}
} // tide
