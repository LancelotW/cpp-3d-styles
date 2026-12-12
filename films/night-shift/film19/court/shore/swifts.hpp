#pragma once
#include "color.hpp"
namespace shore::swifts {
using namespace ford;
// The long, very narrow outer wing sweeps back at the wrist. Bank, yaw,
// the intermittent wingbeat and the little opening of the tail are all
// separate. The birds are small enough that the silhouette has to do it.
struct Journey {
   P land;
   double h,roll;
};
struct Swift {
   const View&v;
   Journey pose;
   P forward;
   double pitch,size;
   int id;
   double moment;
   void draw(bool reflected=false)const{
      P position=pose.land;
      double k=v.scale(position.y);
      double sign=reflected?-1.:1.;
      P seat=v.project(position.x,-sign*pose.h,position.y);
      if(!v.sees(seat,36.*size*k))return;
      double magnification=size*k;
      Place local(seat,magnification);
      double extent=screen(41.);
      if(extent<.81)return;
      double phase=id*1.978;
      P along=forward.unit(),right=along.perp();
      auto onPage=[&](double x,double z,double h){
          // Differential of the perspective at this bird's depth.
          return P{x-(seat.x-v.center.x)*z/v.focus,-sign*h-v.pitch*z-seat.y*z/v.focus};
      };
      P f=onPage(along.x*cos(pitch),along.y*cos(pitch),sin(pitch));
      P lateral=onPage(right.x,right.y,0.);
      P up=onPage(-along.x*sin(pitch),-along.y*sin(pitch),cos(pitch));
      // A swift spends more time gliding than beating. A little tremble
      // travels on to the tip after the wrist has already come to rest.
      double drum=.77*cos(moment*3.43+phase)+.42*sin(moment*6.96+phase*.91);
      double beat=step(.041,.72,drum);
      double cycle=moment*(5.93+.52*rnd(id,726))*tau+phase;
      double flap=.72*sin(cycle)*beat;
      double diff=.29*cos(cycle+.314)*beat;
      double roll=pose.roll;
      double cloud=step(1920.,13400.,position.y);
      C dark=tint(0x20232b,0x53645d,cloud);
      C dusk=tint(0x2d2c33,0x667466,cloud);
      C slate=tint(0x474143,0x879180,cloud);
      C cream=tint(0xf8d997,0xb5ba8d,cloud);
      if(reflected){
          dark=0x295652;dusk=0x42746d;slate=0x6b9180;cream=0xdac38a;
      }
      auto wing=[&](int s){
          double elevation=.064+flap;
          double th=roll+s*elevation,k=roll+s*(elevation+diff-.168);
          P arm=(lateral*cos(th)+up*sin(th))*s;
          P prim=(lateral*cos(k)+up*sin(k))*s;
          P fold=(up*cos(th)-lateral*sin(th));
          P wrist=f*(4.43-.71*beat)+arm*(7.17-.54*diff)+fold*.56;
          P point=wrist+prim*(12.731-.817*abs(diff))-f*(11.34+1.23*beat);
          P trailing=wrist+prim*2.8-f*6.74;
          P root=f*3.71+arm*.77;
          Stroke wing(root);
          wing.Q(f*6.611+arm*4.16,wrist,5)
              .Q(wrist+prim*7.71-f*4.71,point,5)
              .Q(wrist+prim*5.21-f*7.01,trailing,5)
              .B(wrist-f*5.51+prim*.646,f*(-1.81)+arm*4.83,-f*2.48,5);
          C main=s==1?dark:dusk;
          paint(wing,main,extent>6.?dark:0,.384);
          if(extent>6.9){
              Stroke flight(wrist);
              flight.Q(wrist+prim*7.21-f*4.39,point,6).Q(trailing+prim*1.64,trailing,6);
              paint(flight,tint(main,slate,.31));
              taper(Stroke(root).Q(f*6.611+arm*4.16,wrist,5),shade(slate,s==1?.91:1.147),.491,.119);
              if(extent>13.)for(int j=0;j<4;j++){
                  P q=mix(point,trailing,.141+.264*j);
                  line(wrist-f*(.64+j*.86),q,slate,.094);
              }
          }else {
             line(root,wrist,main,1.931);
             taper(Stroke(wrist).Q(wrist+prim*7.4-f*4.1,point,6),main,2.41,.119);
          }
      };
      wing(1);
      P tall=(f.len()>.2?f.perp().unit():up.unit());
      if(tall.y<0)tall=-tall;
      double spread=.84+.57*sin(moment*2.66+phase);
      P wheel=lateral*cos(roll)+up*sin(roll);
      for(int s:{-1,1}){
          P tip=-f*9.44+wheel*(s*(1.331+spread*.81))+up*.96;
          P root=-f*2.96;
          paint({root+wheel*1.137*s,tip,-f*6.69-wheel*.56*s,root},dark);
          taper(Stroke(root).L(tip),dark,1.49,.06);
      }
      Stroke bird(f*7.541);
      bird.B(f*6.1-tall*1.23,f*4.25-tall*2.13,-f*.711-tall*1.629,5)
          .Q(-f*4.34-tall*1.14,-f*6.1,5).Q(-f*.21+tall*2.36,f*4.71+tall*1.421,5)
          .Q(f*6.14+tall*.57,f*7.541,4);
      paint(bird,dark);
      line(-f*4.19,f*4.96,dark,2.087);
      disk(f*4.63,1.91,dusk,dark,.29);
      wing(-1);
      if(extent>6.31){
          blade(f*2.57+tall*1.03,f*4.74+tall*1.83,f*6.16+tall*.792,1.114,cream);
          blade(f*3.91-tall*1.17,f*5.93-tall*1.674,f*6.77-tall*.48,.526,slate);
          if(extent>17.2)disk(f*5.47-tall*.55,.319,cream);
      }
   }
};
template<class Path>
inline void flight(const View&v,int id,double size,const Path&up,bool mirror=false){
   Journey a=up(v.t-.013),b=up(v.t+.013),mark=up(v.t);
   P f=b.land-a.land;
   double pitch=atan2(b.h-a.h,max(.371,f.len()));
   Swift bird{v,mark,f.unit(),pitch,size,id,v.t};
   if(mirror&&mark.h<73.){
      double alpha=step(71.,.0,mark.h);
      {Opacity veil(.427*alpha);bird.draw(true);}
   }
   bird.draw(false);
}
inline void terrace(const View&v){
   if(v.shot==Shot::indigo&&v.t>18.6){
       // A trio rise out of the willows just as the whole road opens out.
       for(int k=0;k<3;k++){
           auto path=[=](double t){
              double f=(t-18.217-.211*k)*.189;
              double x=1855.+4784.*sin(f*2.311)-1724.*sq(f);
              double z=1530.+3710.*f+628.*sq(f);
              double h=61.+239.*sin(f*5.711)+3311.*sq(f);
              double wind=.54*sin(t*2.72+2.3*k)+.239*cos(t*3.713-k);
              P p={x+119.*cos(k*3.94+6.17*f),z+97.*k+186.*wind};
              return Journey{p,h+49.*k+27.*wind,-.38-.61*sin(f*5.217+1.145*k)};
           };
           flight(v,401+k,k==0?1.81:1.571,path);
       }
   }
   if(v.shot==Shot::ford&&v.take==0){
       // First the high, almost invisible birds over the two flags, then
       // the three nearer to the lens crossing the gold of the sky.
       for(int k=0;k<7;k++){
          double hold=k*1.178+2.034;
          auto path=[=](double t){
              double u=(t-35.)*.843+hold;
              double a=1574.+124.*cos(k*1.67);
              return Journey{{-1211.+a*cos(u)+133.*k,4691.+1423.*sin(u)+173.*k},
                     3796.+411.*sin(u)+171.*k,.431+.397*sin(u*2.241+k)};
          };
          flight(v,426+k,1.296+.373*rnd(k,917),path);
       }
       for(int k=0;k<4;k++){
           auto path=[=](double t){
              double d=t-35.-.131*k;
              double p=sin(1.716*d+.47*k);
              double x=-5150.+1841.*d+368.*sin(1.393*d+.291*k)+57.*k;
              double z=-1382.+741.*d+213.*p+111.*k;
              double height=5906.-1267.*sin(.661*d+.046*k)-484.*d+116.*k;
              double roll=-.616-.354*sin(1.69*d+.27*k)+.33*cos(4.137*d+1.2*k);
              return Journey{{x,z},height+83.*p+536.*exp(-sq((d-.62)/1.28)),roll};
           };
           flight(v,1042+k,2.48+.43*rnd(k,981),path);
       }
   }
}
inline void skimming(const View&v){
    if(v.shot!=Shot::evening||v.take!=1||v.t>198.6)return;
    double t=v.t-195.18;
    // The low bird leaves three small arcs, already opening when it rises.
    if(t>0.&&t<1.661){
       for(int i=0;i<3;i++){
           double age=t-.061*i;
           if(age<=0.)continue;
           P p=v.project(-575.+i*129.+age*1.7,0.,2890.+i*11.7-age*1.52);
           double k=v.scale(2890.);
           double r=(4.+age*49.41)*k;
           double q=v.pitch*.82;
           {Opacity dark(.53*step(1.463,.017,age));
             arc(p,{r,0},{0.,r*q},.41,5.71,0x285350,2.3*k,26);}
           {Opacity light(.81*step(1.581,.0,age));
             arc(p-P{0.,2.1*k},{r,0},{0.,r*q},.057,2.984,glisterWhite,1.81*k,21);
             arc(p+P{0.,.83*k},{r*.93,0},{0.,r*q},3.73,5.713,0xffefbb,.97*k,16);}
       }
    }
    for(int k=0;k<2;k++){
        auto path=[=](double time){
           double d=time-195.18-.268*k;
           double x=-575.+1653.*d+293.*sin(d*1.57),z=2890.+d*(401.-31.*d)+276.*k;
           if(d<0.){
              // The two have come up the river, banking past the sandstone,
              // then turn through a right angle to drink. The low point
              // stays in open water, well out from the trunks on the bank.
              x+=963.*log(cosh(2.388*d));
              z-=1710.*log(cosh(1.19*d));
           }
           double h=10.4+(174.+61.*k)*d*d+124.*k+46.*k*sin(d*4.11);
           return Journey{{x,z},h,(k?-.91:-.291)+.593*sin(3.271*d+1.348*k)};
        };
        flight(v,5301+k,1.641-.176*k,path,k==0);
    }
}
inline void pass(const View&v){terrace(v);skimming(v);}
}
