#pragma once
#include "camera.hpp"
namespace plate {
// A mobile wall painting. Its curved strips have constant spacing along the normal.
struct Sweep{
 vector<V> nodes,normal;
 void add(V a){if(nodes.empty()||(nodes.back()-a).len()>.001)nodes.push_back(a);}
 void straight(V a){add(a);}
 void arc(V center,double r,double a,double end,int n=44){
  for(int i=0;i<=n;i++)add(center+polar(lerp(a,end,i/double(n)),r));
 }
 void cubic(V a,V b,V c,int n=56){
  V start=nodes.back();
  for(int i=1;i<=n;i++){
   double t=i/double(n),l=1-t;
   add(start*(l*l*l)+a*(3*t*l*l)+b*(3*t*t*l)+c*(t*t*t));
  }
 }
 void set(){
  normal.resize(nodes.size());for(int i=0;i<(int)nodes.size();i++){
   auto d=nodes[min((int)nodes.size()-1,i+1)]-nodes[max(0,i-1)];
   normal[i]=d.norm().perp();
  }
 }
 void band(double a,double b,Ink c,double alpha=1){
  begin();
  for(int i=0;i<(int)nodes.size();i++){V p=nodes[i]+normal[i]*a;if(i==0)move(p);else to(p);}
  for(int i=int(nodes.size())-1;i>=0;i--)to(nodes[i]+normal[i]*b);
  close();fill(c,alpha);
 }
 void opera(double h,Ink body,Ink pale,int n,int alt=-1,Ink other=0){
  if(normal.empty())set();
  band(-h,h,body);
  double step=2*h/n;
  for(int i=0;i<n;i++){double q=-h+step*i;
   band(q+.15*step,q+.57*step,i==alt?other:pale);
  }
 }
};
inline void roundel(V c,double r,int n,Ink a,Ink b,int seed){
 disc(c,r,a);
 for(int j=0;j<n;j++){
  double z=r*(1-(j+.35)/n);
  ring(c,z,.49*r/n,b);
 }
 double x=r*.335;disc(c,x,pick({a,b},seed));
 for(int i=0;i<3;i++)ring(c,x*(1.-i*.26),r*.043,i==0?b:a);
}
inline void ochreWall(double shift,double t){
 double flame=E(3.61,6.58,t);
 Ink background=dye(0xffb444,0xffc04c,flame);
 flood(background);
 save();translate(-shift,-24.+19*sin(t*.58));turn(-.023);
 poly({{-300,-200},{1300,-184},{-100,1450},{-300,1450}},red);
 poly({{2320,-300},{4110,-244},{2980,1450},{1710,1450}},fire);
 rect(3779,-360,1950,2000,0xff9045);
 roundel({115,227},547,12,0xeb2a55,0xfe722d,11);
 roundel({1637,1023},591,14,0xde3150,0xff7938,3);
 roundel({3020,208},678,13,0xce2155,0xe84044,7);
 roundel({4370,830},627,17,0xef4040,corn,12);
 Sweep lower;
 lower.add({-840,727});lower.straight({190,727});
 lower.arc({190,420},307,PI*.5,0.);
 lower.arc({858,420},361,PI,2.*PI);lower.straight({1219,544});
 lower.arc({1545,544},326,PI,.5*PI);lower.straight({2260,870});
 lower.arc({2260,524},346,.5*PI,0);lower.straight({2606,-500});
 lower.opera(181,dye(blue,0xaa1d4a,flame),dye(0x38b2a2,0xff9a3e,flame),9,2,paper);
 Sweep upper;
 upper.add({-580,1007});upper.straight({515,1007});upper.arc({515,640},367,.5*PI,0);
 upper.straight({882,515});upper.arc({1285,515},403,PI,PI*1.5);
 upper.straight({1835,112});upper.arc({1835,441},329,-PI*.5,0);
 upper.arc({2516,441},352,PI,PI*.5);
 upper.straight({3042,793});upper.arc({3042,434},359,.5*PI,0);
 upper.straight({3401,-620});
 upper.opera(188,dye(0xe52262,0xd42940,flame),dye(0xffedb2,0xffba46,flame),10,6,0xf9692d);
 Sweep returnStroke;
 returnStroke.add({1350,1556});returnStroke.straight({1350,694});
 returnStroke.arc({1697,694},347,PI,PI*2);
 returnStroke.straight({2044,1220});
 returnStroke.opera(129,0x861e5b,0xe83a56,8,3,0xff8542);
 Sweep wave;
 wave.add({2448,-446});wave.straight({2448,148});
 wave.arc({2730,148},282,PI,PI*.5);
 wave.straight({3213,430});wave.arc({3213,735},305,-PI*.5,0);
 wave.arc({3862,735},344,PI,PI*.5);
 wave.straight({4540,1079});wave.arc({4540,720},359,.5*PI,0);
 wave.straight({4899,-730});
 wave.opera(157,0xe5274d,0xffad46,8,5,paper);
 Sweep last;
 last.add({1367,1361});last.cubic({2001,1610},{2665,801},{2971,720});
 last.cubic({3512,531},{3899,124},{4354,124});
 last.straight({5541,124});last.opera(136,0xf66b26,0xffb846,7,3,paper);
 // Whitewash chipped along roughly cast panels. Neither the print nor the mortar moves.
 for(int j=0;j<28;j++){
   double x=-70.+j*257.;if(x<shift-153||x>shift+2280)continue;
   seg({x,0},{x+1.1,1260},2.7,0x7a254e,.47);
   seg({x+4,0},{x+3.1,1260},1.75,paper,.57);
   for(int i=0;i<17;i++){
    int id=j*197+i*717;
    double y=u(id,5)*1250;
    poly({{x-1,y},{x-4-u(id,7)*7,y+5},{x+2,y+11+21*u(id,9)}},pick({0xe5754d,paper,0xce5547},id),.61);
   }
 }
 for(int i=0;i<5;i++){
  double y=123.+i*282;
  seg({-210,y},{5770,y+3},2.1,0x7e2750,.26);
  seg({-210,y+3},{5770,y+5},1.32,paper,.36);
 }
 for(int j=0;j<1400;j++){
  int k=317*j+1871;
  double x=-340.+u(k,21)*5753;
  if(x<shift-52||x>shift+2180)continue;
  double y=1140*u(k,4);
  double z=.8+6.7*sq(u(k,6));
  auto c=pick({0x623556,0xf6dc92,0xf7cc89,0xc33b46},k);
  poly({{x,y},{x+z,y-2.},{x+z*1.6,y+z*.1},{x-z*.31,y+.6*z}},c,.14+.29*u(k,9));
  if(j%13==0)brush({x,y},{x+93*u(k,11),y+3},z*1.4,k,c,.31);
 }
 restore();
}
inline void flightStripe(const Lens& L,const actor::Pose& p){
 double t=sec,rise=E(1.15,6.7,t),amp=E(.91,3.1,t),steer=E(4.22,6.7,t);
 V b=L.loc(A(p.shoulder[1])+V{-.064,.043});
 Sweep a;int count=91;
 for(int i=0;i<=count;i++){
   double f=1.-i/double(count);
   double delay=f*.78*amp;
   auto back=actor::sample("wall",t-delay);
   V middle=L.loc(mid(A(back.shoulder[1]),A(back.hip),.32));
   double phase=4.48*f+2.45*t;
   double X=b.x+12-f*(b.x+190);
   double y=middle.y+(.46+steer*.54)*f*267+68.*sin(phase)*f*(1.-steer*.41);
   a.add({X,y});
 }
 for(int k=0;k<7;k++){
  auto q=a.nodes;
  for(int i=3;i<count-2;i++){
   a.nodes[i].y=(q[i].y*3.+q[i-3].y+q[i+3].y+q[i-2].y+q[i+2].y+q[i-1].y+q[i+1].y)/9.;
  }
 }
 a.set();
 double z=9.+137*rise;
 Ink inks[]={0xffe897,0xf6672a,0xe62552,0xf9962a,0xffcb48,0xf8642f,0xffe793,0xda2241,0xffb748};
 for(int i=0;i<9;i++){
  double low=lerp(-z,z,i/9.);
  a.band(low,low+2*z/9.+.8,inks[i],.99*amp);
 }
}
inline void wall(){
 auto p=actor::sample(scene,sec);
 double t=sec,n=E(-.2,6.61,t),m=918.+64*n-46.*E(5.16,7.,t);
 Lens L{{797.+124*n+24*sin(.83*t),132.+1.646*m+7*sin(1.21*t)},m,-.011,p.x};
 ochreWall(p.x*209,t);
 flightStripe(L,p);
 L.draw(p,0);
}
inline void hotGround(const Lens& L,double failure){
 flood(0xffb335);
 double slide=(L.X-(L.at.x-1200.)/(L.m*cos(L.angle)))*59.;
 V sun={1520-slide*.45,390};
 double w=633.-88.*failure;
 disc(sun,w,0xffdf78);
 for(int j=0;j<14;j++){
   double r=w-6.-15*j;
   ring(sun,r,8.4-j*.21,j%4==2?0xff9b36:0xffbd44);
 }
 disc(sun,w-219,0xffdd74);
 for(int j=0;j<11;j++){
  double y=145.+j*58;
  V a{-430.-slide*.61,y},b{2590-slide*.61,y-302};
  brush(a,b,29.-j*.91,701+j,(j%3==0)?0xf78d2d:0xff9240,.23);
 }
 save();translate(L.at.x,L.at.y);turn(L.angle);
 double farLip=-.255*L.m;
 rect(-2650,farLip,5100,1395,0xe73a22);
 rect(-2650,farLip,5100,-farLip,0xf45a21);
 rect(-2650,farLip-8,5100,9,0xf88d27);
 rect(-2650,farLip,5100,6,0xffde6e);
 rect(-2650,farLip+11,5100,3,0xbc2d1f);
 rect(-2650,farLip+19,5100,2,0xffb436);
 for(int j=0;j<12;j++){
  double z=8+23*j+1.43*sq(j);double thick=8+j*.52;
  rect(-2690,z,5340,thick,j%2==0?0xffce49:0xff8532);
  if(j==2||j==8)rect(-2690,z+thick+1,5410,3.8,0x9d2433);
 }
 for(int i=-21;i<50;i++){
  int id=i*779+519;
  double x=(i*.48-L.X)*L.m;
  if(x< -2310||x>2400)continue;
  if(i%4==0)poly({{x,0},{x+21,0},{x+177,493},{x+123,494}},0xa11b2d,.67);
  for(int j=0;j<41;j++){
   int k=id+i*97+j*371;
   V a={x+L.m*.48*u(k,1),u(k,23)*500};
   seg(a,a+V{1.+39*u(k,4),sym(k,3)*5},1+u(k,7)*6,pick({0xe13129,0xffc33d,0xaa2738},k),.64);
  }
 }
 rect(-2390,-5,4980,7.2,0x8b1e35);rect(-2400,-13,5060,7.,0xffed9d);
 restore();
}
inline void climb(){
 double t=sec;
 auto p=actor::sample(scene,t);
 double rise=E(-.3,3.04,t),stagger=E(4.87,5.59,t);
 double m=430.-146*rise+75*stagger;
 // Once he checks his stride the camera is physically fixed on the ground.
 double untracked=(p.x-actor::sample("climb",5.59).x)*E(5.22,5.59,t);
 double x=790.+598.*E(-.45,4.73,t)-251*stagger+m*cos(-.16)*untracked;
 double y=798.-124*rise+119*stagger+m*sin(-.16)*untracked;
 Lens L{{x,y},m,-.16,p.x};
 hotGround(L,stagger);
 static constexpr Ink stages[]={0xf88222,0xf56326,0xe94324,0xcd2029,0xac1637,0x7f1435};
 auto e=actor::motion::contacts();vector<double> moments;
 constexpr double offset[]={.029,.209,.083,.181,.134,.058,.239,.104};
 int beat=0;
 for(const auto& b:e){
  if(b.t<42.68||b.t>=48.3)continue;
  double at=b.t-43.+offset[(beat++)%8];
  if(at>t-.105)continue;
  moments.push_back(at);
 }
 for(int j=0;j<6;j++){
  int ci=(int)moments.size()-6+j;
  if(ci<0)continue;
  auto q=actor::sample("climb",moments[ci]);
  double dt=t-moments[ci],hold=E(5.135+.025*j,5.62+.025*j,t);
  if(dt>2.88||hold>.975)continue;
  double at=(q.x-p.x)*(1.-hold);
  Lens K=L;K.at=L.loc({at,0});
  K.shade(q,.73,.102,dye(0xeb5323,0x9c1e2f,.25+.12*j),false);
  Ink body=stages[j];
  Lens plate=K;plate.at=plate.at+V{-3.8,-1.7};
  plate.draw(q,1,0xffbd39);K.draw(q,1,body);
  save();K.set();
  auto wrap=A(q.knee[0]),ank=A(q.ankle[0]);
  V d=(ank-wrap).norm(),n=d.perp();
  for(int h=0;h<4;h++){
    V v=wrap+d*(.008+.024*h);
    seg(v-n*.047-d*.004,v+n*.047+d*.004,.009,dye(body,0xffc94a,.59));
  }
  V arm=A(q.shoulder[0]),elbow=A(q.elbow[0]);
  V ridge=mid(arm,elbow,.21),outer=(elbow-arm).norm().perp();
  line({arm+outer*.028,ridge+outer*.035,mid(arm,elbow,.69)+outer*.024},.009,dye(body,0xffab2e,.52));
  restore();
  // The ragged cuts across old impressions are voids, not a transparency fade.
  if(j<=2){
   save();K.set();
   for(int v=0;v<7;v++){
    double u=-1.7+1.67*plate::u((int)(moments[ci]*1e4),v);
    seg({-.25,u},{.16,u-.037},.003+plate::u(39,v)*.004,0xffbe47,.37);
   }
   restore();
  }
 }
 L.shade(p,.93,.132,0x811531);
 L.draw(p,5);
}
}
