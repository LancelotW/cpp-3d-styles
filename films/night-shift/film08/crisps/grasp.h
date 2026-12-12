#pragma once
#include "packet_grip.h"
// Joints are measured in the hand, with the grain of the glove running
// from metacarpal to nail. The object supplies the two contact points.
// The muscle pull selects which point on the IK circle is the knuckle.
inline V knuckle(V a,V b,float l,float r,V up){
  V u=b-a;float d=u.len();u=u.unit();
  V perp=(up-u*up.dot(u)).unit();
  float along=(l*l+d*d-r*r)/(2.f*d);
  float arc=sqrtf(max(0.f,l*l-along*along));
  return a+u*along+perp*arc;
}
inline V bendTowards(V direction,float minimum,V axis){
  direction=direction.unit();axis=axis.unit();
  float d=direction.dot(axis);
  if(d>=minimum)return direction;
  float k=min(.998f,minimum);
  return axis*k+(direction-axis*d).unit()*sqrtf(1-k*k);
}
#include "unroll.h"
inline void fitGlove(const Glove&g,Rail *finger){
 if(g.packet){packetGrip(g,finger);return;}
 const float c=g.cup,right=g.side>0?1.f:0.f,inside=1.f-right;
 float turn=g.roll-.72165f;
 float release=g.lift(),stress=sat(g.pulse),f=g.fan,air=g.breath;
 float stroke=turn*(1.f-c),dip=g.dip;
 // A broad, low saddle on the thumb, closed around the lower fold of film.
 // The pads shear in opposite directions while holding the same pleat.
 float slide=.72f*stroke+.38f*stress-.32f*inside;
 V toe=g.nipToHand({-.21f+slide,g.nip(0,0,0)+5.27f,.72f-.54f*stroke});
 V wrist=V(57.1f,7.9f,3.3f);
 V axis=V(1,.273f+inside*.135f+.036f*air-.096f*stress+.061f*f,.037f+.061f*stroke).unit();
 V first=toe+axis*16.7f;
 V base=first+V(1.f,-.029f+.061f*inside+.078f*stroke+.041f*f,.069f+.17f*dip).unit()*21.11f;
 wrist=base+(wrist-base).unit()*20.34f;
 auto put=[&](int j,int k,V a,float radius){
  finger[j].piv[k]={a,radius};
 };
 put(0,0,toe,6.89f);
 put(0,1,first,7.41f);
 put(0,2,base,9.06f);
 put(0,3,wrist,12.41f);
 put(0,4,{78.93f,-8.6f,1.98f},10.47f);
 // The forefinger bends in three dimensions. The distal joint presses
 // down and rolls over the pad as the material twists, then relaxes.
 V tip=g.nipToHand({.19f-slide+1.7f*release,-g.nip(0,0,1)-4.45f,-.51f+.7f*stroke-1.34f*release});
 V mcp={50.7f,-12.34f+1.2f*stress+.53f*dip,9.35f+.73f*f};
 V distal=V(.473f+.117f*inside-.14f*stress+.25f*release+.072f*stroke,
             -.93f+.091f*release-.16f*g.spread,.131f+.041f*inside+.092f*stroke+.135f*release);
 float l1=14.13f,l2=21.17f,l3=30.42f;
 V A=mcp-tip;float narrow=(A.dot(A)+sq(l1)-sq(l2+l3-.71f))/(2.f*A.len()*l1);
 V joint=tip+bendTowards(distal,narrow,A)*l1;
 V second=knuckle(joint,mcp,l2,l3,{.11f,-1.f,.21f+.16f*right+.13f*f-.19f*stress+g.crook});
 put(1,0,tip,5.79f);
 put(1,1,joint,6.25f);
 put(1,2,second,7.02f);
 put(1,3,mcp,8.05f);
 put(1,4,{75.72f,-6.48f,5.06f},9.47f);
 // The relaxed fingers follow a cascade. The short fifth ray releases
 // first, then the ring finger, leaving the middle finger tucked in.
 const float length[3][3]={{32.26f,21.35f,14.08f},{29.2f,20.73f,13.51f},{24.34f,15.89f,11.34f}};
 const V root[3]={{50.1f,-28.81f,8.18f},{53.5f,-43.62f,4.65f},{59.72f,-56.52f,1.28f}};
 const float under[3]={.58f,.59f,.455f};
 const float arc[3]={2.058f,2.136f,1.936f};
 const float end[3]={2.88f,2.89f,2.49f};
 for(int a=0;a<3;a++){
  int j=a+2;
  float t=a*.5f,outer=sq(t);
  float w=1.02f-.087f*a;
  float lift=sat(.064f+.067f*inside+f*(.23f+.57f*t)+(.018f+.49f*outer)*g.pinky+.13f*release);
  float curl=.071f*stress+.09f*g.fist+.043f*air-.061f*stroke+.031f*dip;
  V r=root[a];r.y-=.62f*inside;
  auto segment=[](float angle,float sweep,float len){
   return V(-cosf(angle)*cosf(sweep),-sinf(sweep),-sinf(angle)*cosf(sweep))*len;
  };
  float spread=.245f-.11f*t+.046f*air+.093f*4.f*c*(1-c);
  V b=r+segment(under[a]+curl-.38f*lift,spread+.13f*lift,length[a][0]);
  V d=b+segment(arc[a]+1.3f*curl-.95f*lift,-.087f+.21f*lift,length[a][1]);
  V e=d+segment(end[a]+1.27f*curl-1.04f*lift,-.09f+.18f*lift,length[a][2]);
  // One aristocratic upbeat in the solo. With thumb and index
  // occupied, the little finger can almost conduct the next six notes.
  // Its neighbour follows only a fraction of the way.
  if(g.fifth>0.f&&j>=3){
    float weight=g.fifth*(j==4?1.f:.091f);
    V first=articulate(b-r,pointBone(-.239f,.386f),weight);
    V second=articulate(d-b,pointBone(.044f,.219f),weight);
    V last=articulate(e-d,pointBone(.312f,.127f),weight);
    b=r+first*length[a][0];
    d=b+second*length[a][1];
    e=d+last*length[a][2];
  }
  float progress=a==0?0.f:a==1?.39f:1.f;
  put(j,0,e,5.68f*w);
  put(j,1,d,6.37f*w);
  put(j,2,b,7.15f*w);
  put(j,3,r,8.16f*w);
  put(j,4,{74.7f+5.84f*progress,-25.46f-a*15.03f+3.12f*t,4.61f-a*1.72f},9.4f*w);
 }
 unroll(g,finger);
}
