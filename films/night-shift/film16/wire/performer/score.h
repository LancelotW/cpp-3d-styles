#pragma once
#include "../api.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace wire::artist {
// His measured first crossing, the longer look up at the white bird, then
// a little run. Neither the clock nor its first derivative resets on a reel.
constexpr int left=0,right=1;
constexpr double shoeL=.269, toe=.1345, heel=-.1345,sole_ball=.069;
constexpr double mark=-.12-toe,prelude=-.657,mark2=.206;
constexpr double pauseFront=20.813,pauseRear=20.383;
constexpr double pivotFront=39.556,pivotBack=39.157,pivotOut=pivotFront+2*sole_ball;
constexpr double turnedFront=39.248;
constexpr double backToe=19.967;
inline double sq(double x){return x*x;}
inline double s4(double x){x=sat(x);return x*x*x*(10.+x*(-15.+6.*x));}
inline double travel(double a,double b,double t){return s4((t-a)/(b-a));}
inline double weight(double a,double b,double t){
    double u=sat((t-a)/(b-a));return (.715*s4(u)+.285*u*u*(3.-2.*u));
}
inline double push(double a,double b,double c,double d,double t){
    return weight(a,b,t)*(1.-weight(c,d,t));
}
inline double beat(double a,double b,double t){double q=(t-a)/b;return 1./(1.+q*q*(2.+q*q));}
inline double drift(double x){return .583*sin(1.496*x+.37)+.297*cos(4.039*x-.107)+.12*sin(7.263*x+.179);}
inline double turn(double t){
    return pi*(.872*weight(115.67,120.71,t)+.128*weight(116.27,119.41,t));
}
inline V fore(double yaw){return {cos(yaw),0,-sin(yaw)};}
inline V rightOf(double yaw){return {sin(yaw),0,cos(yaw)};}
struct Landing{
 double t;   // the ball of the advancing foot first feels the line
 double x;   // centre of sole at rest
};
// Composed rhythms. Long testing steps before the first gust, a suspension
// with the passing bird, and small groups of 3, 4 and 5 on the northward run.
static constexpr double actA[]={5.08,6.035,7.113,8.152,9.244,10.279,11.407,12.379,13.321,14.476,15.672,16.759,17.798,18.844,20.02,21.145,22.338,23.359,24.323,25.37,26.514,27.795,29.024,30.176,31.156,32.213,33.238,34.415,35.499,36.646,37.794,38.852,39.871,40.862,41.746,42.588,43.471,44.385,45.412,46.393,47.351,48.268,49.129,50.107,51.38,52.781};
static constexpr double actB[]={79.083,80.141,81.218,82.19,83.19,84.197,85.157,86.05,86.965,87.892,88.708,89.492,90.192,90.922,91.627,92.383,93.15,93.963,94.765,95.462,96.189,96.94,97.715,98.464,99.182,99.922,100.65,101.409,102.191,102.931,103.728,104.553,105.454,106.239,107.006,107.874,108.737,109.657,110.677,112.1};
static constexpr double actC[]={122.958,123.89,124.824,125.728,126.592,127.394,128.19,129.095,129.921,130.681,131.511,132.32,133.21,134.071,134.83,135.66,136.557,137.352,138.18,139.012,139.8,140.62,141.49,142.34,143.179,144.028,144.851,145.673,146.534,147.39,148.245,149.123,150.07,150.953,151.817,152.657,153.55};
template<size_t N> struct Walk {
 std::array<Landing,N+2> marks;
 int facing,first;
 double start;
 Walk(int act,const double (&times)[N]){
   facing=act==2?-1:1;
   first=act==2?right:left;
   start=act==0?3.61:act==1?77.591:122.;
   marks[0]={start-1.,act==0?prelude:act==1?pauseRear:pivotOut};
   marks[1]={start,act==0?mark:act==1?pauseFront:turnedFront};
   for(size_t i=0;i<N;i++){
     double dt=i+1<N?times[i+1]-times[i]:times[i]-times[i-1];
     double x=crossing(times[i]+dt*.476);
     if(act==0){
       constexpr double firstSteps[]={mark2,.659,1.141,1.631,2.116,2.586,3.055,3.514};
       constexpr double lastSteps[]={17.622,18.119,18.565,19.028,19.423,19.772,20.08,pauseRear,pauseFront};
       if(i<std::size(firstSteps))x=firstSteps[i];
       if(i>=N-std::size(lastSteps))x=lastSteps[i-N+std::size(lastSteps)];
     }else if(act==1){
       constexpr double firstSteps[]={21.165,21.506,21.903,22.315,22.759,23.254,23.762,24.227,24.626};
       constexpr double lastSteps[]={37.948,38.374,38.769,pivotBack,pivotFront};
       if(i<std::size(firstSteps))x=firstSteps[i];
       if(i>=N-std::size(lastSteps))x=lastSteps[i-N+std::size(lastSteps)];
     }else{
       constexpr double firstSteps[]={38.806,38.334,37.891,37.429,36.98,36.544,36.083,35.609};
       if(i<std::size(firstSteps))x=firstSteps[i];
     }
     marks[i+2]={times[i],x};
   }
 }
 int index(int i)const{return (i+first)%2;}
 double toeOff(int j)const{
   // Waiting for enough weight in the foot ahead before lifting our heel.
   if(j==2)return start+.324;
   double dt=marks[j].t-marks[j-1].t;
   return marks[j-1].t+dt*(.244+.019*drift(.85*j));
 }
};
inline const auto& firstWalk(){static const Walk a(0,actA);return a;}
inline const auto& secondWalk(){static const Walk a(1,actB);return a;}
inline const auto& lastWalk(){static const Walk a(2,actC);return a;}
struct Slipper{
 double x=0,z=0,air=0,tip=0,roll=0,yaw=0,weight=0,rock=0,curl=0;
 // x = flat shoe centre, z=offset relative to the cable, air=min gap,
 // tip = angle of its long axis to the local slope. rock = centre
 // about which to raise the heel, curl = break of leather at ball, rad.
};
struct Beat{
 Slipper shoe[2];
 double cx=0,cz=0,ax=0,cycle=0,stride=0,lilt=0,down=0,catchup=0;
 double strideRise=0,osc=0,pressure=0,force=1,side=0,pace=0;
 double pivot=0,plie=0,pitch=0,knee=0,kneel=0,lower=0,heel=0;
 double yaw=0,comX=0,motion=0,stance=0;
 Beat(double t);
 template<size_t N> void traverse(double t,const Walk<N>& walk);
 void bow(double t);
 void about(double t);
 Load load()const{return {pressure,force,side};}
};
}
