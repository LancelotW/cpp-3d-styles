#pragma once
#include "color.hpp"
namespace shore {
// In the bed of the ford these lines MUST agree with the animal artists'
// and the mirror's ground. Upstream the ribbon turns two more corners.
struct RiverBend {
   double z,x,w,dx,dw;
};
inline RiverBend india(double z) {
   static const RiverBend banks[]={
      {6400,2619.9,2260.,-.227,-.112},
      {7850,1770.,2060.,-1.081,-.231},
      {9940,-1481.,1490.,-1.45,-.298},
      {11900,-3290.,1024.,.011,-.137},
      {13500,-1850.,850.,1.75,-.092},
      {15790,2750.,571.,1.33,-.119},
      {17120,3640.,436.,-.024,-.088},
      {18900,1920.,305.,-1.64,-.055},
      {21700,-2450.,182.,-.93,-.037},
      {23200,-2960.,119.,.46,-.04},
      {26600,2120.,47.,.83,-.007},
      {30600,671.,18.,-1.08,-.003},
      {38000,-2106.,0.,.18,0.}
   };
   if(z>=38000)return banks[12];
   int i=1;while(banks[i].z<z)i++;
   auto b=banks[i],a=banks[i-1];
   if(i==1) {
       a.x=.5*(shoreX(RED,6400)+shoreX(BLUE,6400));
       a.w=.5*(shoreX(BLUE,6400)-shoreX(RED,6400));
   }
   double d=b.z-a.z,u=(z-a.z)/d;
   return {z,bez({a.x,a.w},{a.x+d*a.dx/3.,a.w+d*a.dw/3.},
                 {b.x-d*b.dx/3.,b.w-d*b.dw/3.},{b.x,b.w},u).x,
             bez({a.x,a.w},{a.x+d*a.dx/3.,a.w+d*a.dw/3.},
                 {b.x-d*b.dx/3.,b.w-d*b.dw/3.},{b.x,b.w},u).y,0,0};
}
inline double bankX(int side,double z){
   if(z<=6400.)return shoreX(side,z);
   auto b=india(z);return b.x-side*b.w;
}
inline P bankAt(const View&v,int side,double z,double inland=0.,double height=0.){
    return v.project(bankX(side,z)-side*inland,-height,z);
}
inline P stream(const View&v,double z,double across){
    return mix(bankAt(v,RED,z),bankAt(v,BLUE,z),across);
}
inline C waterTone(double z,const View&v,double w=.5){
    C p=v.calf?C(0x438d86):ripple;
    C mist=tint(0xa3c2a7,0xdbc368,.097*sun(v.t));
    C s=tint(p,mist,step(720.,6000.,z));
    s=tint(s,0x82b5aa,.88*step(6170.,9500.,z));
    s=col3(s,0xbecfb2,0xf3deb1,step(9500.,26800.,z),.62);
    if(z<-3200)s=tint(s,0x246d70,.49*step(-3240.,-5900.,z));
    double bank=step(.18,.0,min(w,1.-w));
    return tint(s,0xc8d5ac,.28*bank+.15*bank*step(1460.,6100.,z));
}
inline bool insidePool(const View&v,double margin){
   // Is there anything to paint on this side of the river?
   if(v.top()<v.waterY(5610)||v.bottom()>v.waterY(-4250))return false;
   for(int k=0;k<=8;k++){
       auto z=v.depth(mix(v.top(),v.bottom(),k/8.));
       if(v.bank(RED,z).x+margin>=v.left()||v.bank(BLUE,z).x-margin<=v.right())return false;
   }
   return true;
}
// We lay thin coloured water underneath the surface of the ford. In the
// distance we can see each silver brushstroke of the stream itself.
inline void ribbonOfWater(const View&v){
    constexpr double lane[]={0.,.081,.227,.52,.811,.92,1.};
    struct Strip {P p[7];C c[7];};
    auto section=[&](double z){
        Strip s; P a=bankAt(v,RED,z),b=bankAt(v,BLUE,z);
        for(int i=0;i<=6;i++){
           double q=lane[i];s.p[i]=mix(a,b,.5+(q-.5)*step(22240.,17830.,z));
           double wash=step(5960.,7430.,z)+step(-4080.,-4740.,z);
           double r=.057*sin(.0013*z+q*4.)+.023*sin(.0063*z-q*6.3+.24*v.t)
                       +.015*cos(.0145*z+q*8.+.086*v.t);
           s.c[i]=shade(waterTone(z,v,q),1.+r*wash);
           if(z>17510.)s.c[i]=tint(s.c[i],0x9cae79,.861*step(17510.,22030.,z));
        }
        return s;
    };
    double near=-6830.;
    Strip a=section(near);
    for(double z=near+48;z<=22270.;z+=z<8500.?43.:64.){
        Strip b=section(z);
        if(b.p[0].y>v.bottom()||max(b.p[6].x,a.p[6].x)<v.left()-1||min(b.p[0].x,a.p[0].x)>v.right()+1){a=b;continue;}
        if(a.p[0].y<v.top())break;
        for(int i=0;i<6;i++){
            if(max(a.p[i+1].x,b.p[i+1].x)<v.left()||min(a.p[i].x,b.p[i].x)>v.right())continue;
            swatch(a.p[i],a.p[i+1],b.p[i+1],b.p[i],a.c[i],a.c[i+1],b.c[i+1],b.c[i]);
        }
        a=b;
    }
    auto wave=[&](double z,double u,int k,double scale){
        P p=stream(v,z,u);
        double w=(bankAt(v,BLUE,z).x-bankAt(v,RED,z).x)*min(u,1.-u);
        double r=std::min(w*.86,scale*(.23+rnd(k,782)*.66)*v.scale(z));
        double lit=.5+.5*sin(v.t*.778+k*4.51);
        if(!v.sees(p,r*1.3)||screen(r)<.45)return;
        Place curl(p,r,.014*sin(k*.772+v.t*.3));
        C light=mix(0.,1.,rnd(k,178))>.037?C(0xfdeac2):glisterWhite;
        C c=rnd(k,85)>.43?light:0x376c68;
        double gap=.046*sin(1.23*v.t+13.*k);
        {Opacity o(.19+.37*lit);blade({-1.,gap},{-.135,.027-gap},{1.,-.031},.058,c);}
        if(k%8==0){
            Opacity o(.44*lit);blade({-.71,.11},{-.54,.079},{.27,.133},.04,light);
        }
    };
    for(int i=0;i<866;i++){
        double z=i<807?6090.+pow(rnd(i,4),1.5)*12040.:-4200.-rnd(i,3)*2000.;
        if(abs(v.waterY(z)-v.center.y)>.5*v.height()+70.)continue;
        double u=.012+.976*rnd(i,8);
        double reach=(167.-116.*step(5700.,20000.,z));
        wave(z,u,i,reach);
    }
}
}
