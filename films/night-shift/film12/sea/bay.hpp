#pragma once
#include "hull.hpp"
namespace tide {
inline double slosh(double x,double y,double k,double t){
 double a=x/(137.+.147*y)+.0177*y-t*1.61*k;
 double b=x/(79.+.033*y)-.0127*y+t*1.327*k;
 return (.54*sin(a+.681*sin(a-.2))+.62*cos(b)+.34*sin(1.43*b-.673*a+.61)+.204*cos(2.67*a+1.27*b));
}
inline constexpr double seaLevels[]={2.,6.,11.,18.,26.,37.,49.,63.,78.,95.,114.,137.,162.,190.,221.,253.,291.,334.,386.,445.,512.,584.,673.,771.,893.,1032.,1190.,1366.,1548.,1758.};
// Helm corrections, in the coordinates of each current. These are constant
// for the entire passage of a ship. A sail should never perch on a brow.
inline P station(bool coast,int row,int number){
 struct Sailing{bool beach;int i,j;double dx,dy;};
 static constexpr Sailing chart[]={
  {0,7,-8,0,18},{0,7,-7,0,18},{0,7,-6,0,30},{0,7,-5,-36,-24},
  {0,7,-4,-156,-6},{0,7,-3,12,0},{0,7,-2,168,6},{0,7,-1,60,0},
  {0,10,-11,-24,0},{0,10,-10,-240,45},{0,10,-8,-72,27},
  {0,10,-7,228,27},{0,10,-5,60,45},{0,10,-4,168,0},
  {0,13,-9,-60,0},{0,13,-8,0,13},{0,13,-7,-168,0},
  {0,13,-6,156,0},{0,13,-5,-288,-26},{0,13,-4,132,0},
  {0,16,-6,372,95},{0,19,-7,-168,95},{0,19,-6,228,19},
  {0,20,-1,432,32},{0,23,-1,240,-32},
  {1,7,-5,36,-12},{1,10,-10,-204,36},{1,10,-8,108,-45}
 };
 for(auto a:chart)if(a.beach==coast&&a.i==row&&a.j==number)return {a.dx,a.dy};
 return {};
}
template<class F,class H> inline void convoy(const Lens&v,int i,double d,double shift,double drive,F g,H sight){
 double t=v.t;
 if(i==7||i==10||i==13||i==16||i==19){
   double stride=i<=10?373.:i<=15?593.:884.;
   double drift=shift+t*(i%3?9.:-11.);double x0=i*437.137;
   int low=int(std::floor((drift-x0-528)/stride));
   int high=int(std::ceil((drift-x0+2514)/stride));
   for(int j=low;j<=high;j++){
    Rand boat(unsigned((j+1331)*1127+i*731314));
    P order=station(v.shore,i,j);
    double x=order.x+x0+(j+boat(.13,.87))*stride-drift;
    double z=(.037+.00060*d)*boat(.73,1.071);
    if(x< -250||x>2170)continue;
    double y=order.y+g(x)+boat(-.43,.66)*(.046*d);
    double roll=std::atan((g(x+16)-g(x-16))/32.)*.61+.021*sin(t*4.+j);
    int rig=boat.i(6)?1:0;
    if(v.shore&&(i>=13||(j+i)%2))continue;
    sight(P{x,y},roll,z,(j+33+i)*41,rig,j);
   }
  }
  // Black hulls that pass quite close below him. There are the figures
  // straining at the oars, then just three ink marks as the lens opens out.
  int which=i==20?0:i==21?1:i==23?2:-1;
  if(which>=0&&!v.shore){
   P order=station(v.shore,i,-1);
   double x=which==0?1757+(19.8-drive)*158.1+(t-2.)*14:
     which==1?897+(47.45-drive)*105.4+(t-5.25)*19:1424+(76.36-drive)*118.8+(t-8.03)*11.;
   x+=order.x;
   double y=g(x)+order.y;
   if(which==1)y-=196;
   if(which==0)y+=6;
   if(x>-292&&x<2223){
    double z=which==1?.712:which==0?.876:1.09;
    double roll=std::clamp(.44*std::atan((g(x+41)-g(x-41))/82.),-.16,.16)+.067*sin(t*3.43+153*which);
    sight(P{x,y},roll,z,503+which*67,which==0?2:which==1?1:0,-1);
   }
  }
}
inline void reach(const Lens&v){
 // A moving, graded field of currents. The masts sit on these same swells.
 v.sky(.58);
 double t=v.t,h=v.horizon+7;
 save();clip(-820,h,3890,2240);

 double drive=v.shore?(v.follow.x-(v.x-1010.)/v.g)*.66:v.follow.x;
 wash(h,h+610,0xa6c7c3,v.shore?0x75babe:0x296a90);
 wash(h-2,h+145,0x416f8b,0x9fc9c6,.79,0.);
 box(-300,h,2680,2.,0x3d6b8b);
 auto travel=[&](double d){return 19.6+.096*d+(v.shore?.0:.0017)*v.g;};
 for(int i=0;i<30;i++){
  double d=seaLevels[i];
  double H=h+d;
  if(H>1448||H< -231)continue;
  Rand r(891045+i*331);
  double shift=drive*travel(d);
  double size=1.7+std::pow(d*.0088,1.51)*1.45;
  double rate=r(.78,1.12);
  double speed=r(-8.,16.4);
  auto g=[&](double x){
   return H+(.31+.082*d)*slosh(x+shift,d,rate,t);
  };
  // Broad soft washes between the registered ridges.
  if(i>=8){
   double ofs=r(-1.525,.66)*d*.051;
   auto a=[&](double x){return P{x,g(x)+ofs};};
   follow(a,101,-255,2237);L(2330,H+213.);L(-300,H+213.);close();save();clip();
   C pair=i%3==0?0x3d83a1:i%3==1?0x66b7b8:0x8fc4bb;
   wash(H-.092*d,H+.19*d,pair,pair,.52,.0);restore();
  }
  double spacing=14.3+.18*d,advect=shift-speed*t;
  int n0=int(std::floor((advect-510)/spacing)),n1=int(std::ceil((advect+2310)/spacing));
  for(int n=n0;n<=n1;n++){
   Rand q((n+2113)*59+(i+591)*7411);
   double x=(n+q.next())*spacing-advect;
   double len=q(.33,3.94)*spacing,dy=q(-1.09,.99)*(.91+.05*d);
   double osc=1.+.089*sin(x*.002+5.95*t);
   len*=osc;
   auto y=[&](double x){return g(x)+dy;};
   P p={x,y(x)},e={x+len,y(x+len)};
   P a={x+len*.22,y(x+len*.22)+q(-size,.08*size)};
   P b={x+len*.762,y(x+len*.762)};
   C col=q.pick({0x33698a,0x609ca9,0x83bcbd,0x508eaa,0xcadccb,0xb6d9c9,0x337997});
   double gleam=smooth(.31,.97,.5+.5*sin(7.53*t+n*2.59+i*2.23));
   double wt=q(.15,.96)*size;
   sweep(p,a,b,e,wt,col,q(.46,.89));
   if(q.next()<.31){
    double dx=len*q(.16,.47);
    P u0={x+dx,y(x+dx)-size*.338};
    P u1={x+dx+len*.6,y(x+dx+len*.6)-size*.66};
    nick(u0,u1,wt*(.53+.49*gleam),n%3?paper:0xfbd39a,q(.42,.91)*(.41+.59*gleam),q(-.6,.3)*size);
   }
   if(i>13&&q.next()<.31){
    for(int l=0;l<6;l++){
     double x0=x+q(-.11,1.018)*len,pad=q(.37,1.71);
     P u={x0,y(x0)+pad*size};
     nick(u,u+P{q(.12,.63)*len,q(-.34,.34)*size},wt*q(.14,.49),l%3?paper:ink,.61,pad);
    }
   }
  }
  convoy(v,i,d,shift,drive,g,[&](P point,double roll,double z,int seed,int rig,int){
   fisherman(point,roll,z,t,seed,rig);
  });
 }
 if(!v.shore&&t<.894){
  P sun=v.ball();double a=1.-smooth(.451,.858,t);
  sun=dog::rotate(sun-P{960,h},-.58*v.angle)+P{960,h};
  Rand g(9191);
  for(int i=0;i<126;i++){
   double depth=g(.3,224),x=sun.x+g(-1.,1.)*(depth*.51+32.)+17*sin(t*6.3+i);
   double y=h+depth*(1+.01*sin(7.2*t+i));
   double len=g(1.2,82.)+depth*.103;
   C col=i%6==0?0xf3703d:i%3==0?0xfab65f:i%3==1?0xffdda2:paper;
   nick({x-len*.63,y},{x+len*.47,y+g(-2.,1.8)},g(.7,4.1),col,g(.51,.96)*a,g(-1.,1.));
  }
 }
 restore();restore();
}
} // tide
