#pragma once
#include "bokashi.hpp"
#include "shallows.hpp"
namespace tide {
inline P flip(const Lens&v,P p,double sy){
 P a={v.x,v.y};P q=dog::rotate(p-a,-v.angle);
 return a+dog::rotate({q.x,-sy*q.y},v.angle);
}
inline void mirror(Sheet& image,const Lens&v,const Pose&p){
 if(v.t<15.09)return;
 const int w=image.w,h=image.h;
 const float z=w/1920.f;
 double depth=.741+.068*smooth(15.6,17.45,v.t)-.071*smooth(18.91,19.74,v.t);
 Mat film;
 {
  Sheet m(w,h);
  move(v.x,v.y);turn(v.angle);scale(1.,-depth);turn(-v.angle);move(-v.x,-v.y);
  dogPaint(v,p);
  film=std::move(m.px);
 }
 P red=flip(v,p.ball,depth);
 const Dust& n=dust();
 int first=max(0,int((v.y-63.)*z)),last=min(h,int((v.y+v.g*1.5)*z)+5);
 int left=max(0,int((v.x-1.5*v.g-167.)*z)),right=min(w,int((v.x+2.6*v.g+89.)*z));
 float x0=static_cast<float>(v.follow.x*62.-v.x*.264),t=v.t;
 for(int j=first;j<last;j++){
  float y=(j+.5f)/z;
  float u=n(y*.211f+t*.723f,51.893f);
  float wind=n(.071f*y-t*.831f,88.74f);
  float column=v.y+(left/z-v.x)*std::tan(v.angle);
  float step=std::tan(v.angle)/z;
  for(int i=left;i<right;i++,column+=step){
   float dist=y-column;
   if(dist< -2.f)continue;
   float x=(i+.5f)/z;
   float wet=cap01((dist+1.f)/(v.g*.927f));
   float ridge=n(.0053f*(x+x0),.149f*y+1.731f*t);
   float net=n(.0112f*(x+x0),.53f*y+.531f*t);
   float swell=n(.0021f*(x+x0),.061f*y-.712f*t);
   float bend=n(.0043f*x+88.7f,.21f*y-.071f*t);
   float magn=std::min(1.44f,dist*.0091f)*(.36f+.64f*wet);
   float dx=(1.062f+23.14f*magn)*(u*.57f+wind*.76f+ridge*.81f+net*.58f+swell*.75f);
   float dy=(.34f+7.89f*magn)*(bend+.61f*net+.32f*swell);
   int a=(int)std::round(i+dx*z),b=(int)std::round(j+dy*z);
   if(a<0||b<0||a>=w||b>=h)continue;
   const Byte* q=film.data()+4*(b*w+a);
   if(q[3]<3)continue;
   Byte* target=image.px.data()+4*(j*w+i);
   float spot=cap01((net+.41f*u+.27f*ridge-.391f)*2.63f);
   float fade=(.87f-.29f*wet)*(.96f-.77f*spot)*(1.f+.09f*wind+.048f*swell);
   float luminous=q[0]>q[1]+60?.086f:.0f;
   fade=cap01(fade+luminous);
   float amount=(q[3]/255.f)*fade;
   // Amber sand and reflected indigo, with a reserve for the signal red.
   for(int k=0;k<3;k++){
    float tone=q[k]*(k==0?.814f:k==1?.807f:.762f)*fade;
    tone+=amount*(k==0?12.f:k==1?29.f:44.f);
    if(luminous>0.)tone=(q[k]*.92f)*fade+amount*(k==0?14.f:k==1?23.f:17.f);
    target[k]=byte(tone+(1.f-amount)*target[k]);
   }
  }
 }
 // A broken wink from the ball reaches the picture just before his nose.
 double glint=1.-smooth(16.1,17.7,v.t);
 if(red.y<1183.&&red.x<2206.){
  // The first glints run substantially wider than the reflection.
  double herald=rise(15.257,15.43,15.624,15.97,v.t);
  if(herald>.001){
   for(int i=0;i<19;i++){
    Rand q(i*646+5271);
    double reach=p.radius*q(5.64,10.87);
    double pulse=.61+.39*sin(23.1*v.t+i*1.78);
    double y=red.y+p.radius*q(-.411,.463)+.91*sin(v.t*19.417+i);
    P c={red.x-reach*(.88+.12*pulse),y};
    P d={red.x+p.radius*q(-.443,.31),y+q(-3.17,3.74)};
    nick(c,d,q(.83,3.17),i%4==0?0xffc462:i%3==1?0xf83a1f:0xec5a23,herald*pulse*.89,q(-1.62,2.12));
   }
  }
  Rand r(1289);
  for(int j=0;j<29;j++){
   double y=red.y+p.radius*r(-.738,.94);
   double pulse=.51+.49*sin(v.t*19.+j*1.72);
   double dx=(1.+glint*3.23)*p.radius*r(.31,1.49)*(.83+.17*pulse);
   double dd=r(-.35,.56)*dx;
   P a={red.x-dx-dd,y};
   P b={red.x+dx*.71-dd,y+r(-1.67,1.97)};
   C k=r.pick({0xea5623,0xc33925,0xf4883b,0xffb451,0xdf5027,0xf8d58d});
   nick(a,b,r(.71,3.51),k,r(.56,.98)*pulse,.92);
  }
 }
}
inline void print(P p,int which,double age,double gain){
 int face=which%2?-1:1;
 at(p+P{0.,face*.011},.0123*face);
 C color=age<.17?0x6e6e67:0x766f5d;
 double side=which<2?1.:.94;
 double wet=1.-smooth(.04,1.341,age);
 oval({0.,0.},.141,.0231,0xa98964,.46*gain);
 oval({.031,0.},.046*side,.013,0x614c46,.82*gain);
 M(.072,.007);Q(.008,.02,-.014,.004);Q(.001,-.021,.047,-.011);L(.067,-.004);close();fill(color,.8*gain);
 for(int j=0;j<4;j++){
  double y=(j-1.5)*.009,z=sq(j-1.5);
  P c={-.026-.021*(2.2-z),y};
  oval(c,.019,.0057,color,.88*gain);
  nick(c+P{.018,.002},c+P{-.008,.006},.004,0xffdda4,.75*gain);
 }
 nick({-.116,.011},{.106,.009},.008,0xffdea0,gain*(.53+.47*wet),.012);
 restore();
}
inline void shoreSteps(const Lens&v,const Pose&p,bool front){
 if(v.t<15.20)return;
 double t=v.t;
 v.begin();
 int j=0;
 for(auto&track:prints().path){
  int k=0;
  for(auto&mark:track){
   k++;double age=t-mark.a;
   if(age<0||age>3.38)continue;
   P q={mark.x,0.};P screen=v.map(q);
   if(screen.x< -306.||screen.x>2290.)continue;
   double u=rise(0,.021,.58,3.31,age);
   if(!front){
    print(q,j,age,u);
    double touch=(1.-smooth(.136,.54,age));
    if(touch>.001){
     double spread=.084+.53*age;
     ring(q,spread,touch*.823,0xffe0ab,0x485756,.91);
     if(age>.071)ring(q,spread-.079,.63*touch,foam,ink,.81);
    }
    if(t>mark.b&&t-mark.b<.44){
     double dt=t-mark.b;
     ring(q,.081+dt*.69,(1.-smooth(.196,.434,dt))*.83,0xffe3a9,0x664d41,.841);
    }
   }
   if(front&&age<.35){
    unsigned seed=163748+731*j+34*k;
    double z=1.-smooth(16.61,19.64,t);
    int count=11;
    for(int i=0;i<count;i++){
     Rand r(seed+271*i);
     double u0=r(.114,.291),f=age/u0;
     if(f>=1.)continue;
     double h=r(.038,.16)*(.21+.79*z),sz=r(.004,.012)*(.41+.59*z);
     double boost=r(-.10,.29);
     P a=q+P{boost*f,-4*h*f*(1-f)};
     if(age>.001){
      double angle=std::atan2(4*h*(2*f-1.),boost);
      drop(a,angle,r(.94,2.78)*sz,sz,foam,0x375463,rise(.0,.12,.87,1.,f)*.95);
     }
    }
   }
  }
  j++;
 }
 if(!front){
  for(int k=0;k<4;k++){
   P u=v.inv(p.paw[k]);double near=1.-smooth(.023,.258,-u.y);
   double width=.174-.061*near;
   oval({u.x,.0004},width,.016,0x392d34,.78*near);
   oval({u.x-.017,.0037},width*.697,.011,0x2d3445,.689*near);
   nick({u.x-.127,.016},{u.x+.115,.013},.009,0xb29572,.79*near);
  }
 }
 restore();
}
inline void shakeTrail(const Lens&v,const Pose&p){
 if(v.t<15.11)return;
 double t=v.t;
 v.begin();
 // A few heavier beads fall off during the first three damp strides.
 // The last ones merge into the continuously clocked drops across the cut.
 int lower=static_cast<int>(std::floor(37.*max(15.14,t-1.11)));
 int upper=static_cast<int>(std::floor(37.*min(t,18.91)));
 for(int i=lower;i<=upper;i++){
  double birth=i/37.,age=t-birth;
  Lens start(birth);
  auto m=actor(start);
  Rand r(i*2917+39);
  int part=r.i(8);
  P a=part==0?m.hip:part==1?m.collar:part==2?m.elbow[1]:part==3?m.jaw:part==4?m.ear[0]:
     part==5?m.tailTip:mix(m.shoulder,m.hip,r.next());
  P w=start.inv(a);
  if(part>5)w.y+=r(.091,.211);
  w.x+=r(-.058,.044);
  double vx=(returnX(birth+.001)-returnX(birth-.001))*500.;
  double vel=vx*r(.41,.872)+r(-.16,.31),vy=r(-.61,.83);
  double radius=r(.008,.026)*(1.-smooth(17.31,19.14,birth));
  double impact=(-vy+sqrt(max(0.,vy*vy-4*5.7*w.y)))/(2*5.7);
  double age0=min(age,impact);
  P point=w+P{age0*vel,age0*(vy+5.7*age0)};
  if(age<impact)drop(point,std::atan2(vy+11.4*age,vel),radius*r(1.3,3.1),radius,0xe7f3df,0x2e5471,.98);
  else if(age-impact<.27){
   double q=age-impact;point.y=.011;
   ring(point,.015+.39*q,(1.-smooth(.071,.264,q))*.85,0xffe6ad,0x766252,.571);
  }
 }
 restore();
 auto dripping=spray::beads(p,t+66.);
 for(auto q:dripping){
  double len=q.radius*(1.171+.514*min(4.8,q.velocity.len()/v.g));
  double glaze=smooth(15.129,16.538,t);
  P tip=q.centre-q.velocity.unit()*len;
  double trail=q.radius*rise(.46,1.89,3.64,5.41,q.velocity.len()/v.g);
  if(trail>.049){
   nick(tip-q.velocity.unit()*(trail*1.71),q.centre,trail*.411,0x2a5a6d,.87*glaze);
   nick(tip-q.velocity.unit()*(trail*1.44),q.centre,trail*.211,0xf9fff4,.98*glaze);
  }
  drop(q.centre,rad(q.velocity),len,q.radius,0xeef9dd,0x0c3052,.99*glaze);
  if(q.radius>1.37){
   disk(q.centre+P{-.33*q.radius,-.29*q.radius},.31*q.radius,white);
   nick(q.centre+P{.561*q.radius,-.83*q.radius},q.centre+P{.61*q.radius,.71*q.radius},.294*q.radius,0x3a88a0,.87,.41*q.radius);
  }
 }
}
} // tide
