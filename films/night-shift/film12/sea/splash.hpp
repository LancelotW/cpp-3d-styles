#pragma once
#include "spindrift.hpp"
namespace tide {
// A crown opens in the direction opposite the push. Its central sheet
// separates into individual drops, each following its own ballistic arc.
inline void impactWall(double u,int seed,bool front,int aim,double wind){
 if(u<=0.||u>=.517)return;
 double growth=rise(0.,.119,.23,.515,u);
 if(growth<.002)return;
 double thrum=rise(0.,.078,.16,.452,u);
 double r0=(.14+1.82*u+.221*thrum)*growth;
 double far=aim<0?1.31:aim>0?.78:1.;
 double near=aim>0?1.27:aim<0?.68:.94;
 double h=(front?.214:.367)*growth;
 auto curve=[&](double z){
  double x=r0*z*(z<0.?far:near)+wind*u*.39;
  double ripples=.076*sin(45.*z+u*14.7+seed)+.13*sin(19.*z-u*9.16+.76*seed);
  double y=(.14+.34*thrum+(.36+.67*thrum)*bump(-.64,.212,z)+
       .82*bump(.51,.29,z)+.74*bump(-.14,.14,z)+ripples)*(1.-std::pow(abs(z),5));
  return P{x,-h*y+.013*u};
 };
 auto belly=[&](double z){
  double x=r0*z*(z<0?far:near)+wind*u*.39;
  return P{x,.009*u+.081*growth*(1.-z*z)*(.81+.23*sin(23.*z+u*9.)+.56*sin(6.41*z-u*11.))};
 };
 follow(curve,86,-1.,1.);stroke(ink,.021*growth,.87);
 follow(curve,86,-1.,1.);follow(belly,45,1.,-1.,false);close();fill(front?0xdbedd9:0xc0dfd1);
 follow(curve,86,-1.,1.);
 follow([&](double z){return mix(curve(z),belly(z),.44+.21*cos(z*17.8-u*6.92));},79,1.,-1.,false);
 fill(foam);
 for(int j=0;j<7;j++){
  Rand r(seed+17*j);
  double a=r(-.83,.44),b=min(.996,a+r(.09,.526));
  auto f=[&](double u){
   double x=mix(a,b,u);
   return mix(belly(x),curve(x),.161+.11*sin(7.1*x+11.*u));
  };
  knife(f,13,.051*growth,j%2?foam:0x56919e,.79);
 }
 for(int j=0;j<15;j++){
  Rand s(seed+741*j);
  double a=s(-.961,.91),l=s(.071,.65),w=s(.012,.075);
  P p=mix(curve(a),belly(a),s(.27,.86));
  P e=curve(std::clamp(a+l*(a<0?-1:1),-.987,.987));
  P m=mix(p,e,.71)+P{-r0*.116,h*s(-.41,.36)};
  C col=s.pick({0x235680,0x80b9b9,0x3f819c,foam,foam,paper});
  sweep(p,m,m,e,w*growth,col,.87);
 }
}
inline void fountain(P origin,double theta,double g,double phase,int seed,bool front,int aim=0,double wind=0,int multiplier=1){
 if(phase<0.||phase>1.||g<.001)return;
 at(origin,theta,g);
 Rand r(seed+(front?7417:3181));
 int count=front?8:13;
 double u=phase;
 // The main rim opens on one side before crumpling. It stays joined at
 // water level even when all its torn tips have become falling drops.
 if(u<.51){
  double q0=rise(0,.113,.242,.51,u);
  for(int pass=1;pass<=3;pass++)for(int i=0;i<(front?4:5);i++){
   Rand sc(r.seed+462*i);
   double dir=i%2?1.:-1.,boost=dir==aim?1.36:aim?.72:1.;
   double k0=sc(.158,.61)*q0*boost;
   P p={dir*u*sc(.06,.66),-.03*u};
   if(k0>.009){
    double ang=-pi*.5+dir*sc(.35,1.34);
    digit(p,ang,k0,sc(.13,.213),sc(.084,.245),sc(-.37,.34),seed+i,phase,2,i%3?foam:0xd7ead5,.98,pass);
   }
  }
 }
 for(int i=0;i<count*multiplier;i++){
  int sign=(i%2==0)?1:-1;
  double side=sign==aim?1.42:aim==0?1.:.56;
  double wait=r(.0,.106),life=r(.412,1.056);
  double s=(u-wait)/life;
  double stretch=r(.53,1.42),h=stretch*(front?.57:.94);
  double horizontal=sign*r(.61,2.47)*side;
  double weight=r(.64,1.39);
  double x=r(-.07,.07);
  double bend=r(-.23,.18);
  double seed2=r(0,tau);
  double offshoot=r(-.29,.16);
  // Keep each family on its trajectory, even once the sheet is torn.
  auto point=[&](double z,double scale0=1.){
   double q=(z-.375);
   double splash=sin(pi*z)*sin(seed2+1.14*pi*z);
   return P{x+(horizontal*z*(.86+.14*z)+.069*splash)*scale0+wind*z*life,
        -h*(3.99*z*(1.-z))*scale0+.047*q*sign};
  };
  double q=rise(0,.094,.42,.73,s);
  if(q>0.&&i<(front?3:6)){
   double v0=max(0.,s-(.334+.073*cos(seed2))),v1=min(.56,s);
   if(v1>v0){
    auto f=[&](double z){
     double a=mix(v0,v1,z);return point(a);
    };
    auto start=f(0),end=f(1);
    double a=rad(end-start);
    knife(f,13,.118*weight*q,ink,q);
    knife(f,13,.098*weight*q,paper,q);
    knife([&](double x){return f(.87*x);},8,.037*weight*q,0x79b1b6,q);
    if(i%2==0)digit(f(.64),a+bend,.321*q,.126,.241,offshoot,seed*21+i,phase,2,foam,q);
   }
  }
  for(int n=0;n<4;n++){
   double ss=s+n*r(-.018,.048)/life;
   double amp=r(.61,1.44)*(n==0?1.:.71);
   P p=point(ss,amp)+P{r(-.031,.041),r(-.04,.04)}*n*ss;
   double dotR=r(.009,.038)*weight*(n==0?1.42:.74);
   double sz=rise(0.,.12,.878,1.,ss);
   double l=r(1.3,4.);
   double angle=std::atan2(4.14*h*(2.*ss-1.),horizontal+wind*life);
   C col=n%3==2?0xc2e2d6:foam;
   drop(p,angle,l*dotR*sz,dotR*sz,col,ink,sz);
  }
 }
 impactWall(u,seed,front,aim,wind);
 restore();
}
inline void ring(P base,double radius,double strength,C lit=foam,C shadow=ink,double thin=1.){
 if(radius<.004||strength<.011)return;
 auto arc=[&](double ang){
  return base+P{radius*(cos(ang)+.0087*cos(ang*11.)),radius*(.154*sin(ang)+.005*sin(ang*7.))};
 };
 for(int i=0;i<4;i++){
  double f0=i*pi*.5+.16*sin(i*11.31),f1=f0+1.391+.383*cos(i*6.27);
  double width=(.0091+.021*radius)*strength*thin;
  if(i%2==0)knife([&](double a){return arc(mix(f0,f1,a))+P{0.,.0067};},21,width*1.41,shadow,strength*.79);
  knife([&](double a){return arc(mix(f0,f1,a));},21,width,lit,strength);
 }
}
inline void shadowOnStone(const Lens&v,const Pose&p){
 if(v.t>jump1+.19)return;

 // Projection slightly towards us on the warm cliff top.
 save();
 auto a=v.map({12.12,-3}),b=v.map({12.12,4.});
 M(-300,-140);L(a);L(b);L(-300,1800);clip();
 move(v.x,v.y);turn(v.angle);
 CGContextConcatCTM(plate,CGAffineTransformMake(.997,0.,.132,-.061,0.,0.));
 turn(-v.angle);move(-v.x,-v.y);
 set(0x755035,.42*(1-smooth(jump1,jump1+.147,v.t)));
 dog::paint(plate,p,dog::Style::Shadow);
 restore();
}
inline void wake(const Lens& v,const Pose& p,bool front){
 double t=v.t;
 if(t>launch+1.21)return;
 int n0=max(0,int(t*2.25)-3),n1=int(t*2.25);
 if(!front)shadowOnStone(v,p);
 v.begin();
 for(int n=n0;n<=n1;n++)for(int j=0;j<4;j++){
  double a=(n+pawDown[j])/2.25,b=(n+pawUp[j])/2.25;
  if(a>t+.03||t-a>1.)continue;
  if((a>jump1+.019&&a<land1-.017)||(a>jump2+.014&&a<land2-.017)||a>launch+.014)continue;
  int deck=a<jump1?0:a<jump2?1:2;
  double age=t-a,blink=smooth(.11,.32,age);
  double x=pushX(j,n,deck);
  double attached=x+(deck?.22*max(0.,t-b):0.);
  double y=ground(deck,attached,t);
  double slope=deck?std::atan(Breaker(deck,t).slope(attached)):0.;
  P q={attached,y};
  if(v.map(q).x< -325||v.map(q).x>2240)continue;
  bool leap=j==2&&(std::abs(b-jump2)<.08||std::abs(b-launch)<.08);
  bool rise0=j==1&&(abs(a-land1)<.03||abs(a-land2)<.03);
  int seed=8975+n*707+j*81;
  if(!front&&age<.33){
   at(q,slope);
   double k=rise(-.012,.017,.072,.227,age);
   double hue=j%2?.7:1.;
   nick({-.18-.27*age,.019},{.198,.021},.064*k,deck?ink:0x775037,.81*hue*k,.012);
   nick({-.12,.008},{.12,.003},.028*k,deck?0x3c7997:0xad7b4b,hue*k);
   if(deck)ring({0.,.025},.097+.92*age,(1.-blink)*.856);
   restore();
  }
  if(deck){
   double size=rise0?.914:leap?.671:(j%2?.28:.412);
   double life=rise0?.73:leap?.71:.53;
   fountain(q,slope,size,(age-(leap?.039:0.))/life,seed,front,-1,-.398);
  }else if(front&&age>=.018&&age<.286){
   for(int l=0;l<(j>1?13:6);l++){
    Rand r(seed+3419+91*l);
    double launch=r(.45,1.28),vx=r(-1.55,-.39);
    P k=q+P{vx*age,-launch*age+4.11*sq(age)};
    double z=r(.003,.018);
    if(k.y<0)nick(k,k+P{r(-.04,.016),r(-.008,.009)},z,l%3?0xf3d48c:0x8b6941,.86);
   }
  }
 }
 for(int j=1;j<10;j++){
  double a=taps[j];
  double dt=t-a;
  if(dt<-.046||dt>.737)continue;
  int deck=j<6?1:2;
  Breaker w(deck,t);
  double x=ballPath(a).x+.13*max(0.,dt);
  P p={x,w.y(x)};
  double angle=std::atan(w.slope(x));
  double force=j==1?.352:j==6?.367:j==9?.207:.291;
  if(!front){
   at(p,angle);
   double u=rise(-.047,0.,.054,.168,dt);
   nick({-.179,.024},{.164,.018},.056,0x9b5433,.88*u);
   nick({-.122,.013},{.119,.016},.028,0xf38c4b,.95*u);
   if(dt>0)ring({0,.038},.092+dt,1.-smooth(.18,.31,dt));
   restore();
  }
  fountain(p,angle,force,dt/.405,2863+j*381,front,-1,-.14);
 }
 restore();
}
} // tide
