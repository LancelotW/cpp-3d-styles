// The Merry Axis. A four-ink print with a trick centre.
// Camera and registration use the cinematographer's 1920 by 1080 gate. The
// canvas begins at the ground line below the dog's front shoulders.
#include "../dog/dog.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <cmath>
#include <array>
#include <vector>
using dog::P;
using dog::Move;
using std::pow;
using std::sin;
using std::cos;
using std::max;
using std::min;
using std::abs;
using uint=unsigned;
using u8=unsigned char;
constexpr double pi=3.14159265358979323846, tau=2*pi;
constexpr uint jet=0x161924,navy=0x203B67,blue=0x104DAC,
  ivory=0xF3E7C9,cream=0xFFF4D8,pumpkin=0xEBA119,orange=0xEA531B,
  scarlet=0xe82914,wine=0x921B1F,peach=0xe4b7a0;
constexpr double G=288, roll=2754.,radius=G*.1175;
inline uint hash1(uint q){q^=q>>16;q*=0x7feb352du;q^=q>>15;q*=0x846ca68bu;return q^(q>>16);}
inline double rn(uint q){return double(hash1(q)>>8)/16777216.;}
inline double sat(double x){return std::clamp(x,0.,1.);}
inline double ease(double a,double b,double x){double z=sat((x-a)/(b-a));return z*z*(3.-2.*z);}
inline double peak(double at,double width,double x){double u=(x-at)/width;return exp(-u*u);}
inline double window(double a,double b,double c,double d,double t){return ease(a,b,t)*(1-ease(c,d,t));}
inline double mix(double a,double b,double t){return a+(b-a)*t;}
inline P mix(P a,P b,double t){return a+(b-a)*t;}
inline P pol(double r,double a){return {r*cos(a),r*sin(a)};}
double brake(double a,double b,double t){double u=sat((t-a)/(b-a));return min(t,a)+(b-a)*u*(1.-u*u*(1.-.5*u));}
double scroll(double t){return roll*(brake(2.42,3.23,t)+t-brake(6.52,7.28,t));}
struct Artist{
 CGContextRef g;double t,S;int fr;P b;
 void save(){CGContextSaveGState(g);}
 void restore(){CGContextRestoreGState(g);}
 void shift(P p){CGContextTranslateCTM(g,p.x,p.y);}
 void turn(double a){CGContextRotateCTM(g,a);}
 void lens(double z){CGContextScaleCTM(g,z,z);}
 void colour(uint c,double a=1){CGContextSetRGBFillColor(g,(c>>16)/255.,(c>>8&255)/255.,(c&255)/255.,a);}
 void box(double x,double y,double w,double h,uint c,double a=1){colour(c,a);CGContextFillRect(g,CGRectMake(x,y,w,h));}
 void disc(P p,double r,uint c,double a=1){if(r<=0)return;colour(c,a);CGContextFillEllipseInRect(g,CGRectMake(p.x-r,p.y-r,2*r,2*r));}
 void pen(uint c,double w,double a){CGContextSetLineWidth(g,w);CGContextSetRGBStrokeColor(g,(c>>16)/255.,(c>>8&255)/255.,(c&255)/255.,a);}
 void beam(P p,P q,double w,uint c,double a=1){pen(c,w,a);CGContextBeginPath(g);CGContextMoveToPoint(g,p.x,p.y);CGContextAddLineToPoint(g,q.x,q.y);CGContextStrokePath(g);}
 void arc(P p,double r,double u,double v,double w,uint c,double a=1){if(r<=.01||w<=0)return;pen(c,w,a);CGContextBeginPath(g);CGContextAddArc(g,p.x,p.y,r,u,v,false);CGContextStrokePath(g);}
 void ring(P p,double r,double w,uint c,double a=1){arc(p,r,0,tau,w,c,a);}
 void wedge(P p,P q,P r,uint c,double a=1){colour(c,a);CGContextBeginPath(g);CGContextMoveToPoint(g,p.x,p.y);CGContextAddLineToPoint(g,q.x,q.y);CGContextAddLineToPoint(g,r.x,r.y);CGContextClosePath(g);CGContextFillPath(g);}
 void hatches(double x,double y,double w,double h,double step,double penWidth,uint c,double a=1){
  save();shift({x,y});CGContextClipToRect(g,CGRectMake(0.,0.,w,h));pen(c,penWidth,a);CGContextBeginPath(g);
  for(double i=0;i<w+h;i+=step){CGContextMoveToPoint(g,i,0);CGContextAddLineToPoint(g,i-h,h);}
  CGContextStrokePath(g);restore();
 }
 // Registration cross. Inside each is a smaller knocked-out cross.
 void mark(P p,double r,uint c){
  beam({p.x-r,p.y},{p.x+r,p.y},r*.22,c);beam({p.x,p.y-r},{p.x,p.y+r},r*.22,c);
  ring(p,r*.67,r*.076,c);disc(p,r*.115,ivory);
 }
 void rayFan(P p,double r,double u,double spread,int n,uint c){
  for(int j=0;j<n;++j){double a=u+spread*j/n,b=a+spread*.54/n;wedge(p,p+pol(r,a),p+pol(r,b),c);}
 }
 void burst(P p,int n,double r,double extent,double alpha,uint ink){
  if(alpha<=.005)return;
  for(int j=0;j<n;++j){double q=j*tau/n+.22;
   double f=rn(j+2384);beam(p+pol(r,q),p+pol(r+extent*(.34+f*.66),q),j%4?4.4:11.,ink,alpha);
   if(j%3==1)disc(p+pol(r+extent*(.42+f*.66)+34,q),9,jet,alpha);}
 }
 void spine(double x,double y,double a,double l,double w,uint col,int i){
  save();shift({x,y});turn(a);box(-l*.28,0,l,w,col);
  if(i%2)hatches(-l*.34,w+10,l*.69,w*.76,9.,4.,jet,.8);
  box(-l*.39,-9,l*1.14,3.,jet);
  double m=l*.25;
  for(int j=0;j<43;j++)box(-m+j*l/68.,-4,j%7?2.:4.,(j%7?12:24),j%8==4?scarlet:cream,.74);
  disc({0,0},w*.69,jet);disc({0,0},w*.36,ivory);disc({0,0},w*.18,scarlet);restore();
 }
 // Distant flatbed. Forms run on separate carriages, giving the flat
 // print a depth which the dog can rip through as he goes round the axis.
 void flatbed(double theta){
  box(-640,-640,3200,2360,ivory);
  save();shift({960,540});turn(.08*sin(t*.85)-.31*theta);
  double d=-S*.081;
  for(int k=-1;k<4;++k){
   double x=k*2520+d;if(abs(x)>3380)continue;
   save();shift({x,0});turn(-.29+.06*k);
   wedge({-1420,1200},{-790,-980},{300,-1280},0xdbcaa7,.58);
   wedge({-2520,1180},{-500,210},{1490,-1100},0xfffce7,.57);
   hatches(-280,-963,344,2460,10.0,1.6,jet,.22);
   box(498,-1060,107,2140,peach,.62);beam({461,-760},{462,1720},2,jet,.87);
   for(int i=0;i<5;i++)beam({-1570,-626.+18*i},{840,610.+18*i},i==0?4:1.,navy,.64);
   save();shift({-370.,-249.});turn(t*.19+k);
   for(int i=0;i<200;i++){
    double q=i*tau/200.;beam(pol(588+(i%10==0?33:9),q),pol(584,q),i%10==0?4:1.,jet,.52);}
   ring({},586,1.4,jet);arc({},646,3.,4.5,23.,scarlet,.88);restore();
   for(int i=0;i<9;i++)mark({-1440.+353*i,-680.+149*i},6+(i%3)*4,jet);
   restore();
  }restore();
 }
 void mobiles(double z){
  double v=S*.245;
  int k=int(v/1520.);
  for(int j=k-3;j<=k+3;++j){
   double x=(j*1520.-v);if(abs(x)>(1800/z+1460))continue;
   uint seed=hash1(j*53+4137);
   double u=rn(seed)*tau, alt=j%2?1:-1;
   double y=-175+alt*(995+110*sin(t*.88+u));
   save();shift({x,y});turn(-.33*alt+.23*sin(t+u));
   uint hub=j%3?blue:jet;
   if(j%2){beam({-1418.,-350},{1425.,-350},26,pumpkin);beam({-1060.,-398},{1400.,-398},3,jet);}
   else {box(-1280,-680,2580,868,navy);hatches(-668,99,1148,196,11,4,cream,.8);}
   save();turn(t*(.74+.21*alt)+u);
   disc({},609,cream);disc({0,-1},603,hub);arc({},564,0.,4.1,52.,j%3?jet:pumpkin);
   arc({},591,3.96,5.5,19.,ivory);ring({},504,3,cream);
   for(int i=0;i<7;++i)ring({},457.-i*13.5,i%3?3:6,ivory,.94);
   disc({},359,cream);disc({},320,j%2?pumpkin:orange);
   rayFan({},310,0,2.9,21,jet);
   for(int i=0;i<14;++i){double p=i*tau/14;disc(pol(540,p),i%7?11:28,ivory);disc(pol(540,p),5,jet);}
   spine(-50,12,t*(-1.22)+u,1420,48,j%3?scarlet:blue,j);
   ring({},932,3,jet,.87);arc({},946,u,u+pi*.74,11,jet);disc(pol(949.,u+.82),34,jet);
   restore();
   spine(545,120,-.98+.29*sin(t*2.1+u),1980,132,(j%4)?pumpkin:blue,j+1);
   restore();
  }
 }
 // Tracks, trestles and off-cuts locked to the running surface.
 void bars(double z){
  int i=int(S/394);
  double gapL=scroll(8.30),gapR=scroll(8.95),pivot=scroll(2.42)+552;
  for(int k=i-int(4/z)-3;k<i+int(4/z)+6;k++){
   double w=k*394,x=w-S;int m=(k%12+12)%12;
   if(w+392>gapL&&w<gapR)continue;
   save();shift({x,0});
   uint col=(m%4==0)?jet:(m%2==1?navy:blue);
   double h=82+((m*182+15)%667);
   wedge({13,28},{158,h+680},{237,29},col);
   box(0,43,394,55,m%5==1?pumpkin:jet);
   box(22,61,320,6,ivory);disc({30,65},9,cream);disc({321,65},10,cream);
   if(m%2==0){wedge({307,36},{387,29},{733,526},orange);hatches(179,107,179,303,13,5,jet);}
   if(m%6==1){disc({100,300},195,jet);disc({100,300},156,pumpkin);mark({100,300},76,jet);}
   for(int a=0;a<4;++a){box(19+a*90,21,a?26:53,10,jet);box(76+a*90,21,6,10,jet);}
   restore();
  }
  if(gapL-S>-4000)box(-4000,0,4000+gapL-S,14,jet);
  if(gapR-S<4000)box(gapR-S,0,4000-gapR+S,14,jet);
  // CG treats a negative width rectangle as its reflection. Paint the hole cleanly.
  if(gapL-S<2950 && gapR-S>-2750){
   for(int i=0;i<12;i++){double y=52+i*73;double v=56+i*12;
    beam({gapL-S-v,y},{gapL-S+v*.14,y},6,jet);beam({gapR-S+v,y},{gapR-S-v*.14,y},6,jet);}
  }
  // The catapult sits on a triangular black foot.
  if(abs(pivot-S)<2800){
   double impulse=window(2.415,2.62,2.73,3.44,t);
   save();shift({pivot+555-S,16});turn(-.116*impulse);
   wedge({0,0},{-244,371},{252,371},jet);box(-620,-19,1550,47,scarlet);box(-597,-12,1496,7,cream);
   mark({},24,ivory);restore();
  }
 }

 // The prints have a pale slip edge and a charcoal accent. It stays with
 // the camera, even when the weight of the entire gallery tips sideways.
 dog::Pose terrier(){
  dog::Cue a=dog::chase(50.+t);a.x=a.y=0;
  a.phase=S/(4.25*G)+72.;
  dog::Cue c=a;
  c.move=Move::Sniff;c.u=.04+.60*window(4.18,5.00,5.97,6.39,t)
                +.082*peak(5.16,.113,t)+.092*peak(5.70,.102,t);
  c.pitch=-.37*peak(3.33,.39,t)+.18*peak(3.81,.25,t)+.10*c.u;
  c.ears=.83*peak(3.33,.48,t)+.82*peak(6.15,.28,t)-.8*peak(5.8,.22,t);
  c.gaze=.45*c.u-.63*peak(6.26,.27,t);
  c.blink=peak(3.72,.074,t)+peak(5.83,.064,t);
  c.mouth=.06+.38*window(3.22,3.53,3.73,4.12,t)+.69*peak(6.37,.17,t);
  c.wag=.19+.81*window(3.77,4.45,5.57,6.36,t);
  if(t<2.62)return dog::pose(a);
  if(t<3.22){
   dog::Cue d=a;d.move=Move::Duck;d.u=.9*peak(2.90,.27,t);
   return dog::blend(d,c,ease(2.69,3.22,t));
  }
  if(t<6.19)return dog::pose(c);
  a.phase=(t-16.)*2.25+108.-(t<7.28?(t-6.90-(S-scroll(4.))/(2754.))*2.25:0);
  if(t<6.46){
   auto d=c;d.move=Move::Bow;d.u=.62;
   return dog::blend(c,d,ease(6.19,6.46,t));
  }
  if(t<6.95){auto d=c;d.move=Move::Bow;d.u=.62;return dog::blend(d,a,ease(6.46,6.95,t));}
  if(t>=8.03&&t<9.23){
   auto d=a;d.move=Move::Leap;d.u=sat((t-8.12)/1.01);
   double u=sat((t-8.16)/.94167);
   a.y=d.y=-373*4*u*(1-u);a.angle=d.angle=-.185*(1-2*u)*sin(pi*u);
   d.tongue=.46;
   return dog::blend(a,d,window(8.035,8.21,9.05,9.21,t));
  }
  if(t>=9.26&&t<14.90){
   a.ears=.35*cos(t*7);a.tongue=.61+.14*sin(2*pi*t*2.25);a.wag=.6;
   a.lift=.06*sin(3.*t);a.gaze=-.2+.57*cos(t*8.1);
  }
  return dog::pose(a);
 }
 void printDog(const dog::Pose&p){
  auto art=dog::plates(p,dog::Style::Graphic);
  save();shift({6.0,6.});colour(wine,.82);dog::paint(g,art,true);restore();
  save();shift({-2.,-2.});colour(cream);dog::paint(g,art,true);restore();
  dog::paint(g,art);
 }
 void ball(P q,double impact=0){
  save();shift(q);CGContextScaleCTM(g,1+.33*impact,1-.33*impact);
  disc({4.2,3.6},radius+1.,jet);disc({-2.,-2.},radius+1.5,cream);disc({},radius,dog::red);
  restore();
 }
 // The great false ball. First it behaves just like the toy. Up close
 // it proves to be an iris of individually printed concentric rings.
 void axis(const dog::Pose& doggie,P H){
  if(t<2.40||t>8.3)return;
  double dt=t-2.42,omega=t*2.0;
  double up=ease(2.40,2.92,t);
  double theta=window(2.72,3.66,4.41,5.76,t);
  double push=peak(5.21,.13,t)+peak(5.79,.14,t);
  P center=H+P{(scroll(3.23)-S)*(t<5?1.:1.)+175*(1.-up)+18*push+109*theta,
   778*(1-up)-209*peak(2.94,.20,t)-47*peak(3.54,.122,t)+15*peak(3.19,.127,t)};
  double R=395.+18*peak(3.16,.12,t)-5*push;
  if(t>=4.25&&t<=6.18){
   double dy=doggie.nose.y-center.y;
   double contact=peak(5.167,.105,t)+peak(5.75,.105,t);
   double minX=doggie.nose.x+sqrt(std::max(0.,(R+24)*(R+24)-dy*dy));
   center.x=mix(center.x,minX+30*(1.-contact)-7.*contact,window(4.3,5.03,5.84,6.17,t));
   center.x=max(center.x,minX-7.);
  }
  double open=ease(5.94,6.66,t),raw=sat((t-5.92)/1.03);
  save();if(t<3.1){double ext=598*ease(2.69,3.09,t);CGContextClipToRect(g,CGRectMake(-3223,-3500,6700,3500+ext));}shift(center);turn(-.68+dt*.25+open*2.55);
  if(open<.76)disc({},R-4,jet,1.-ease(.05,.68,open));
  for(int j=0;j<9;j++){
   // Each rim divides into a wheeling triplet of arcs.
   double f=j/8.,rel=ease(5.96+.20*f,6.68-.15*f,t),rr=395.-22.-44*j;
   double fwd=rr+rel*(1540.+432*f)+388*raw*raw;
   if(rel<.012){
    ring({},rr,45,scarlet);
    arc({},rr+18,-.74-.055*j,1.27-1.64*f,1.4+6.5*f,0xb52017,.6);
   }else{
    for(int i=0;i<3;++i){
     double alpha=i*tau/3.+j*.031+omega*.077+rel*sin(j*1.6)*1.8;
     arc({},fwd,alpha+.29*rel,alpha+tau/3.-.12*rel,46-23*rel,i==1&&rel>.40?blue:scarlet);
    }
   }
  }
  if(open<.19){disc({},56.,scarlet);}
  double rr=R+9+2050*ease(5.98,7.12,t);
  arc({},rr,.05,4.3,16,jet);arc({},rr+19,-2.26,-.61,9,jet);
  arc({},rr+43,-1.19,.44,3.4,jet);arc({},rr+76,-1.37,1.62,2.4,navy);
  arc({},rr+134,-1.42,-1.05,34,pumpkin);
  for(int i=0;i<13;i++)disc(pol(rr+48,-1.45-.059*i),i%4?5.:10.,jet);
  restore();
  if(t>4.98&&t<6.){P p=doggie.nose+P{6,0};
   for(double o:{5.167,5.75}){double k=sat((t-o)/.20);
    if(t>=o&&k<1)burst(p,9,20+73*k,102*(1.-k),1.-k,jet);}}
 }
 void orbit(P q){
  // Short brush marks set back from the actual ball, no motion blur
  // on its contour or on the player's eyes.
  double a=window(.19,.63,2.56,2.85,t)+window(6.49,6.84,15.25,15.76,t);
  if(a<.005)return;
  for(int j=0;j<3;++j){
   double y=q.y+(j-1)*14;
   beam({q.x-51,y},{q.x-51-a*(159+45*sin(13*t+j*3)-j*33),y+j*3},j==1?5:2,j==1?wine:jet,.94*a);
  }
 }
 void leaps(P H){
  double squish=0;bool see=true;P q;
  auto fly=[&](double a,double d,double h,double x1,double x2){
   double u=sat((t-a)/(d-a));squish=peak(a,.034,t)+peak(d,.034,t);
   return P{mix(x1,x2,u),-radius-4*h*u*(1-u)+squish*radius*.32};
  };
  if(t<.84){
   P p=dog::matchBall(2,t)-P{831.,792.};
   squish=peak(.84,.036,t);
   q={p.x-233*t*t*ease(.28,.84,t),min(-radius,p.y)+squish*radius*.32};
  }else if(t<1.64)q=fly(.84,1.64,306,549,701);
  else if(t<2.42)q=fly(1.64,2.42,207,701,552);
  else if(t<2.92){
   double u=(t-2.42)/.50;
   q={mix(scroll(2.42)+552,scroll(3.23)+H.x,u)-S,
     mix(-radius,H.y,u)-4*371*u*(1-u)};
   see=t<2.83;squish=peak(2.42,.043,t);
  }else if(t<6.079)see=false;
  else if(t<6.96){double u=(t-6.079)/.881;
   q={mix(H.x,528,u),mix(H.y,-radius,u)-238*4*u*(1-u)};
  }
  else if(t<7.92)q=fly(6.96,7.92,318,528,596);
  else if(t<9.13)q=fly(7.92,9.13,630,596,734);
  else if(t<10.16)q=fly(9.13,10.16,353,734,582);
  else if(t<11.0)q=fly(10.16,11.,274,582,517);
  else if(t<11.83)q=fly(11.,11.83,225,517,624);
  else if(t<12.83)q=fly(11.83,12.83,468,624,688);
  else if(t<13.79)q=fly(12.83,13.79,360,688,607);
  else if(t<14.62)q=fly(13.79,14.62,305,607,536);
  else if(t<15.746)q=fly(14.62,15.746,389,536,446);
  else {q=dog::matchBall(3,t-16)-P{831,792};squish=peak(15.746,.029,t);q.y+=.3*radius*squish;}
  if(see){orbit(q);ball(q,squish);}
 }
 void score(){
  auto p=terrier();double Z=1-.28*window(.35,1.81,3.45,4.76,t)
     +.19*window(3.34,4.96,5.96,6.48,t)-.44*window(5.94,6.66,7.47,7.99,t)
     -.50*window(7.22,8.46,8.78,10.02,t)-.25*window(10.,11.07,12.87,13.94,t)
     +.29*window(13.12,13.97,14.63,15.68,t);
  double roll1=ease(7.27,9.48,t),roll2=ease(10.94,13.34,t);
  double theta=-.24*window(.23,1.72,2.14,3.36,t)+.076*peak(3.31,.26,t)
    +.069*window(3.62,4.81,5.92,6.43,t)
    -.11*window(6.26,6.91,7.14,7.75,t) +pi*(roll1+roll2)
    +.073*peak(9.46,.23,t)-.086*peak(13.41,.21,t)-.16*window(13.27,14.25,14.55,15.69,t);
  double look=129.-106*window(.22,1.84,2.41,3.3,t)+251*window(3.18,4.71,5.96,6.59,t)
    -92*window(7.11,8.42,12.54,13.45,t);
  double level=252+257*window(7.86,8.39,8.91,9.31,t)-108*window(.31,1.91,3.29,4.77,t)+30*window(4.68,5.35,6.,6.54,t)
    -42*window(6.66,7.76,12.26,13.33,t);
  flatbed(theta);
  save();shift({960.,540.});turn(theta);lens(Z);shift({-look,level});
  mobiles(Z);
  // Carriage. Knock out a pale region across the running strip. Two
  // travelling arrows, one for each foreleg, swoop in on the inversion.
  double punct=window(6.5,7.54,12.83,13.99,t);
  if(punct>0){
   beam({-3200,-203.},{3200,-203.},600+290*punct,cream,.41*punct);
   double flight=window(7.47,8.18,9.00,9.74,t);
   if(flight>0){
    P c{scroll(8.605)-S,-95};
    // At the gap a broad ivory moon moves out of register.
    // The void keeps the knitted tangle of feet legible over spinning disks.
    for(int i=0;i<6;i++)arc(c,1358+i*39.,-2.97,-1.90,4.,jet,flight);
    arc(c,1474.,-1.51,-.64,18.,scarlet,flight);
    disc(c,1310.,cream,.92*flight);
    ring(c,1318.,3.,jet,flight);
    for(int j=0;j<7;j++){
     P m=c+pol(1133.,-1.76+j*.12-.5*(t-8.58));
     disc(m,12+j*4.,j==2?scarlet:navy,flight);
    }
    beam(c+P{-1251.,488.},c+P{1071.,718.},26.,navy,flight);
   }
   for(int j=0;j<5;j++){double q=-fmod(S*.79,2754)+1200.+j*118;
    double y=-614.-(j*71%3)*36;
    beam({q,y},{q+70,y},7+j,jet,punct);
    wedge({q+49,y-21},{q+114,y},{q+49,y+21},jet,punct);}
  }
  bars(Z);
  P H{680.,-153.};
  axis(p,H);
  if(t<2.84||t>=6.07)leaps(H);
  printDog(p);
  if(t>2.45&&t<3.72){
   double u=t-2.45;
   for(int i=0;i<43;i++){
    double v=(u-.6*rn(i*43+145))/1.0;
    if(v<0||v>1)continue;
    double x=-307-v*(293+1091*rn(i+42)),y=-424*v*(1-v)*rn(i+2);
    beam({x,y-11},{x+15+77*rn(i*64),y-12},4+23*(1-v),i%3?jet:orange,1.-v);
   }}
  restore();
 }
};


// Roughened copper and overlaid lithographic ink. The sheets move through
// the camera in twos. A little dress wear stays locked to the paper.
float grit(float x,float y,uint seed){
 int a=int(floorf(x)),b=int(floorf(y));float u=x-a,v=y-b;
 uint base=a*14716331u+b*93817147u+seed;
 return (rn(base)*(1-u)+rn(base+14716331u)*u)*(1-v)+(rn(base+93817147u)*(1-u)+rn(base+14716331u+93817147u)*u)*v;
}
void grain(int w,int h,int f,const std::vector<u8>&A,std::vector<u8>&B){
 double ratio=w/1920.;uint seed=hash1(f/2);
 for(int j=0;j<h;j++){
 double row=j/ratio;
 for(int i=0;i<w;i++){
  uint p=i+j*w;double x=i/ratio,y=row;
  double noise=rn(p+89134u), dust=rn(p+seed);
  double longf=grit(.021*x,.021*y,56285),shortf=grit(.204*x,.204*y,67126),rough=(grit(.133*x,.212*y,seed)-.5)*1.5;
  int xx=std::clamp(i+int(nearbyint(ratio*(2.45*(shortf-.5)+1.45*(noise-.5)+rough))),0,w-1);
  int yy=std::clamp(j+int(nearbyint(ratio*(2.35*(longf-.5)+1.51*(dust-.5)-rough))),0,h-1);
  const u8* a=&A[4*(yy*w+xx)];
  int step=max(1,int(2.6*ratio));
  auto* b=&A[4*(yy*w+max(0,xx-step))],*c=&A[4*(yy*w+min(w-1,xx+step))];
  double fleck=std::min(1.,max(0.,(noise+.34*shortf+.19*longf-.06*dust-1.304)*3.7));
  double s=(longf-.50)*11+(shortf-.50)*16+(noise-.50)*16+(dust-.50)*9;
  double red=a[0]+.29*double(c[0]-a[0]),green=a[1]+.18*double(b[1]-a[1]),blue=a[2]+.23*double(b[2]-a[2]);
  if((a[2]>a[0]+27||a[0]>a[2]+95) && (int(x-y+4600)%7<=2&&int(x+y)%7<=2))s+=12.;
  B[3*p]=std::clamp(mix(red,235.,fleck)+s,0.,255.);
  B[3*p+1]=std::clamp(mix(green,214.,fleck)+s,0.,255.);
  B[3*p+2]=std::clamp(mix(blue,188.,fleck)+s,0.,255.);
 }
 }
}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),begin=atoi(argv[5]),stop=begin+atoi(argv[6]);
 auto cs=CGColorSpaceCreateDeviceRGB();std::vector<u8>A(w*h*4),B(w*h*3);
 auto ctx=CGBitmapContextCreate(A.data(),w,h,8,w*4,cs,kCGImageAlphaNoneSkipLast|static_cast<uint32_t>(kCGBitmapByteOrder32Big));
 CGColorSpaceRelease(cs);
 CGContextTranslateCTM(ctx,0,h);CGContextScaleCTM(ctx,w/1920.,-h/1080.);
 for(int n=begin;n<stop;++n){
  double t=n/24.;Artist art{ctx,t,scroll(t),n,{}};
  art.score();CGContextFlush(ctx);grain(w,h,n,A,B);
  if(fwrite(B.data(),1,B.size(),stdout)!=B.size())return 1;
 }
 CGContextRelease(ctx);
}
