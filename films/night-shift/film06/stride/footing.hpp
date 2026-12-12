#pragma once
#include "cinder.hpp"
namespace plate {
inline void crack(const Lens& L,double cx,double z,double length,double dir,int seed,double width,int depth){
 vector<V> path;
 double X=cx,Z=z;
 V first=L.world(X,Z);
 if(first.x<-L.m*(length+1.2)||first.x>2000.+L.m*(length+1.2))return;
 path.push_back(first);
 for(int i=1;i<=32;i++){
  int id=seed+i*131;
  double step=length*(.013+.039*u(id,17));
  double angle=dir+.614*sym(id,1)+.24*sym(id,2)+.53*sin(i*.28+1.3);
  X+=step*cos(angle);Z+=step*sin(angle);
  V a=L.world(X,Z);
  if((i==13||i==24)&&depth>0){
   crack(L,X,Z,length*(.23+.22*u(id,7)),angle+(i==13?1.36:-1.28),id+7,width*.58,depth-1);
  }
  path.push_back(a);
 }
 vector<V> l,r;
 for(int i=0;i<=32;i++){
  V p=path[i],n=(path[min(32,i+1)]-path[max(0,i-1)]).norm().perp();
  double shoulder=(.51+.72*u(seed,413+i))*(depth<2?1.-i/32.:sin(PI*i/32.));
  double width0=width*(.03+shoulder);
  l.push_back(p+n*(width0*.81));r.push_back(p-n*(width0*.48));
  if(i==0||i>=31||u(seed,817+i)>.68)continue;
  V a=path[i-1],b=path[i+1];
  double w=width*(.45+1.1*u(seed,61+i));
  poly({mid(a,p),p-n*w*1.62,p+V{.34*w,.65*w},mid(p,b,.67)},0x2c1c3c,.96);
  if(i%2==0){
    V q=p+n*(width0*2.83);
    poly({q,q+V{.81*w,-.7*w},q+V{1.5*w,.03*w},q+V{w*.73,w*.31}},0x56223e,.87);
    seg(q+V{0,-w*.17},q+V{.82*w,-.73*w},w*.21,0xff9660,.76);
  }
 }
 line(l,max(.47,width*.39),0xfc7652,.71);
 l.insert(l.end(),r.rbegin(),r.rend());poly(l,0x211936);
}
inline void flint(V p,double w,int id,Ink dark,Ink top){
 double h=w*(.48+.37*u(id,4)),c=u(id,9);
 poly({p+V{-w*.61,-h*.13},p+V{-w*.35,-h},p+V{.28*w,-h*.8},p+V{.51*w,-h*.38},p+V{.39*w,.11*h},p+V{-.24*w,.19*h}},dark);
 poly({p+V{-w*.36,-h},p+V{w*.25,-h*.82},p+V{w*.46,-h*.39},p+V{-.14*w,h*(-.62+.21*c)}},top);
}
inline void brokenStripe(const Lens&L,double d,double thick,int seed,Ink chalk){
 int a=floor(L.X)-5,b=ceil(L.X)+5;
 auto point=[&](double x,double v,int side){
  return L.world(x,v+.012*jitter(39.*x,seed)+.004*nois(x*165,side+seed));
 };
 for(int j=a;j<=b;j++){
  if(j%3==1)continue;
  double l=j+.003,r=j+1.01;
  vector<V> v;
  for(int i=0;i<=66;i++)v.push_back(point(lerp(l,r,i/66.),d,12));
  for(int i=66;i>=0;i--)v.push_back(point(lerp(l,r,i/66.),d-thick,3));
  poly(v,chalk);
  save();path(v);clip();
  for(int i=0;i<84;i++){
   int z=3287*j+i*179+seed;
   auto p=L.world(j+u(z),d-thick*u(z,8));
   double w=1+u(z,9)*22;
   poly({p,p+V{2*w,-w*.31},p+V{.49*w,w*.1},p+V{-w*.34,w*.09}},pick({0x913451,0x3e2853,0xffac6a},z),.38+.42*u(z,39));
  }
  restore();
 }
}
inline void pool(const Lens& L,double X,double z,int id,const actor::Pose& p,double start){
 auto middle=L.world(X,z);
 if(middle.x<-975||middle.x>2975)return;
 double age=film-start;
 bool bent=start>34.;
 vector<V> shape;
 for(int j=0;j<175;j++){
  double a=j*2*PI/175.;
  double r=1+.08*sin(4*a+id)+.118*nois(2.9*a,id)+.041*sym(17+j,id)+.037*sin(23*a+id);
  double dx=(bent?.375:.486)*cos(a),dd=(bent?.182:.235)*sin(a);
  shape.push_back(L.world(X+r*dx+.054*sin(a),z+r*dd));
 }
 poly(shape,0x1a1b3e);save();path(shape);clip();
 for(int i=0;i<6;i++){
  Ink colors[]={0x211d41,0x48275c,0x8a3462,0xf36050,0xff8555,0x7f3058};
  lane(L,z+.3-i*.094,.115,colors[i],.94);
 }
 for(int i=0;i<18;i++){
  double x=X+sym(id,i)*.456,d=z+.06+.156*sym(id+27,i);
  double h=.025+.119*u(i,id);
  poly({L.world(x,z+.42),L.world(x+h,z+.42),L.world(x+h-.057,d),L.world(x-.056,d)},i%3==0?0x242041:0x341c48,.79);
 }
 // Reflected shoe and leg break across the light from the viaduct.
 save();L.set();skew(1.,0,.085,-.38,0,0);ink(0x1d1733);actor::paint(g,p,1);restore();
 for(int i=0;i<43;i++){
  double x=X+sym(id,i)*.52,d=z+.259*sym(id+5,i);
  V a=L.world(x,d),b=a+L.right()*(9+98*u(id+4,i));
  seg(a,b,.70+u(id+71,i)*2.93,pick({0xf76f69,0xffb269,0xff774d,0x291439},i),.86);
 }
 for(int j=0;j<5;j++){
  double t=age-.033*j;
  if(t<=0||t>.47)continue;
  double R=.415*pow(t/.47,.69),power=1.-E(.22,.47,t);
  for(int k=0;k<5;k++){
   double s=k*PI*.4+.91*sym(id,j),e=s+.45+.83*u(id+j,k);
   vector<V> v;
   for(int n=0;n<=21;n++){
    double a=lerp(s,e,n/21.),r=R+.0035*sin(5*a+id)+.0035*nois(a*5,id);
    v.push_back(L.world(X-.021+cos(a)*r,z+sin(a)*r*.647));
   }
   line(v,j%2?.91:2.05,j%2?0x2b1b41:0xffde89,.85*power);
  }
 }
 restore();
 line(shape,1.08,0xff9359,.69);
 for(int i=0;i<84;i++){
  if(i%7==0)continue;
  V v=shape[i*2];
  double s=u(id,i)*17;
  seg(v,v+L.right()*s,i%4?1.14:2.2,i%3?0x662645:0xffb464,.91);
 }
}
inline void rebound(const Lens& L){
 for(auto& event:actor::motion::contacts()){
   double a=film-event.t;
   if(event.t<29.5||event.t>36.1||a<0||a>.56)continue;
   auto q=actor::sample("gauze",event.t-30.);
   double x=q.x+q.heel[event.foot].x;
   bool splash=abs(event.t-31.946)<.01||abs(event.t-34.805)<.01;
   int seed=int(event.t*1000);
   if(!splash&&u(seed,90)<.27)continue;
   int count=splash?46:6;
   for(int i=0;i<count;i++){
    int id=seed*17+i*295;
    double k=a-u(id,17)*.071;if(k<0)continue;
    double speed=(.28+1.18*u(id,98))*(splash?1.1:.78);
    double dx=(-1.12+.43*sym(id,7))*(.17+1.41*u(id,8));
    if(i==0||(splash&&i%6==1))dx=.79+.63*u(id,5);
    double z=(u(id,23)-.5)*(.084+.74*k);
    double h=speed*k-4.905*k*k;
    if(h<0){
     double r=2*speed/9.81,after=k-r;
     h=max(0.,.41*speed*after-4.905*after*after);
     if(after>.083||splash)continue;
    }
    V pt=L.world(x+.007+dx*k,z,h);
    double w=(splash?1.45:2.8)+u(id,67)*(splash?6.5:10.);
    if(splash){
     V end=pt+V{dx*6,-(speed-9.81*k)*8};
     seg(pt,end,w*.69,i%3==0?paper:corn);
     disc(end,w*.31,paper);
    }else{
      V contact=L.world(x+.007+dx*k-.16*h,z+.39*h);
      oval(contact,.62*w,.17*w,night,.66);
      flint(pt,w,id,night,0xf88653);
    }
   }
 }
}
inline void gauze(){
 auto p=actor::sample(scene,sec);
 double m=1109.+85*E(.2,5.5,sec);
 double x=961.+76*sin(1.06*sec-.45)+17*sin(sec*2.29);
 double y=823.+14*sin(2.15*sec)-17*E(3.8,6.,sec);
 Lens L{{x,y},m,-.033,p.x,.291,7.2,-.28};
 flood(0x48224b);
 lane(L,4.75,1.06,0x24204b);
 lane(L,3.69,.23,0x71305a);
 lane(L,3.48,.56,0x883350);
 lane(L,2.93,.87,0x9e3855);
 lane(L,2.08,.78,0xbd3e49);
 lane(L,1.35,1.49,0x97354c);
 lane(L,.48,.86,0x743149);
 for(int i=-5;i<=22;i++){
  int seed=1771*i+453;
  auto p=L.world(i+.6,1.);
  if(p.x< -2600||p.x>4300)continue;
  for(int j=0;j<39;j++){
   int v=seed*27+j*227;
   double x=i+u(v,33),z=-1.+5.9*u(v,4);
   auto a=L.world(x,z),b=L.world(x+u(v,1)*.716,z+.047*sym(v,9));
   brush(a,b,3.2+21*u(v,66),v,pick({0x652951,0xd84a4d,0xff8652,0x322353},v),.34);
  }
  if(i%4==0){
   poly({L.world(i-.91,-.9),L.world(i+.03,-.9),L.world(i+1.24,4.),L.world(i+.64,4.)},0x391d42,.42);
  }
 }
 brokenStripe(L,1.41,.162,33,0xffb675);
 brokenStripe(L,-.409,.063,13,0xf4815d);
 for(int j=int(floor(p.x))-4;j<int(p.x)+5;j++){
  int k=j*841+4;
  crack(L,j+.85*sym(k),1.56+sym(k,41),.64+u(k,21)*1.5,1.92+sym(k,13),k,2+4*u(k,66),2);
  for(int i=0;i<195;i++){
   int id=k*91+179*i;
   double x=j+u(id),z=-.95+5.24*u(id,17);
   auto a=L.world(x,z);
   if(a.x< -30||a.x>2030||a.y< -10||a.y>1010)continue;
   double w=.67+sq(u(id,5))*7.46;
   flint(a,w,id,pick({0x371e3c,0x692848,0x54254a,0x912d45},id),pick({0xe9524d,0xf77656,0xa03d58,0xff9b5c},id));
  }
 }
 for(double T:{31.946,34.805}){
  auto q=actor::sample("gauze",T-30.);int foot=T<33?1:0;
  pool(L,q.x+q.heel[foot].x+.052,-.036,int(T*51),p,T);
 }
 L.shade(p,1.362,.158,0x2b183d);
 L.draw(p,0);
 rebound(L);
}
}
