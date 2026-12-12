#pragma once
#include "camera.hpp"
namespace plate {
// Track coordinates are metres right, away and up. The tape crosses the body;
// the release impulse and wind then carry it on its own, with finite length.
struct StrandPt{
 double x=0,d=0,h=0;
 StrandPt operator+(StrandPt p)const{return {x+p.x,d+p.d,h+p.h};}
 StrandPt operator-(StrandPt p)const{return {x-p.x,d-p.d,h-p.h};}
 StrandPt operator*(double z)const{return {x*z,d*z,h*z};}
 double mag()const{return sqrt(x*x+d*d+h*h);}
};
inline double paintMark(bool winner){
 auto winning=actor::sample(winner?"full":"finish",winner?1.40:148./24.);
 return winning.x+winning.front;
}
struct FinishTape{
 static constexpr int N=46;
 std::array<StrandPt,N+1> p,v;
 double sign=1,len=0,hook=0,chest=0,x0=0;
 int id=0;
 FinishTape(int side,double now):sign(side?1.:-1.),id(side){
  x0=paintMark(true);hook=side?.202:.144;chest=side?.385:.484;
  double elapsed=max(0.,now-1.40),seed=min(1.4,now);
  for(int i=0;i<=N;i++){
   double f=i/double(N);
   p[i]={x0+.028*sin(2*PI*f)*cos(5*seed+id),3.87*(1.-f)*sign,1.238-.088*sin(PI*f)+.026*sin(PI*f)*sin(13*f+6.33*seed)};
   v[i]={0.,0.,0.};
   if(i>0)len+=(p[i]-p[i-1]).mag();
  }
  len=len/N*1.007;
  if(elapsed<=0.)return;
  constexpr double dt=1./144.;
  for(int step=0;step<ceil(elapsed/dt-1e-9);step++){
   double a=min((step+1)*dt,elapsed),delta=a-step*dt;
   if(delta<.0000001)continue;
   bool fixed=a<hook,on=a<chest;
   auto old=p;
   auto arm=actor::sample("full",1.4+a);
   for(int j=0;j<=N;j++){
    double f=j/double(N),phase=PI*f+id*1.598;
    StrandPt vel=v[j];
    double lift=E(.02,.19,a)*(1-E(.47,1.28,a));
    double breeze=1.83+.6*sin(3.31*a+f*4.35+id);
    double drag=(.11+.029*min(vel.mag(),15.))*5.;
    StrandPt force={(breeze-vel.x)*drag+lift*(1.65+sin(11*a-phase*2.1)),
      -vel.d*drag+sign*(.31+lift*4.65*sin(5.6*a+phase*2.98)),
      -5.8-vel.h*drag+lift*(4.22+3.36*sin(12.9*a-phase*3.33))};
    if(a-delta<hook&&a>=hook){
     double power=pow(1.-f,1.29);
     vel=vel+StrandPt{1.35,-sign*(.61+.8*id),2.89+id*1.48}*power;
    }
    if(a-delta<chest&&a>=chest){
     double power=pow(f,2.3);
     vel=vel+StrandPt{.73,sign*1.42,1.69+(1-id)*1.18}*power;
    }
    if(p[j].h<.025&&vel.h<0)vel=vel*.24;
    p[j]=p[j]+vel*delta+force*(delta*delta);
   }
   if(fixed)p[0]={x0,sign*3.87,1.238};
   if(on){
    double release=E(.03,chest,a);
    p[N]={arm.x+arm.front+.006-.12*release,sign*(.097*release),
     1.238+.045*sin(a*19.)-.042*release+.119*id*release};
   }
   for(int iteration=0;iteration<21;iteration++){
    for(int k=0;k<N;k++){
     int j=(iteration&1)?N-1-k:k;
     StrandPt d=p[j+1]-p[j];
     double l=max(.0000001,d.mag());
     double pin0=(fixed&&j==0)?0.:1.,pin1=(on&&j==N-1)?0.:1.;
     auto off=d*((l-len)/l/(pin0+pin1));
     p[j]=p[j]+off*pin0;p[j+1]=p[j+1]-off*pin1;
    }
    if(iteration%3==0)for(int i=1;i<N;i++){
      auto d=(p[i-1]+p[i+1])* .5-p[i];
      p[i]=p[i]+d*.21;
    }
    for(auto &point:p)if(point.h<.012)point.h=.012;
   }
   for(int j=0;j<=N;j++){
    auto vel=(p[j]-old[j])*(1./delta);
    v[j]=vel*(min(1.,8.4/max(.0001,vel.mag())));
    if(p[j].h<=.015)v[j]=v[j]*.70;
   }
  }
 }
 void draw(const Lens&L,bool shade)const{
  std::array<V,N+1> q,l,r;
  for(int i=0;i<=N;i++){
   auto a=p[i];
   q[i]=shade?L.world(a.x-.88*a.h,a.d+.68*a.h):L.world(a.x,a.d,a.h);
  }
  for(int i=0;i<=N;i++){
   double f=i/double(N);
   V tangent=(q[min(N,i+1)]-q[max(0,i-1)]).norm();
   double wave=E(1.4,1.75,sec);
   double roll=cos((1.72+wave*7.1)*f+id*.67+sec*(.96+wave*5.6));
   double w=(.053+.019*(1-id))*(.91+.13*roll*roll-wave*.73*(1-abs(roll)));
   w*=L.m/(1+p[i].d/L.vanish);
   if(shade)w*=.44;
   l[i]=q[i]+tangent.perp()*w;r[i]=q[i]-tangent.perp()*w;
  }
  for(int i=1;i<=N;i++){
   double x=i/(double)N;
   Ink K=cos(10*x+sec*7+id*.124)<-.4&&sec>1.67?0xffca6a:paper;
   if(shade)K=0x94223c;
   poly({l[i-1],l[i],r[i],r[i-1]},K,shade?.83:1.);
   seg(q[i-1],q[i],max(.44,((l[i]-r[i]).len())*.64),K,shade?.34:1.);
   if(!shade)seg(l[i-1],l[i],max(.42,L.m*.0093),0xffaa3e,.88);
  }
 }
};
inline void partyStreamers(const Lens& L){
 constexpr int n=11;
 for(int i=0;i<n;i++){
  int id=813+i*43;
  double age=sec-.74-.92*u(id,6);
  if(age<=0||age>3.29)continue;
  Ink c=pick({paper,corn,red,paper,0xffbc35,0xea3058},id);
  double x=paintMark(true)-4.9+i*1.41,d=7.21+u(id,5);
  double speed=6.2+u(id,8)*4.7,drift=1.8+u(id,2)*1.91;
  vector<V> v;
  for(int j=0;j<49;j++){
   double f=j/48.,t=age-(.24+.35*u(id,7))*f;
   if(t<0)continue;
   double h=1.61+speed*t-4.93*t*t+.28*sin(15*t+4.71*f+id);
   if(h<.05)continue;
   V point=L.world(x+drift*t+.29*sin(9.73*t+13*f+i),d-1.57*t+.35*sin(5.5*f),h);
   v.push_back(point);
  }
  if(v.size()>=2){
   line(v,max(.52,L.m*(.025+.028*u(id,92))),c,.84);
   V p=v[0];disc(p,max(.77,L.m*.036),paper);
  }
 }
}
}
