#pragma once
#include "spindrift.hpp"
namespace tide {
// The plank of the breaker. Every water line is a different section through
// a single twisting sheet, from the windward rail through the veined middle
// to the transparent lip. Thus the markings curl over with the wave.
struct Plank{
 const Breaker&w;
 static constexpr int N=650;
 P lo[N+1],mid[N+1],hi[N+1];
 explicit Plank(const Breaker& b):w(b){
  for(int i=0;i<=N;i++){
   double u=i/double(N);
   double x=key(u,{{0,-32,38},{.25,-17.8},{.45,-9.87},{.65,-4.28},{.80,.17},{.913,3.54},{.977,4.619},{1,4.88,7.08}});
   lo[i]={x,w.top(x)};
  }
  P tip=lo[N];
  for(int i=0;i<=N;i++){
   double u=i/double(N),del=tip.y-3.88;
   double pull=(w.twist-.59),a=w.t*.918+w.order*4.16;
   double shift=.32*sin(17*u+a*2.6)*rise(.04,.17,.56,.85,u);
   mid[i]={key(u,{{0,-30,64},{.23,-14.78},{.38,-9.84},{.52,-6.04},{.65,-3.28},{.81,.35},{.93,3.67},{1,4.88,9.29}})+shift,
    key(u,{{0,26.36,-57},{.23,15.66},{.38,11.15},{.52,7.01},{.65,3.44},{.81,1.162},{.921,1.672},{1,3.88,25.83}})+shift*.71+del*smooth(.64,1.,u)};
   hi[i]={key(u,{{0,20,-62},{.189,5.6,-75},{.31,-.7,-31},{.411,-2.65},{.483,-2.969},{.59,-2.50},{.741,-.39},{.883,2.531},{1.,4.88,17.33}})+shift*.51+pull*.783*rise(.16,.32,.81,.95,u),
     key(u,{{0,18.46,-41},{.17,12.53},{.287,11.24,-8},{.397,9.184},{.484,7.201,-25.81},{.602,4.57},{.731,2.813},{.828,2.386},{.936,2.899},{1.,3.88,18.41}})+shift*.82+del*smooth(.71,1.,u)+.25*pull*rise(.2,.48,.74,.95,u)};
  }
 }
 P sample(const P* p,double u)const{
  double q=sat(u)*N;int k=min(N-1,int(q));return mix(p[k],p[k+1],q-k);
 }
 P flow(double u,double v)const{
  double phase=u*17.-w.t*2.01+1.34*w.order;
  v+=v*(1-v)*(.104*sin(phase+v*12.3)+.018*sin(phase*3.18-v*43.3)+.009*sin(phase*4.31+v*.3));
  double j=.579;
  if(v<j)return mix(sample(lo,u),sample(mid,u),v/j);
  return mix(sample(mid,u),sample(hi,u),(v-j)/(1.-j));
 }
 void silhouette()const{
  for(int i=0;i<=N;i++)i?L(lo[i]):M(lo[i]);
  for(int i=N;i>=0;i-=2)L(hi[i]);
  L(23,38);L(-32,38);close();
 }
 void belt(double v,double width,C col,double op,int seed)const{
  double h=w.t*.771+4.736*seed;
  auto up=[&](double u){return flow(u,v+.0027*sin(31.43*u-h));};
  auto back=[&](double u){return flow(u,v+width*(1.+.132*sin(24.*u-h-2.1)+.086*sin(47.372*u-h*2.43)));};
  follow(up,242);follow(back,242,1,0,false);fill(col,op);
 }
 void veining()const{
  save();silhouette();clip();
  wash(-.6,10,0x7ac4c4,0x183969);
  C jet=0x0d2c5b;
  struct Stripe{double v,width;C col;double op=1.;};
  Stripe bands[]={
   {-.003,.033,aqua},{.021,.056,prussian},{.029,.007,paper,.98},{.05,.063,0x41a2ae},
   {.092,.023,0x123669},{.125,.017,0xc4e0cd},{.148,.138,0x206998},
   {.172,.018,0x102954},{.206,.051,0x3796ad},{.218,.022,0x86c1c3},{.248,.119,0x173e70},
   {.292,.021,0x0c2452},{.322,.015,0x3f99b0},{.351,.083,0x112e5f},
   {.424,.016,0x75b3be},{.443,.156,jet},{.48,.071,0x1a5684,.82},
   {.497,.008,0x7bb2bf},{.541,.041,0x0e254c},{.57,.25,0x0b2149},
   {.606,.011,0x277a9a},{.66,.047,0x174978},{.69,.015,0x327e9d},
   {.748,.124,0x174073},{.814,.019,0xa0d0c7},{.847,.141,0x25819b},
   {.882,.026,0x55abb7},{.91,.062,0x123c70},{.948,.059,0x4c9cb0},{.978,.018,0xb7d7c9}
  };
  int s=0;for(auto h:bands)belt(h.v,h.width,h.col,h.op,s++);
  // Engraved splinters in the blue blocks. Their tips rush towards the cap.
  Rand r(9473+71*w.order);
  for(int i=0;i<642;i++){
   double k=r(.43,1.);
   double u=fra(r.next()+w.t*r(.058,.164));
   double len=r(.013,.173)*(i%4?1.:2.34);
   double depth=std::pow(r.next(),i%3?1:3.84);
   double band=depth<.08?.19:depth<.47?.56:.91;
   double depth1=depth+r(-.013,.013)*len;
   double q=r(.002,.017)*(i%15==0?2.2:1.);
   double gain=rise(0,.017,.95,1.,u);
   C c=i%17==0?foam:i%3==0?r.pick({0x276395,0x124982,0x0c213f,0x193a5c}):
       i%3==1?r.pick({0x102e50,0x0a224b,0x10244a}):r.pick({0xdfedda,0xb6dcd5,0x6bb5c2,sea});
   double power=r(.45,.88);
   auto line=[&](double z){
    double a=mix(max(.001,u-len),u,z);
    return flow(a,mix(depth,depth1,z)+q*.33*sin(5.62*z+i*.43));
   };
   double width=(i%9==7?.087:.031)*k*gain*(.46+.65*band+.27*smooth(.44,.97,u));
   knife(line,9+int(len*63),width,c,gain*power,i%3==1?.47:.91);
  }
  // The broad flat at the foot of the swell has its own grain. Hairline
  // runnels travel along it in families and meet at little almond-shaped
  // pools. Their two sides follow neighbouring stream lines independently.
  for(int i=0;i<107;i++){
   Rand a(11671+i*2377+164*w.order);
   double t=fra(w.t*a(.052,.098)+a.next());
   double amp=rise(.007,.122,.805,.989,t);
   double u=mix(.019,.611,t),d=a(.027,.528);
   double len=a(.021,.137)*(.41+.65*amp);
   double phase=a(0.,tau)+w.t*a(.8,2.86);
   C hue=a.pick({0x0b2241,0x0a305e,0x132958,0x67b4b6,0x85c6c1,0xe4eed5,0x317fa5});
   double cut=a(.0021,.0059),weight=a(.007,.027)*amp;
   for(int j=0;j<1+i%4;j++){
    double offset=cut*j,diff=offset*a(.39,1.);
    auto trim=[&](double u1){
     double x=u-len*(1.-u1*j*.073)*(1.-u1);
     double y=d+diff*(1.-u1)+offset*u1+.00079*sin(phase+u1*6.87);
     return flow(x,y);
    };
    knife(trim,19,weight*(1.+.14*j),j?dye(hue,0x226a94,.29):hue,.78*amp);
   }
   if(i%3==0){
    auto f=[&](double z){return flow(u+len*(z-.76)*.27,d+.0026*sin(pi*z));};
    auto h=[&](double z){return flow(u+len*(z-.76)*.27,d-.0026*sin(pi*z));};
    follow(f,8);follow(h,8,1.,0.,false);fill(hue,.73*amp);
    knife(h,11,.012*amp,0xbfe4d0,.69*amp);
   }
  }
  // Delicate ridged shadows on the inner wall.
  for(int i=0;i<18;i++){
   double a=.564+i*.018+sin(i*.6)*.011;
   double h=r(.38,.96),lo0=r(.146,.44),l=r(.21,.48);
   auto g=[&](double u){return flow(lo0+l*u,a+sin(11*u)*.0016);};
   knife(g,82,r(.016,.058),i%6==1?0x8ec4c8:i%3==0?0x388fa9:0x081d3c,h);
  }
  restore();
  silhouette();stroke(0x0b2b50,.037);
 }
 void patterned(double x0,double x1,int n,double depth,int seed)const{
  // Holly-shaped creases and strands of broken, aerated water.
  Rand r(seed);
  for(int i=0;i<n;i++){
   double u0=r(x0,x1),fr=r(0,6.28),z=r(.6,1.65);
   u0+=.036*sin(fr+w.t*r(1.78,2.69));
   double local=depth*(.14+.86*smooth(.302,.756,u0));
   double d0=r(.04,.94)*local,l=r(.009,.047)*z;
   double ampl=r(.012,.082)*local;
   auto f=[&](double a){
    return flow(u0+l*a,d0+ampl*sin(a*pi)*sin(w.t*2.62+fr+tau*a*.67));
   };
   double span=z*r(.017,.041);
   C k=r.pick({0xefeeda,0x6fb3bd,0x79b9c1,0xf7f5d7,0xb9dcd0});
   knife(f,17,span,k,.86);
   if(i%3)continue;
   for(int j=0;j<3;j++){
    P q=f(.23*j+.105);
    P d=(f(.23*j+.15)-q).unit();
    slash(q-d*span*.62,q+d*r(.033,.17),span*r(.38,.95),.006);fill(i%2?paper:aqua,.86);
   }
  }
 }
};
} // tide
namespace tide {
struct Cap{
 const Breaker& w;
 const Lens& v;
 double left,right;
 Cap(const Breaker& w,const Lens& v):w(w),v(v){
  double c=(v.follow.x-w.px)/w.wide;
  left=c-(v.x+181)/(v.g*w.wide);
  right=c+(2101.-v.x)/(v.g*w.wide);
 }
 bool outside()const{return right<-31.6||left>20.;}
 P edge(double x,double depth=0.)const{
  double y=w.top(x);
  P normal=P{.046,w.top(x+.023)-w.top(x-.023)}.perp().unit();
  return P{x,y}+normal*depth;
 }
 double strength(double x)const{
  double f=smooth(-18,-3,x);
  return .104+.059*f+.131*smooth(-5,1,x)+.133*sq(sin(.93*x-w.t*2.+w.order))+
   .091*sq(sin(2.486*x-w.t*2.96))+.15*smooth(-3,3,x);
 }
 void trace(bool near=false)const{
  double x0=max(-31.99,left-2.),x1=min(4.88,right+2.);
  if(x0>=x1)return;
  int n=std::clamp(int(48*(x1-x0)),28,832);
  auto h=[&](double x){return .18+.26*rise(-3,.6,2.4,5.6,x)+.193*sq(sin(4*x-w.t*5.2));};
  auto shallow=[&](double r){return edge(r,-(.31+.45*sin(6*r-w.t*4.89))*strength(r)*.272);};
  auto deep=[&](double r){
   double env=.61+.13*cos(5.647*r-w.t*6)+.124*sin(8.43*r-w.t*7.56)+.077*sin(16*r-w.t*10.41)+.053*sin(27.62*r-17.*w.t);
   return edge(r,env*strength(r)*(near?.38:1.32)+.015);
  };
  if(!near){
   follow(deep,n,x0,x1);stroke(ink,.024);
   follow(shallow,n,x0,x1);follow(deep,n,x1,x0,false);fill(0xc2dbcb);
   follow(shallow,n,x0,x1);stroke(ink,.061,.93);
  }
  auto rim=[&](double r){return edge(r,-(near?.023:strength(r)*h(r))+.017*sin(12.*r-7.3*w.t));};
  auto gouged=[&](double r){return edge(r,(near?.069:.44)*strength(r)*(.61+.21*sin(21*r-7.*w.t)+.35*cos(7*r-4.7*w.t)));};
  follow(rim,n,x0,x1);follow(gouged,n,x1,x0,false);fill(foam);
  // Jets rise and break off. The pale flesh around the eye of the wave
  // is left in reserve, so the contour reads through the suspended spray.
  int lo=int(std::floor(x0*4)),hi=int(std::ceil(x1*4));
  for(int j=lo;j<=hi;j++){
   unsigned seed=5997+277*j+4137*w.order+(near?7114:0);
   int count=near?2:8;
   for(int l=0;l<count;l++){
    Rand r(seed+2371u*l);
    double a=(j+r.next())*.25+.097*sin(w.t*5.96+l);
    if(a>4.87)continue;
    double s=strength(a),size=r(.274,1.31)*s;
    auto tangent=rad(edge(a+.03)-edge(a-.03));
    double z=sin(5.61*w.t+j*3.545+l);
    if(near){
     P q=edge(a,r(-.14,.24)*s);
     double span=size*r(.14,1.);
     auto d=polar(tangent-.33*z,span);
     C k=r.pick({foam,foam,0x9fc9c7,0xe2ebd8,0x719faa});
     nick(q-d*.53,q+d,.028+.01*z,k,.89,span*.219);
     continue;
    }
    double d0=r(.17,1.36)*s;P origin=edge(a,d0);
    if(l==0){
     double angle=tangent-.217-.073*z;
     double len=size*r(.74,1.91);
     if(a<4.02)digit(edge(a,.024),angle,len,r(.063,.153),r(.042,.329),r(-.34,.12),2591+j*31,w.t,r.i(3),foam,1.-smooth(3.69,4.02,a));
    }else if(l<=3){
     double q=a+r(.097,.79);
     P e=edge(min(4.8,q),d0+r(.013,.12));
     P bridge=mix(origin,e,.569)+polar(tangent+pi*.5,r(-.21,.19)*s);
     C k=r.pick({ink,0x428da3,0x88c3c4,foam,paper});
     sweep(origin,bridge,mix(e,bridge,.383),e,.021+.018*l/3.,k,.89);
    }else{
     double len=r(.031,.31)*size;
     drop(origin,tangent,len,r(.006,.027),l%3?foam:aqua,ink,r(.5,1.));
    }
   }
  }
 }
 void cap()const{
  if(right<-11)return;
  // The fore-curl erupts at a different instant from the running froth.
  // These spurs are tied to successive places on the upper turning sheet.
  struct Knob {double x,root,angle,len,w,lift,fall;int rays;};
  Knob great[]={
   {-6.851, .076,-1.01,1.26,.125,.21,.24,3},
   {-4.151, .092,-1.31,.89,.167,.25,.31,2},
   {-3.76, -.04,-.976,1.40,.136,.336,.11,3},
   {-2.07, .057,-.97,1.22,.166,.38,.24,4},
   {-1.482,.02,-.56,1.17,.211,.26,.26,3},
   {-.715,.011,-.92,1.526,.162,.353,.029,5},
   {.044,.061,-.71,1.41,.241,.25,.39,4},
   {.795, .07,-.52,2.217,.142,.42,.231,5},
   {1.33,.1,-.29,2.16,.187,.38,.126,4},
   {1.937,.106,-.11,2.51,.187,.348,.195,6},
   {2.185,.075,.038,1.907,.23,.334,.19,4},
   {2.39,.079,.113,2.548,.151,.52,.265,6},
   {2.668,.064,.101,1.958,.21,.312,.40,5},
   {2.95,.045,.30,2.02,.124,.283,.39,5},
   {3.318,.058,.264,2.547,.166,.258,.484,5},
   {3.44,.106,.59,2.37,.171,.388,.34,4},
   {3.852,.133,.608,2.12,.13,.273,.42,5},
   {4.103,.146,.686,2.426,.163,.318,.438,5},
   {4.307,.137,.911,2.08,.127,.373,.22,5},
   {4.366,.129,1.13,2.071,.123,.341,.584,5},
   {4.611,.14,1.163,1.923,.177,.214,.468,6},
   {4.64,.147,1.278,1.557,.152,.122,.742,3},
   {4.838,.104,1.917,1.16,.15,.21,.247,4}
  };
  for(int pass=1;pass<=3;pass++){
  int i=-1;for(auto h:great){
   i++;if(h.x<left-4.8||h.x>right+1.8)continue;
   Rand r(14373+211*i+71*w.order);
   double t=w.t,theta=2.98*t+h.x*-.83+3.11*w.order;
   double pulse=.855+.171*sin(theta)+.088*cos(6.11*t+3.611*i);
   double l=h.len*pulse*(.977+.14*cos(i*10.544));
   double x=h.x+.165*sin(theta-.471);
   P root=edge(min(x,4.86),h.root);
   double angle=h.angle+(w.twist-.51)*.29+.092*cos(theta+2.);
   if(w.order==2){angle+=.09*sin(4.932*i);l*=.871+.17*cos(9.64*i);}
   double fall=h.fall+.152*sin(theta+1.11);
   digit(root,angle,l,h.w/(.73+.26*pulse),h.lift,fall,692+i,t,h.rays,foam,1.,pass);
   if(pass!=3)continue;
   // A line of pearls is hurled beyond each wax-white finger.
   for(int j=0;j<13;j++){
    double life=r(.623,1.476);
    double u=fra(t/life+r.next());
    double span=r(.41,1.23)*l;
    double heading=angle+r(-.91,.52)+.173*sin(theta+u);
    double down=fall+u*r(.38,.83);
    double vel=r(.48,1.59);
    P a=root+dog::rotate({span*(1+u*vel),span*(mix(-h.lift*.58,fall*.7,u)+u*down)},heading);
    double radius=r(.009,.052)*(j%6==0?1.66:.77)*rise(0,.11,.81,1,u);
    double l0=r(1.11,3.671)*radius;
    drop(a,heading+std::atan2(down,vel),l0,radius,foam,ink,.94);
   }
  }
 }
 }
 void lace()const{
  int begin=max(-64,int(floor(left*3))-4),end=min(14,int(ceil(right*3))+4);
  for(int j=begin;j<=end;j++){
   Rand q0(9973+97*j+w.order);
   double x=j/3.+.095*sin(w.t*3.41+j*.64)+q0(-.12,.08);
   double s=strength(x);
   int n=q0.i(3)+3;
   for(int i=0;i<n;i++){
    Rand r(q0.seed+i*1471);
    double a=x+r(-.17,.218);
    if(a>4.83)continue;
    double h=s*r(.22,.78),der=rad(edge(a+.018)-edge(a-.018));
    double pitch=.137*sin(w.t*4.9+j);
    P p=edge(a,h);
    double len=s*r(.47,1.74);
    P tip=p+polar(der+.08+pitch,len);
    P mid=mix(p,tip,.44)+polar(der+1.57,s*r(-.13,.26));
    if(i==0){
     P q=edge(a,.1*h);
     double k=der+r(.59,1.385)+.169*cos(w.t*4.17+j);
     digit(q,k,len*.81,.136,r(.115,.334),r(.08,.31),215+j*407,w.t,r.i(3),r.pick({0xbfd8c9,0xecefd5,foam}));
    }else if(i==1){
     sweep(p,mid,mix(mid,tip,.4),tip,s*.156,0x387690,.94);
     sweep(p,mid,mix(mid,tip,.63),tip,s*.057,ink,.84);
    }else{
     C colour=i%2?0x80b4b9:0xc7ded1;
     sweep(p,mid,mid,tip,s*r(.035,.235),colour,.89);
     for(int l=0;l<4;l++){
      P mark=bez(p,mid,mid,tip,r.next())+polar(r(0,tau),r(.006,.083));
      double z=r(.009,.031);
      oval(mark,z*r(.872,1.6),z,l%3?foam:0x32728d,r(.59,1.));
     }
    }
   }
  }
 }
 void leeward()const{
  if(right<-3.96||left>11.2)return;
  Rand r(677+w.order);
  for(int i=0;i<156;i++){
   double x=r(-2.116,4.81),root=w.top(x);
   double a=r(.63,2.43),s=r(.25,1.12);
   double height=r(.44,4.11);
   double u=fra(w.t/s+r.next()),k=rise(0,.13,.7,1,u);
   P p={x+u*a*.6+u*u*.42,root+2.24+u*u*height};
   double size=r(.006,.032)*k;
   drop(p,std::atan2(2*u*height,.6*a+.84*u),size*r(1.,4.),size,r.i(5)==3?aqua:foam,ink,.97*k);
  }
 }
};
inline void breaker(const Lens&v,int i,bool near=false){
 Breaker w(i,v.t);Cap f(w,v);
 if(f.outside())return;
 v.begin();move(w.px,w.py);scale(w.wide,w.high);
 if(!near){
  f.leeward();
  Plank mesh(w);mesh.veining();mesh.patterned(.167,.89,175,.185,1296+i);
  f.trace();f.cap();f.lace();
 }else f.trace(true);
 restore();
}
} // tide
