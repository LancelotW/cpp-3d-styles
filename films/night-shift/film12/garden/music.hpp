#pragma once
#include "masonry.hpp"
namespace album {
// The galleries are sometimes several planes away from the chase. Cue a
// bystander from the horizontal position of her feet on the actual page,
// including the extra delay of a distant arcade.
inline double witnessAt(P feet,double delay=0.){
    double x=cam.world(filmPlane().inv(br(feet))).x;
    double s=x;
    if(x>crest.x)s=roofS+x-crest.x;
    else if(x>head2.x)s=stair2S+(x-head2.x)/cos(slope2);
    else if(x>land1.x)s=stairTop+x-land1.x;
    else if(x>stairS)s=stairS+(x-stairS)/cos(slope1);
    if(s<0)return s/gait+delay;
    return timeAt(s)+delay;
}
inline void timbrel(P center,double tip,double beat,double glance,int seed){
    // A vellum stretched across a shallow hoop. Little ring jingles lag the
    // opening hand and fall back against the shell.
    Place mid(center,1.,tip);
    double pulse=step(.44,1.,beat);
    C rim=(seed%3==0?claret:lapis);
    ellipse({2.,.14},17.7,20.8,old,ink,1.02);
    ellipse({1.,.0},17.2,20.3,rim,ink,.71);
    ellipse({.0,.0},15.9,19.1,gold,ink,.66);
    ellipse({0.,0.},14.3,17.66,tint(0xf1cd8c,ivory,pulse*.13),ink,.76);
    arc({-.54,-.7},{12.94,0},{0,15.5},3.94,5.61,ivory,.95,16);
    double wobble=.421*sin(11.94*timeL+seed)+.24*beat;
    for(int j=0;j<24;j++){
       double angle=j*pi/12.;
       P p={cos(angle)*16.62,sin(angle)*19.38};
       disk(p,.51,j%2?ink:ivory);
       if(j%4==0){
           auto off=vec(pi*.5+wobble+.24*cos(j+timeL*4.1))*2.81;
           disk(p,1.13,old,ink,.43);
           arc(p+off,{1.77,0},{0,2.69},.0,tau,ink,1.32,15);
           arc(p+off,{1.77,0},{0,2.69},.0,tau,gold,.72,15);
       }
    }
    for(int i=0;i<8;i++){
       P d=vec(i*pi*.25);
       auto q=P{d.x*.81,d.y}*13.86;
       blade(q,q*.83+d.perp()*.65,q*.68,1.66,old);
    }
    roseWindow({0,.21},5.62,tint(ochre,peach,.83),old,0xe7ad76,6,glance*.017);
}
inline void breezeFan(P handhold,double angle,double fold,int seed){
   Place mount(handhold,1.,angle);
   double w=1.-.68*fold;
   line({0,3.},{0,-13.2},ink,2.94);
   line({0,3.},{0,-13.2},gold,1.87);
   disk({0.,3.16},1.19,glint,umber,.41);
   for(int i=0;i<13;i++){
      int j=i&1?i/2:12-i/2;
      double a=(j-6)*.141*w;
      double length=24.+4.41*cos((j-6)*.25)+.21*sin(timeL*3.49+seed);
      Place bladeAt({0,-7.},1.,a);
      double r=(.541+.459*w)*3.61;
      Stroke plume({0.,.0});
      plume.B({1.4,-8.21},{r*1.27,-length*.71},{r,-length*.86})
           .Q({r,-length},{0,-length})
           .Q({-r,-length},{-r,-length*.86})
           .B({-r*1.21,-length*.64},{-1.,-10.},{0.,.0});
      C vane=i%2?0x168577:0x176f76;
      paint(plume,vane,ink,.56);
      line({0,-1.},{-.34,-length+.6},old,.52);
      for(int j=0;j<4;j++)for(int sign:{-1,1}){
           double y=-7.1-3.1*j;
           line({0.,y},{sign*(1.46+.36*j)*w,y-2.81},j%2?0xa8c48a:jade,.34);
      }
      ellipse({0.,-length*.82},r*.77,3.46,leaf,old,.43);
      ellipse({0.,-length*.85},r*.62,2.65,turquoise);
      ellipse({0.,-length*.81},r*.456,1.96,lapis);
      disk({.26,-length*.859},.46,glint);
   }
   Stroke brass({-6.,-11.43});brass.Q({.06,-14.33},{6.12,-11.36}).L({1.55,-6.31}).L({-1.44,-6.31});
   paint(brass,gold,ink,.63);
   disk({0.,-9.82},1.61,lapis,glint,.52);
}
}
