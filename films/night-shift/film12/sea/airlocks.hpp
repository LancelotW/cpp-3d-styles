#pragma once
#include "well.hpp"
namespace tide {
// Air held in the folds of the coat is released a little at a time. The
// start of each trail is evaluated at the actual time of the paddle stroke,
// so that it is left behind in the animal's wake as he changes speed.
inline void airUnder(const Lens&v,bool front){
 if(v.t<pearl)return;
 double t=v.t;
 int q0=int(std::floor(max(sink-.056,t-1.388)*48.)),q1=int(std::floor(t*48.));
 for(int q=q0;q<=q1;q++){
  double birth=q/48.;
  if(birth<sink-.056)continue;
  Rand dice(q*6891+3084);
  if(front!=(q%5==2||q%7==1))continue;
  Lens f(birth);auto p=actor(f);
  int part=dice.i(22);
  P origin;
  if(part<4)origin=p.paw[part];
  else if(part==4)origin=p.shoulder;
  else if(part==5)origin=p.hip;
  else if(part<=7)origin=p.ear[part-6];
  else if(part==8)origin=p.collar;
  else if(part<=12)origin=p.tailTip;
  else if(part<=19)origin=p.nose;
  else origin=mix(p.hip,p.shoulder,dice.next())+P{0.,dice(-.24,.27)*f.g};
  P a=f.inv(origin);
  if(a.y<water(a.x,birth)-.49)continue;
  double age=t-birth;
  double burst=1.-smooth(sink-.01,sink+.67,birth);
  bool snort=part>=13&&part<=19;
  int n=snort?6:part<4?4:3;
  n+=int(burst*7.61);
  for(int i=0;i<n;i++){
   double delay=dice(.0,.035),dt=age-delay;
   double life=dice(.43,1.38),size=dice(.0037,.0183)*(i==0?1.81:.74)*(snort?1.19:1.);
   double vx=dice(-.39,.57),rise=dice(.38,2.07);
   double wx=dice(-.17,.21),wy=dice(-.16,.19);
   double phase=dice(0,tau);
   if(dt<0.||dt>life)continue;
   double spin=dt*7.8+phase;
   double inertial=1.-std::exp(-6.*dt);
   double eye=snort?.82:1.;
   double puff=(.057+.63*inertial)*eye;
   P position=a+P{puff*wx+inertial*(.234+.22*burst)+vx*dt+.053*dt*sin(spin),puff*wy+inertial*(1.16*burst)-rise*dt*(.53+dt*.52)};
   if(position.y<water(position.x,t)-.04)continue;
   P xy=v.map(position);
   if(xy.x< -31||xy.x>1951||xy.y< -31||xy.y>1111)continue;
   double x=dt/life;
   double bright=tide::rise(0,.069,.714,1.,x)*(.87+.13*sin(spin*.91));
   double r=v.g*size*(.63+.91*x)*bright;
   sparkle(xy,r,.24*cos(spin),bright*(i? .87:.988),i<2);
   if(i==1&&r>1.8){
    auto point=xy+P{.53*r,1.74*r};
    sparkle(point,r*.641,.4*cos(spin),bright);
   }
  }
 }
 // The little cap of air slipping off the polished ball hangs in a finer
 // wake than the two converging white-water ribbons from the shoulders.
 if(front)return;
 for(int q=max(int(pearl*59),int((t-.91)*59));q<=int(min(t,10.34)*59);q++){
  double birth=q/59.,age=t-birth;
  if(birth<pearl)continue;
  P p=ballPath(birth);
  double strength=.87*(1.-smooth(8.73,10.34,birth));
  Rand r(9403+q*317);
  int n=3+int(strength*7);
  for(int i=0;i<n;i++){
   double size=r(.003,.021)*(i==0?1.79:.84);
   P d=polar(r(0,tau),R*r(.71,1.2));
   P launch=p+d+P{r(-.56,.78)*age+r(.143,.419)*(1.-exp(-age*4.57)),r(-.69,.47)*age+age*(.72-1.94*age)};
   double pulse=rise(0,.048,.64,.91,age);
   double contrast=r(.73,1);
   if(launch.y<water(launch.x,t))continue;
   sparkle(v.map(launch),size*v.g*(.81+age*.91)*pulse,-.3+sin(8*t+i)*.16,pulse*strength*contrast,true);
  }
 }
}
inline void boiling(const Lens&v){
 // Turbulence left behind by the dive, seen from below.
 double age=v.t-sink;
 if(age<-.018||age>1.53)return;
 double at0=runX(sink)+.97;
 for(int j=0;j<9;j++){
  Rand r(71+347*j);
  double h=r(1.761,4.177),wid=r(-1.51,1.476);
  double height=h*(1-std::exp(-max(0.,age)*6.92));
  int n=r.i(4)+7;
  for(int i=0;i<n;i++){
   Rand r(49+38177*j+1883*i);
   double u=r(.0,1.);
   double x=at0+(wid+4.16*u)*age/(age+.31)+.33*sin(u*4.12+age*3.45+j);
   double y=9.711+u*height+r(-.46,.51)-.97*age*age;
   double spread_x=r(-.16,.21);
   double seed=r(.022,.117);
   P p=v.map({x,y});
   if(p.x< -400||p.x>2300||p.y< -218||p.y>1370)continue;
   double gain=rise(0,.12,.57,1.38,age)*(.791-.53*u);
   if(gain>.01){
    at(p,-.426,v.g);
    P a={0.,-.183},b={spread_x,.716-u*.37};
    sweep(a,{-.06,.18},{spread_x,.12},b,seed*2.4,0xa0dfcb,gain*.74);
    nick(a,b,seed,pearlLight,.72*gain,.071);
    restore();
   }
   for(int k=0;k<7;k++){
    P mark=p+P{r(-.25,.32),r(-.33,.41)}*v.g;
    sparkle(mark,r(.004,.054)*v.g,r(-.53,.34),.266*rise(-.017,.061,.91,1.43,age)+gain,true);
   }
  }
 }
}
inline void moonlit(const Lens&v,const Pose&p){
 if(v.t<sink-.156)return;
 // The cold register on the side of the dog that meets the water. Thin
 // strips of light move across solid anatomy and the dark travelling coat.
 save();basin(v,1.4);
 auto plates=dog::plates(p,dog::Style::Block);
 CGContextBeginPath(plate);
 for(auto& z:plates){
  auto& pts=z.points;
  if(z.detail||pts.size()<3)continue;
  double winding=0.;
  for(size_t i=0,j=pts.size()-1;i<pts.size();j=i++)winding+=pts[j].x*pts[i].y-pts[i].x*pts[j].y;
  M(pts[0]);
  for(size_t i=1;i<pts.size();i++)L(pts[winding<0?pts.size()-i:i]);
  close();
 }
 clip();
 wash({v.x-208.,v.y-562.},{v.x-341.,v.y+78.},0x23a2a2,0x146577,.24,.051);
 double t=v.t;
 double mv=(v.follow.x-78.)*41.;
 for(int j=0;j<21;j++){
  Rand r(j*7287);
  double x0=-164.+j*198.6-mv;
  if(x0< -530||x0>2392)continue;
  double a=41.1*sin(t*2.81-j*.57),b=r(24.,69.1);
  double y=r(-210.,160.);
  auto g=[&](double u){
   return P{x0+171.-u*692.+a+sin(21.15*u-.32*t+j*.76)*71.2,1366.*u-159.+y};
  };
  double level=r(.12,.33)*(.813+.187*sin(t*4.12-j*2.37));
  knife(g,71,b,0x8fd9bc,level*.89);
  knife([&](double u){return g(u)+P{.31*b,0.};},71,2.71,0xcef2c6,level*1.52);
  if(j%3==2){
   knife([&](double u){return g(u)+P{.761*b,12.};},71,9.71,0x4dc2ba,level*1.11);
  }
 }
 restore();
}
} // tide
