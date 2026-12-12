#pragma once
#include "pigment.hpp"
namespace ford {
constexpr int W=2048,H=1312,FPS=24;
constexpr int RED=1,BLUE=-1;
enum class Shot {tremor,madder,indigo,crowns,ford,charge,check,orders,distance,question,old,below,little,summer,signal,first,second,trumpet,dignity,evening,regalia,memory};
constexpr const char* names[]={"tremor","madder","indigo","crowns","ford","charge","check","orders","distance","question","old","below","little","summer","signal","first","second","trumpet","dignity","evening","regalia","memory"};
constexpr int seconds[]={0,7,16,25,35,46,58,67,75,85,95,105,117,131,141,149,160,171,180,190,202,209,216};
inline double riverAxis(double z){return .13*z+(.36*z)*sin(z*.00036);}
inline double shoreX(int side,double z=0){
   return riverAxis(z)-side*(2050.+z*(.091+.072*sin(z*.00065+side*.32)));
}
inline double bed(double x,double z=0){
   int s=x<riverAxis(z)?RED:BLUE;
   double a=s*(shoreX(s,z)-x);
   return 32.*step(0.,-310.,a)-.041*max(0.,a);
}
struct View {
   Shot shot=Shot::tremor;
   int frame=0,global=0;
   double t=0,local=0;
   P center={0,-220};
   double span=1520.,pitch=.34,focus=12300.;
   // artist-controlled insert index, -1 on unsplit takes
   int take=-1;
   bool calf=false;
   void set(Shot id,int f){
       shot=id;frame=f;global=f+24*seconds[int(id)];local=f/24.;t=global/24.;timeL=t;take=-1;
       calf=shot==Shot::below||shot==Shot::little||shot==Shot::summer;
   }
   void lens(P p,double width,double inclination=.34,double focal=12300.){
       center=p;span=width;pitch=inclination;focus=focal;
   }
   double zoom()const{return W/span;}
   double height()const{return span*H/W;}
   double left()const{return center.x-.5*span;}
   double right()const{return center.x+.5*span;}
   double top()const{return center.y-.5*height();}
   double bottom()const{return center.y+.5*height();}
   P film(P q)const{return (q-center)*zoom()+P{W*.5,H*.5};}
   P world(P q)const{return center+(q-P{W*.5,H*.5})/zoom();}
   Brush camera()const{return filmPlane().beneath(film({0,0}),{zoom(),0},{0,zoom()});}
   // Depth z is measured along the ford away from us. Ground points are
   // returned in the painting's xy chart, before framing the shot.
   double scale(double z)const{return focus/max(focus*.08,focus+z);}
   double waterY(double z)const{return -z*pitch*scale(z);}
   double depth(double y)const{return -y*focus/max(.0001,focus*pitch+y);}
   P project(double x,double y,double z=0)const{
       double k=scale(z);return {center.x+(x-center.x)*k,(y-pitch*z)*k};
   }
   P ground(double x,double z=0)const{return project(x,bed(x,z),z);}
   P bank(int side,double z)const{return project(shoreX(side,z),0,z);}
   bool sees(P p,double r=0)const{return p.x+r>=left()&&p.x-r<right()&&p.y+r>=top()&&p.y-r<bottom();}
};
inline View cam;
// The front rank calls into the atmosphere pass at its own place in the
// procession, so the powder raised by a farther horse stays behind it.
inline void (*sandstone)(const View&,int)=nullptr;
inline void screenOfDust(const View& v,int id){if(sandstone)sandstone(v,id);}
}
