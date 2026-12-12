#pragma once
#include "shallows.hpp"
namespace tide {
// Things which the last wave left behind. Each has a shallow meniscus,
// independent of its reflection, and a bright edge on the seaward side.
inline void tender(P p,double span,double h,double t,unsigned seed){
 Rand q(seed);
 oval(p+P{.037*span,.02*h},span*.82,.11*h,0x644b43,.49);
 nick(p-P{1.51*span,.016*h},p+P{1.96*span,.013*h},.291*h,0xa06945,.36,.11*h);
 for(int j=0;j<9;j++){
  double d=q(.53,.93)*span;
  double x=q(-1.23,1.17)*span+.11*d*cos(t*2.31+seed+j);
  double y=q(-.132,.311)*h+.076*h*sin(t*3.33+j*1.16);
  C c=j%3==1?0xffecb2:j%3==2?0x705d4d:0x8c8063;
  nick(p+P{x-d,y},p+P{x+d*.76,y-.014*h},q(.022,.087)*h,c,q(.44,.86),q(-.077,.109)*h);
 }
}
inline void flint(P p,double span,double h,double t,int seed){
 Rand r(seed);C c=r.pick({0x5e6d62,0x4d6162,0x6c624c,0x777267,0x455865,0x9c704d,0x786a50});
 tender(p,span,h,t,seed*41);
 at(p);scale(span,h);
 double a=r(-.55,.31);
 auto path=[&]{
  M(-1.,-.05);Q(-.829,-.831,a,-.87);Q(.471,-.971,.784,-.54);
  Q(1.,-.32,.941,-.037);Q(.76,.121,.21,.098);Q(-1.07,.13,-1.,-.05);close();
 };
 path();stroke(0x26354a,.119,.79);path();fill(c);
 M(-.916,-.167);Q(-.816,-.723,a,-.87);Q(.41,-.91,.72,-.521);
 Q(.43,-.72,.18,-.484);Q(-.52,-.464,-.916,-.167);fill(0x98a191,.81);
 nick({-.69,-.573},{.41,-.736},.13,0xfce2a8,.89,-.287);
 nick({-.054,-.18},{.91,-.21},.117,0x3d4751,.86,.156);
 nick({-.91,.092},{1.,.086},.052,paper,.94,.077);
 restore();
}
inline void cockle(P p,double span,double t,int seed,bool left){
 double h=span*.521;
 tender(p,span,h,t,seed*149);
 at(p);scale(span*(left?-1.:1.),h);
 Rand r(seed);
 // Two serrated lips of a little open shell, a violet hinge between.
 M(-1.043,.029);B(-.214,.168,.093,.39,.846,.086);
 Q(1.07,.008,.851,-.094);Q(.6,-.189,-1.043,.029);fill(0x756256,.61);
 M(-.74,.074);Q(-.21,.231,.81,.113);Q(.471,.256,-.74,.074);fill(0xf3ca8b,.86);
 P hinge={-.701,-.174};
 auto corrugate=[](double v){return .061*sin(v*57.81)+.023*cos(v*112.18);};
 auto lip=[&](double u){
  double a=mix(-2.16,.174,u),k=corrugate(u);
  return P{-.116+(1.05+k)*cos(a),.025+(.88+k)*sin(a)-.073*u};
 };
 auto outline=[&]{
  M(-1.02,.02);Q(-1.173,-.14,-.868,-.307);Q(-.91,-.577,lip(0.).x,lip(0.).y);
  follow(lip,66,0.,1.,false);
  B(.711,.18,.161,.091,-.42,.076);Q(-.78,.011,-1.02,.02);close();
 };
 outline();stroke(0x413c43,.087);
 outline();fill(0xf6d098);
 save();outline();clip();
 for(int j=0;j<12;j++){
  double u0=j/11.;
  P a=lip(u0);
  P b=mix(a,hinge,.524)+P{.081,-.187};
  C col=j<3?0x966450:0xad7b54;
  sweep(hinge,b,b,a,r(.061,.154),col,.96);
  sweep(hinge,b+P{.026,.024},b+P{.017,.023},lip(min(1.,u0+.032)),.061,paper,.91);
 }
 for(int j=1;j<6;j++){
  double w=.28+.13*j;
  auto ridge=[&](double u){
   P a=lip(u),b=mix(hinge,a,.533)+P{.14,-.231};
   return bez(hinge,b,b,a,w);
  };
  knife(ridge,47,.024,j%2?0xc0704d:0xffe7aa,.79);
 }
 M(-1.042,.013);Q(-.61,-.312,-.146,-.014);Q(.61,-.107,.957,.171);
 L(-.542,.324);close();fill(0x634554,.94);
 restore();
 knife(lip,64,.041,0xffebc4,.96);
 M(-1.236,.081);Q(-.594,-.031,.084,.091);Q(.361,.22,.714,.143);
 Q(.023,.334,-.293,.169);L(-1.236,.081);fill(0xffebb5,.82);
 nick({-.64,.186},{1.21,.119},.031,0x593d40,.641,.124);
 restore();
}
inline void wrack(P root,double span,double t,int seed,int face=1){
 // The stipe rests on the flat. The ends are still free to move in the
 // skin of water. Air bladders hang off the two sides on amber stems.
 tender(root+P{face*span*.414,.012},span*.648,span*.087,t,seed+271);
 at(root);scale(span*face,span);
 double phi=.112*seed+3.119*t;
 auto stem=[&](double u){
  double dx=.017*sin(8.67*u+phi)*u;
  return P{u+dx,.042*sin(8.53*u)+.023*cos(16.11*u)+u*.014*sin(4.141*u-phi)};
 };
 knife(stem,35,.014,0x374947,.99);
 knife([&](double u){return stem(u)-P{0.,.0041};},37,.004,0xdec372,.93);
 for(int j=0;j<11;j++){
  Rand r(seed*57+j*971);
  double u=(j+r(.21,.83))/12.4,phase=phi+.91*j;
  P a=stem(u);
  double side=j%2?-1:1,dx=r(.126,.437),dy=r(.017,.124)*side;
  double width=r(.011,.038),c0=r(.011,.061)*side;
  P b=a+P{dx*.49,c0+dy*.54};
  P c=a+P{dx*.73,dy*1.47-.023*sin(phase)};
  P d=a+P{dx+.015*sin(phase),dy+.011*cos(phase-2.17)};
  C hue=j%3==0?0x425844:j%3==1?0x587055:0x716539;
  auto f=[&](double s){return bez(a,b,c,d,s)+P{0.,.006*sin(s*17.61+phase)*s};};
  auto upper=[&](double s){return f(s)-P{.0,width*(.59+.31*sin(17.3*s+phase))*(sin(s*pi))};};
  auto lower=[&](double s){return f(s)+P{.0,width*(.62+.26*sin(16.3*s+phase))*(sin(s*pi))};};
  knife([&](double s){return lower(s)+P{.0,.019};},17,width*1.926,0x624e39,.47);
  follow(upper,23);follow(lower,23,1.,0.,false);close();stroke(0x324346,.007,.92);
  follow(upper,23);follow(lower,23,1.,0.,false);close();fill(hue,.98);
  knife(upper,21,.0037,0xc9c18b,.95);
  knife(f,19,.0041,0x9a9f6e,.86);
  if(j%3!=0){
   P q=f(.421)+P{.0,.037*side};
   ray(f(.27),q,.006,0x735e3e,.89);
   oval(q,.022,.013,0x424637,.93);
   oval(q+P{.001,-.004},.018,.011,0x967745,.94);
   oval(q+P{.0,-.009},.011,.004,0xfdd688,.88);
  }
 }
 restore();
}
inline void windfall(const Lens&v){
 double t=v.t;
 v.begin();
 auto plane=[&](double x,double y){
  double o=v.follow.x+(960.-v.x)/v.g;
  return P{o+(x-o)*(1.+.083*y),y};
 };
 struct Drift{double x,y,s;int seed,face;};
 for(Drift d:std::initializer_list<Drift>{{-17.314,1.98,1.092,937,1},{-5.247,.551,.442,104,-1},{-8.112,2.419,.71,473,-1}}){
  P p=plane(d.x,d.y),a=v.map(p);
  if(a.x< -631.||a.x>2530.||a.y>1340.)continue;
  wrack(p,d.s,t,d.seed,d.face);
 }
 for(Drift d:std::initializer_list<Drift>{{-9.28,1.41,.112,431,-1},{-15.461,.436,.073,852,1},{-4.622,1.02,.054,721,-1}}){
  P p=plane(d.x,d.y),a=v.map(p);
  if(a.x< -230.||a.x>2200.||a.y>1219.)continue;
  cockle(p,d.s,t,d.seed,d.face<0);
 }
 // A few spits of black volcanic sand and separate water-worn flints.
 for(Drift d:std::initializer_list<Drift>{{-17.044,2.001,.053,679,5},{-14.181,1.41,.034,913,4},
       {-5.122,.529,.037,317,6},{-6.175,2.08,.067,472,4},{-12.431,2.31,.049,911,6},
       {-9.711,1.561,.043,317,3},{-15.517,.451,.031,537,3},{-10.243,.375,.021,189,4}}){
  Rand r(d.seed);
  for(int i=0;i<d.face;i++){
   double z=i==0?d.s:d.s*r(.196,.81);
   double dx=i?r(-.421,.38):0.,dy=i?r(-.131,.143):0.;
   P a=plane(d.x+dx,d.y+dy),b=v.map(a);
   if(b.x< -99||b.x>2017||b.y>1130)continue;
   flint(a,z,z*(.287+.267*sin(i*134+d.seed)*sin(i*134+d.seed)),t,d.seed+i*71);
  }
 }
 restore();
}
} // tide
