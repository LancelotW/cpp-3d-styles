#pragma once
#include "footsteps.hpp"
#include <utility>
// All coordinates here are in metres. The slipper last is specified in mm.
namespace wire::artist {
inline double sn(double x){return x<0?-1.:1.;}
inline double clamp(double x,double lo,double hi){return std::clamp(x,lo,hi);}
inline V off(V a,V n){return a-n*dot(a,n);}
inline V bisect(V a,V b){return norm(a+b);}
inline V about(V a,V axis,double rad){
 const double c=cos(rad),s=sin(rad);return a*c+cross(axis,a)*s+axis*(dot(a,axis)*(1.-c));
}
inline double blendLow(double a,double b,double r){
 double q=std::max(0.,r-std::abs(a-b));return std::min(a,b)-.25*q*q/r;
}
struct Basis{
 V d=X,u=Y,r=Z;
 V rot(V a)const{return d*a.x+u*a.y+r*a.z;}
 V at(double x,double y=0,double z=0)const{return d*x+u*y+r*z;}
 V local(V a)const{return {dot(d,a),dot(u,a),dot(r,a)};}
 Basis pitch(double angle)const{
  double s=sin(angle),c=cos(angle);return {d*c+u*s,u*c-d*s,r};
 }
 Basis roll(double angle)const{
  double s=sin(angle),c=cos(angle);return {d,u*c+r*s,r*c-u*s};
 }
 Basis yaw(double angle)const{
  double s=sin(angle),c=cos(angle);return {d*c-r*s,u,r*c+d*s};
 }
};
inline Basis vertical(V up,V front){
 up=norm(up);front=norm(off(front,up));return {front,up,cross(front,up)};
}
inline Basis bone(V from,V to,V acrossAxis){
 V k=norm(to-from),across=norm(off(acrossAxis,k));
 return {cross(k,across),k,across};
}
inline V hinge(V a,V c,double l,double m,V bend){
 const double ac=len(c-a),h=(l*l-m*m+ac*ac)/(2*std::max(ac,1e-10));
 V axis=norm(c-a),n=norm(off(bend,axis));
 return a+axis*h+n*sqrt(std::max(0.,l*l-h*h));
}
// A monotone Hermite loft for the last, the jacket and the leg volumes.
// No extra bumps behind a knot or at a flat part of the sole.
template<size_t N,size_t M>
double spline(const double(&keys)[N][M],double x,int col){
 if(x<=keys[0][0])return keys[0][col];
 if(x>=keys[N-1][0])return keys[N-1][col];
 int i=0;
 while(i<int(N)-2 && keys[i+1][0]<x)++i;
 auto gap=[&](int a){return keys[a+1][0]-keys[a][0];};
 auto slope=[&](int a){return (keys[a+1][col]-keys[a][col])/gap(a);};
 auto derivative=[&](int a){
    if(a<=0)return slope(0);
    if(a>=int(N)-1)return slope(int(N)-2);
    double l=slope(a-1),r=slope(a);
    if(l*r<=0.)return 0.;
    double x=gap(a-1),y=gap(a);
    return 3.*(x+y)/((x+2.*y)/l+(2.*x+y)/r);
 };
 double dt=gap(i),t=(x-keys[i][0])/dt,u=1.-t;
 return u*u*(1.+2.*t)*keys[i][col]+t*t*(1.+2.*u)*keys[i+1][col]+dt*u*t*(u*derivative(i)-t*derivative(i+1));
}
// Abscissa, half-width, offset towards the outer edge, base and upper
// height, fraction of upper in leather below the binding.
constexpr double last[][6]={
 {-134.5, .12, .6,8.61,60.,1.},{-133,10.8,.8,4.34,67.,1.},
 {-129,20.74,.6,1.78,75.,1.},{-125,25.7,0.,.85,78.,1.},
 {-119,30.84,-.3,.16,88.3,.87},{-110,33.2,-.21,.01,98.3,.718},
 {-97,34.8,.26,.0,108.2,.554},{-81,34.97,1.54,.05,115.7,.416},
 {-68,34.96,3.73,.38,120.3,.348},{-56,34.2,5.11,1.98,119,.316},
 {-40,33.27,6.27,5.45,115.1,.282},{-26,35.2,7.14,6.99,107.2,.31},
 {-11,38.68,6.26,5.78,93.82,.409},{-.31,41.18,4.82,3.72,82.1,.539},
 {12,43.95,3.51,2.07,73.92,.794},{19,45.12,2.38,1.21,69.8,.926},
 {26.7,46.81,1.64,.72,64.64,1.},{47,48.8,-.13,.14,54.72,1.},
 {64,49.2,-1.8,0.,48.1,1.},{76,48.15,-2.8,.47,43.3,1.},
 {91,44.74,-5.37,2.06,40.72,1.},{103,40.06,-7.63,4.11,39.13,1.},
 {115,32.96,-10.17,6.68,37.21,1.},{124,23.96,-12.06,8.82,34.08,1.},
 {130,15.03,-15.29,11.14,30.63,1.},{133,8.31,-16.43,13.68,27.22,1.},
 {134.5,.14,-17.52,16.42,22.62,1.}
};
struct Last {
 double x,hw,zc,base,ridge,mouth;
 Last(double X,int side){
   x=clamp(X,heel,toe);double s=x*1000.;
   hw=.001*spline(last,s,1);zc=.001*side*spline(last,s,2);
   base=.001*spline(last,s,3);ridge=.001*spline(last,s,4);
   mouth=spline(last,s,5);
 }
 double bottom(double z)const{
   // Kid curled into the worn sole. Roll only the last few millimetres.
   double n=(z-zc)/hw, s=n*n;
   return base+.00191*s+.00091*s*s;
 }
};
struct Foot {
 Slipper phase;
 int sign=1;
 V origin,ankle,contact;
 Basis frame;
 double face=0,curl=0,arc=0,level=0;
 static constexpr double break0=.042, ease=.046;
 V at(double x,double y=0,double z=0)const{
   if(x>break0&&std::abs(curl)>.000001){
    double s=x-break0,p=std::min(ease,s),h=s-p;
    double v=curl*(p/ease),co=cos(v),si=sin(v);
    x=break0+p*si/v+h*co-y*si;
    y=p*(1.-co)/v+h*si+y*co;
   }
   return origin+frame.at(x,y,z);
 }
 void fit(const Frame& f,const Beat& q,int leg){
   sign=leg==right?1:-1;
   phase=q.shoe[leg];curl=phase.curl;
   V w=cable(phase.x,f);
   V d=cable(phase.x+.083,f)-cable(phase.x-.083,f);
   double yaw=phase.yaw;
   double slip=cos(yaw);double pitch=atan2(d.y*slip,d.x);
   double rake=atan2(d.z,d.x);
   bool riding=phase.air<.00012;
   // At the height of the turn the grounded slipper is across the wire.
   // Rotate it about the ball, never the ankle or an arbitrary centre.
   double cap=phase.rock;
   double lean=phase.tip;
   face=yaw-rake;
   Basis ll=Basis{}.yaw(face);
   frame=ll.pitch(lean+pitch).roll(phase.roll);
   origin=w+Z*phase.z+(ll.d-frame.d)*cap;
   // Contact is a solution over the sole, not a global floor. In the far
   // part of a swing extend the support line sideways to measure clearance.
   const bool turn=(f.t>114&&f.t<121&&leg==right);
   if(turn){
      V hinge=cable(pivotFront+sole_ball,f);
      origin.x=hinge.x-frame.d.x*sole_ball;origin.z=hinge.z-frame.d.z*sole_ball;
   }
   double clearance=-1.;V active{};
   double sl=turn?0.:phase.z;
   auto touch=[&](double x){
     Last a(x,sign);
     V u=at(x,a.base);
     V rope=cable(u.x,f);
     double z=0;
     if(std::abs(frame.r.z)>.058)z=clamp((rope.z+sl-u.z)/frame.r.z,a.zc-a.hw*.911,a.zc+a.hw*.911);
     for(int i=0;i<3;i++){
       double z1=i==0?z:a.zc+a.hw*(i==1?-.85:.85);
       V b=at(x,a.bottom(z1),z1);
       V cord=turn?cable(b.x,f):rope;
       double h=(b.z-sl-cord.z);
       // Below-wire edges may hang free. There is no surrounding floor.
       if(std::abs(h)>.0106&&riding)continue;
       double y=std::max(0.,cableRadius*cableRadius-h*h);
       double gap=cord.y+sqrt(y)-b.y;
       if(gap>clearance){clearance=gap;active=b;}
     }
   };
   // Sample the heel and forepart densely in roll, sparingly elsewhere.
   for(int j=0;j<=54;j++)touch(mix(heel,toe,j/54.));
   touch(0.064);touch(-.097);touch(.069);touch(.1275);touch(.13225);
   if(clearance<-.65){clearance=cableRadius;active=origin;}
   origin.y+=clearance+phase.air;
   contact=active+Y*(clearance+phase.air);
   ankle=at(-.069,.0726,.0012*sign);
 }
};
}
