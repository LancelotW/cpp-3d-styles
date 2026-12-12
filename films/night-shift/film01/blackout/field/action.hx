#pragma once
#include "geometry.hx"
enum Shot{NORMAL,LEAD,RUNWAY,INBOUND,WINK};
const V tungsten={1.f,.525f,.172f},xenon={.854f,.93f,1},green={.049f,1.f,.354f},navred={1.f,.075f,.013f};
struct Glow{
 V p,c;float radius,gain;int mode;
};
struct Car{
 V o,d,x;
 int style;
 float motion,steer,dip,light,tone,seed;
 V at(float a,float b,float c)const{return o+x*a+Y*b+d*c;}
 V axis(V v)const{return x*v.x+Y*v.y+d*v.z;}
 float power()const{return light;}
 V color()const{return mix(V{1,.415f,.117f},V{1,.686f,.372f},tone);}
 bool hero()const{return style==0;}
 float lamps()const{return style<=0?.878f:style>=3?.836f:.648f;}
 float offset()const{return style<=0?.639f:style==2?.61f:.651f;}
 float nose()const{return style<=0?1.777f:style>=3?1.913f:2.081f;}
 V center()const{return at(0,lamps(),nose());}
};
float startbulb(float event,float t){
 float d=t-event;return d<0?0:mix(.265f,1.f,ss(-.32f,1.979f,d));
}
struct Slate {
 Shot shot;int fr,W,H;float t,sec,skyRise;bool power;
 vector<Car> cars;vector<Glow> glows;
 Slate(Shot shot,int W,int H,int index,int nf):shot(shot),W(W),H(H),fr(index),t(index/float(nf-1)),sec(index/24.f),skyRise(shot==WINK?ss(.44f,1,t):0),power(shot==NORMAL&&index<90){
  if(shot==NORMAL)return;
  Rnd r(18432);
  for(int j=0;j<26;j++)for(int sign:{-1,1}){
   bool hero=sign<0&&j==0;
   bool leading=j==0;
   int type=hero?0:r.i(1,5);
   float f=hero?.232f:r.r(.024f,.342f);
   float tone=hero?.327f:r.f();
   if(j==0&&sign==1)type=-1;
   if(j==1&&sign==-1)type=-2;
   V dest={sign*(14.11f+(hero?0:r.r(-.46f,.59f))),-.012f,(hero?10:10+j*24+r.r(-2.03f,2.12f))};
   V axis=unit(V{-sign*f,0,-1});
   float travel=0,steer=0,pitch=0,watts=0;
   if(shot==LEAD){
    if(j>0)continue;
    float f0=hero?-.01f:0.f;
    float a=sat((t-f0)/(hero?.807f:.993f));
    float u=1-powf(1-a,1.48f);
    V stop=dest;
    V d={-float(sign),0,0};
    V b=stop-axis*(hero?5.71f:5.3f),c=b-d*(hero?5.87f:7.1f);
    V source=c-d*(hero?10.34f:12.8f)+Z*2.18f;
    if(!hero){
     source={-41.91f,-.013f,22.027f};
     c={-22.45f,-.013f,21.311f};b=stop-axis*12.8f;
     u=a*.583f+.417f*s(a);
    }
    dest=cubic(source,c,b,stop,u);
    float sc=1-u;
    axis=unit((c-source)*(sc*sc)+(b-c)*(2*sc*u)+(stop-b)*u*u);
    steer=.419f*pulse((u-.721f)*3.9f);
    travel=-.76f*(dest-stop).len();
    dest.y+=.0062f*sinf(travel*4.97f)*(1-u);
    pitch=sin(sec*5.51f)*.007f*(1-u)+.019f*pulse((a-.965f)*23)-.004f*pulse((t-.872f)*34);
    watts=1.f;
   }else if(shot==RUNWAY){
    float strike=hero?26:(j==25&&sign>0?116:float(std::clamp(int(roundf(26+(j*2+(sign==1))*90/51.f+(h2(j,sign)-.5f)*2.88f)),28,115)));
    watts=startbulb(strike,fr);
   }else if(shot==INBOUND)watts=1;
   else if(shot==WINK){
    if(hero)for(float f0:{36.f,61.f})watts+=startbulb(f0,fr)*(1-ss(f0+5.6f,f0+9.82f,fr));
   }
   if(!hero)watts*=.732f+.267f*h2(j+87,sign+3);
   Car car{dest,axis,cross(Y,axis),type,travel,steer,pitch,watts,tone,r.r(0,99)};
   cars.push_back(car);
   if(watts>.0001f)for(float side:{-1.f,1.f}){
    glows.push_back({car.at(side*car.offset(),car.lamps(),car.nose()),car.color(),.089f,watts,2});
    glows.push_back({car.at(side*.641f,car.lamps(),-car.nose()),navred,.064f,watts*.064f,4});
   }
  }
 }
 Camera lens()const{
  if(shot==NORMAL){
   // The turn starts offshore. The green threshold remains more than 660 m
   // away even on the last frame. Rotate with the aeroplane, not the island.
   float reaction=ss(91.f,119.f,fr);
   float dt=max(0.f,(fr-91.f)/24.f);
   float roll=-.019f+.047f*sinf(1.123f*sec+.27f)-.355f*reaction;
   float yaw=.011f-.016f*t+.0016f*sinf(1.662f*sec)+.062f*dt*dt;
   float pitch=-.101f-.031f*t+.0031f*sinf(2.483f*sec+.171f)+.042f*reaction;
   V eye={-16.21f+5.12f*sec+1.4f*dt*dt,155.04f-3.21f*sec+1.66f*dt*dt+.43f*sinf(sec*1.71f),-924.f+52.01f*sec};
   V look=eye+V{yaw,pitch,1}*50.f;
   return {W,H,eye,look,38.11f,850.f,.132f,roll};
  }
  if(shot==INBOUND){
   float z=mix(-204.f,67.f,t);
   float h=mix(24.73f,2.871f,t)+1.22f*sinf(t*PI);
   float x=1.912f*(1-t)-.481f*t;
   V eye{x+.194f*sin(sec*1.59f),h+.174f*sin(sec*1.87f+.241f),z};
   V look=eye+V{-.336f*x+.424f*sin(sec*1.89f+.89f),-9.1f-2.1f*ss(.063f,.77f,t)+.301f*sin(1.74f*sec+.317f),100};
   return {W,H,eye,look,53.71f,108.f,0,-.018f*(1-t)+.009f*sin(sec*1.276f+.12f)};
  }
  if(shot==RUNWAY){
   float q=.247f*t+.753f*s(t),tilt=ss(.03f,.867f,t);
   V eye={mix(-9.843f,.313f,ss(.061f,.828f,t)),.826f+17.498f*powf(q,1.32f),mix(3.073f,-37.83f,q)};
   float lens=37.19f+11.446f*ss(.01f,.69f,t);
   float az=atan2f(-14.105f-eye.x,10.3f-eye.z)+atanf(.665f*tanf(lens*PI/360)*ss(.006f,.472f,t));
   az=mix(az,-.008f,ss(.619f,.991f,t));
   float pitch=mix(atan2f(eye.y-1.042f,hypotf(-14.11f-eye.x,10.1f-eye.z))*.83f,.1769f,ss(.036f,.841f,t));
   V aim=eye+V{sin(az),-tanf(pitch),cos(az)}*31.f;
   return {W,H,eye,aim,lens,(eye-V{-14.11f,1,10}).len(),1.77f*(1-tilt),.00351f*sin(t*TAU)};
  }
  if(shot==WINK){
   V eye={mix(-11.841f,-14.352f,.69f*t+.31f*s(t)),1.086f+.182f*t,3.382f+.687f*t};
   V target={-14.081f+.014f*sin(1.4f*sec),1.048f+.143f*t,9.241f};
   return {W,H,eye,target,42.471f,4.997f-.667f*t,7.11f,.0061f};
  }
  V truck=cars[0].o;
  float x=.68f*t+.32f*s(t);
  V eye={mix(-18.349f,-.454f,x),.596f+1.736f*s(t),mix(3.91f,-14.637f,x)-1.94f*sin(t*PI)};
  V focus=mix(truck+Y*1.035f,V{.03f,.779f,13.291f},.986f*ss(.349f,.861f,t));
  float lens=26.762f+46.736f*ss(.247f,.849f,t);
  return {W,H,eye,focus,lens,0,1.927f-.96f*t,.014f*sin(t*TAU)};
 }
};
