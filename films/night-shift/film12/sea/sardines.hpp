#pragma once
#include "well.hpp"
namespace tide {
// Fifteen centimetres from the muzzle to the end of the two gold lobes of
// the tail. A single dotted stripe, a bronze eye and a translucent fork.
inline void iwashi(P snout,double heading,double length,double phase,double near,int seed,bool left=true,double rollOver=1.){
 if(length<3.||snout.x< -length*1.17||snout.x>1920+length*1.17||snout.y< -length||snout.y>1080+length)return;
 Rand r(seed);
 double z=length/100.;
 at(snout,heading,z);
 scale(left?-1:1,rollOver);
 double wag=sin(phase),yaw=sin(phase-.98),roll=sin(phase*.51+1.3);
 double fluke=-79.+5.9*sq(sin(phase+.314)),tilt=9.2*wag;
 double bow=-5.116*yaw;
 P root={fluke,tilt},rootA=root+P{0.,-2.22},rootB=root+P{0.,2.09};
 C green=0x07374b,scaleBlue=0x0e5966,silver=0xe6e8cd,back=0x254667;
 double glow=smooth(-.18,.81,roll);
 double fog=.74*(1.-sat(near));
 auto fogged=[&](C c){return dye(c,0x4cacab,fog);};
 C ed=fogged(0x0a2d46);
 double th=.85+.08*cos(phase*.47),tail=sin(phase-.433);
 // The tail flexes before the caudal peduncle changes course.
 P top={fluke-16.86+3.88*yaw,tilt-11.79+.32*bow+3.83*tail};
 P bottom={fluke-20.56+2.71*yaw,tilt+10.61+.81*bow+3.59*tail};
 P split={fluke-8.86+3.*yaw,tilt+.26*bow+1.69*tail};
 auto fin=[&]{
  M(rootA);Q(root+P{-7.,-9.5+2.46*tail},top);Q(top+P{3.17,6.},split);
  Q(split+P{-6.74,6.},bottom);Q(root+P{-9.,7.+2.96*tail},rootB);close();
 };
 fin();fill(fogged(0x94b8ac),.77);
 fin();stroke(ed,1.08,.94);
 nick(root+P{0.,-1.9},top,1.74,fogged(gold),.94,-3.7);
 nick(root+P{-.3,1.42},bottom,1.57,fogged(0xe8b757),.92,2.47);
 if(length>50.)for(int j=0;j<5;j++){
  P a=mix(top,split,.18*j),b=mix(bottom,split,.17*j);
  nick(rootA,a,.54,fogged(green),.78,-1.61);
  nick(rootB,b,.49,fogged(silver),.79,1.03);
 }
 // Dorsal and anal fins, laid down before the silver ventral plate.
 P fin0={-33.,-8.06+bow*.29},fin1={-53.,-13.16+bow*.62+1.48*tail};
 M(fin0);Q(-41.,-12.14+bow*.27,fin1.x,fin1.y);
 L(-47.,-8.5+bow*.44);L(-52.,-6.04+bow*.69);L(-48.,-2.44);L(-37,-4.);close();fill(fogged(back),.96);
 nick(fin0,fin1,1.11,fogged(gold),.89,-.8);
 M(-57.,4.71+bow*.5);L(-67.,9.+bow*.23+2.*wag);L(-64.,4.+bow*.466);fill(fogged(0xcbb977),.87);
 auto dorsal=[&](bool start){
  if(start)M(0.,.134);else L(0.,.134);
  Q(-2.,-3.96,-9.7,-6.51*th);
  B(-20.,-12.69*th+bow*.17,-47.,-10.53*th+bow*.64,-61.42,-5.37+bow*.81+tilt*.33);
  Q({fluke+7.,tilt-2.13},rootA);
 };
 auto belly=[&]{
  L(rootB);
  B({fluke+11.,tilt+1.82},{-55.8,9.66+bow*.8},{-38.84,10.25*th+bow*.427});
  Q(-13.6,12.17*th,-4.72,4.54);
  L(-1.95,2.87);L(-.36,2.67);L(-.6,.87);close();
 };
 auto shape=[&]{dorsal(true);belly();};
 shape();fill(fogged(silver));
 save();shape();clip();
 wash(-7.,10.,fogged(0x2b7180),fogged(0xf3edcf));
 dorsal(true);L(root);
 B({-58.,tilt*.18+bow*.71-1.72},{-31.,-3.+bow*.26},{-16.,-2.87});
 Q(-6.4,-2.69,-.93,.1);close();fill(fogged(green));
 dorsal(true);L(root);
 B({-53.,tilt*.17+bow*.76-2.84},{-26.,-6.51+bow*.23},{-16.,-5.28});
 Q(-7.,-5.38,-2.45,-2.14);close();fill(fogged(scaleBlue),.87);
 P hook={-12.,-1.67};
 sweep(root,{-53.,.136+bow*.779},{-29.,-2.411+bow*.21},hook,3.91,fogged(0x59bfc3),.93);
 sweep(root,{-56.,2.+bow*.51},{-28.,1.61+bow*.28},{-9.,.74},3.28,fogged(0xc7e4d3),.92);
 sweep({-62,5.1+bow*.64+tilt*.16},{-39.,12.56+bow*.36},{-22.,8.31},{-6.36,2.79},4.01,fogged(foam),.94);
 if(length>49.){
  for(int k=0;k<29;k++){
   double x=r(-61.,-16.);
   double y=bow*sq(x/68.)+r(-5.11,7.);
   nick({x,y},{x-2.,y+.97},r(.36,1.21),k%3?fogged(0xd8f3de):fogged(ink),.69*glow+.17,.35);
  }
 }
 for(int j=0;j<9;j++){
  double u=j/8.,x=-20.-u*42.1,y=-1.83+.81*u+bow*(.021+.71*u)+std::pow(u,5.)*tilt*.29;
  double size=(1.143-.46*u)*r(.85,1.20);
  disk({x+.237,y+.04},size*1.18,fogged(0xb0d6c5));
  disk({x,y},size,ed);
 }
 if(near>.33){
  sweep({-59.,-6.+bow*.69},{-37.,-11.+bow*.47},{-23.,-8.+bow*.12},{-10.3,-5.2},1.53,fogged(0x7ae0d3),.82);
  nick({-27.,3.},{-15.31,2.13},2.,fogged(white),.86*glow);
 }
 restore();shape();stroke(ed,1.17,.98);
 M(-14.1,-6.61);B(-20.,-2.91,-17.17,4.56,-12.38,6.51);Q(-17.79,-.19,-14.1,-6.61);fill(ed,.92);
 sweep({-13.1,-5.76},{-17.1,-1.84},{-14.64,3.05},{-11.7,4.96},1.51,fogged(gold),.96);
 M(-17.36,.55);Q(-25.3,4.17,-28.,6.74+1.53*wag);Q(-18.76,5.21,-16.91,2.68);fill(fogged(0x668783),.94);
 M(-.31,1.06);L(-6.4,2.53);L(-2.6,1.19);fill(ed);
 P eye={-8.49,-1.541};disk(eye,3.32,ed);disk(eye,2.69,fogged(0xdba550));
 disk(eye+P{-.07,-.08},1.82,ed);disk(eye+P{.69,-1.11},.714,white,.95);
 restore();
}
inline void shoal(const Lens&v,int rank){
 double t=v.t;
 if(t<8.85||t>12.63)return;
 if(rank==0){
  // Two distant schools behind the first bright shafts.
  for(int k=0;k<2;k++){
   for(int i=0;i<(k?59:37);i++){
    Rand r(170141+103*i+131*k);
    double phi=r(-6.,6.),speed=r(73.,137.);
    double x=2814.+.481*(speed-105.)*(t-9.88)+i*19.67-((v.follow.x-82.1)*(k?107.:141.))-(t-8.1)*(k?281.:341.)-k*726+r(-320.,138.);
    double y=613.-k*361.-(v.follow.y-17.81)*(k?61.:103.)+r(-122,121)+63.*sin(i*.043+2.68*t)+.172*(x-940.);
    double z=r(9.15,27.)*(k?.85:1.11);
    if(x< -60||x>2000||y< -52||y>1180)continue;
    at({x,y},.09+.106*sin(t*2.73+phi),z);
    M(0,0);Q(.19,-.16,.816,-.017);L(1.01,-.131);L(.952,.015);L(1.,.109);L(.791,.022);Q(.311,.15,0.,0);fill(k?0x0a6675:0x144a62,.54);
    nick({0.,.006},{.719,.028},.034,0xdbe9c9,.728);
    restore();
   }
  }
 }
 if(rank==1){
  for(int i=0;i<57;i++){
   Rand r(106583+i*31);
   double u=r(-.56,.56),f=r(0,tau),z=r(.49,1.06);
   double x=88.77+.132*i+u-(t-9.53)*r(1.69,2.461);
   double y=17.46+r(-.306,1.98)+.44*cos(.192*i+1.27*t)+.59*(t-9.93);
   P b=ballPath(t);
   double dir=i%4? -1.:1.;
   // Camera-shy side flash and the fast division round the sphere.
   double give=std::exp(-sq((x-b.x)/1.17)-.35*sq((y-b.y)/1.41));
   y+=dir*(.727*give+.14*sin(4.19*t+f));
   y+=.161*sin(3.73*t+f)*sin(i*4.);
   x-=.312*smooth(9.98,10.82,t);
   double slope=-.109+.102*cos(t*2.91+f)+.071*sin(i*7.71+t)+dir*.776*give*(b.x-x);
   double vel=r(12.7,16.1)*t+f;
   iwashi(v.map({x,y}),v.angle+slope,.287*v.g*z,vel,z*.81,37681+i,true);
  }
 }
 if(rank==2){
  // Four just on our side of the picture plane. The lowest one turns
  // briefly into the wake as its shoal fans apart behind him.
  struct Mark{double start,end,y,z,bow;};
  Mark path[]={{9.44,10.68,894,1.79,-127},{9.87,11.37,1168,2.51,-238},
               {10.10,11.16,193,1.32,-101},{10.31,11.68,79,1.81,86}};
  for(int i=0;i<4;i++){
   auto h=path[i];if(t<h.start||t>h.end)continue;
   double u=(t-h.start)/(h.end-h.start);
   double x=mix(2370,-462,u),y=h.y+h.bow*sin(pi*u)+87.*sin(5.13*u+i*2.78);
   double angle=std::atan2(-h.bow*pi*cos(pi*u)-87.*5.13*cos(5.13*u+i*2.78),2832.);
   iwashi({x,y},angle,.313*v.g*h.z,12.81*t+.731*i,1.,883+i,true);
  }
  if(t>10.11){
   double x=key(t,{{10.11,93.16,-2.41},{10.72,89.572,-5.511},{11.12,88.6,0.},{11.72,90.21},{12.38,92.71,2.48}});
   double y=key(t,{{10.11,20.291},{10.66,20.12},{11.06,19.64},{11.41,19.39},{11.87,17.58},{12.36,14.13,-7.46}});
   double a=key(t,{{10.11,.173},{10.69,.12},{11.128,1.49},{11.49,2.973},{12.38,2.187}});
   // Turn edge-on at the apex, changing which side is visible.
   bool turn=t<11.128;
   double z=.296*v.g*(1.-.26*bump(11.128,.159,t));
   iwashi(v.map({x,y}),v.angle+(turn?a:a-pi),z,16.18*t,1.,5913,turn,1.-.96*bump(11.128,.118,t));
  }
 }
}
} // tide
