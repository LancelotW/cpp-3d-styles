#pragma once
#include "atelier.h"
namespace edition::wood{
struct View{
 const char *shot;
 double f,t,u;
 double x=900,y=600,z=1,roll=0,time=0,wind=0,live=0;
 int w,h;
 bool print=false,sealed=false,only=false,flight=false;
 View(const char* s,double frame,int count,int width,int height):shot(s),f(frame),t(frame/24.),u(frame/(std::max(2,count)-1.)),w(width),h(height){ }
 bool on(const char* s)const{return is(shot,s);}
 double lens(double d)const{return 1.0+(z-1)*(.18+.82*d);}
 void project(Ctx c,double d=1)const{
  shift(c,900,600);
  if(roll!=0)CGContextRotateCTM(c,roll);
  double r=lens(d);scale(c,r,r);shift(c,-900-(x-900)*d,-600-(y-600)*d);
 }
 Pt film(Pt v,double d=1)const{
  Pt a={v.x-900-(x-900)*d,v.y-600-(y-600)*d};a=a*lens(d);
  double cs=cos(roll),sn=sin(roll);
  return {900+cs*a.x-sn*a.y,600+sn*a.x+cs*a.y};
 }
 Pt inv(Pt v,double d=1)const{
  Pt a={v.x-900,v.y-600};a=a*(1./lens(d));double cs=cos(roll),sn=sin(roll);
  return {900+(x-900)*d+cs*a.x+sn*a.y,600+(y-600)*d-sn*a.x+cs*a.y};
 }
};
inline void blade(Ctx c,Pt a,Pt b,Pt d,double w,double base=.24,double end=.008){
 Pt p=(b-a).unit().perp()*w,q=(d-b).unit().perp()*w;
 Pt m=(p+q)*.5;
 M(c,a+p*base);Q(c,b+m,d+q*end);L(c,d-q*end);Q(c,b-m,a-p*base);close(c);
}
inline void cut(Ctx c,Pt a,Pt b,double w,double curve=0){
 Pt p=(b-a).unit().perp();blade(c,a,lerp(a,b,.45)+p*curve,b,w,.06);
}
inline Pt polar(double a,double len){return {cos(a)*len,sin(a)*len};}
inline void hair(Ctx c,Pt a,Pt b){M(c,a);L(c,b);}
inline void linecut(Ctx c,double x,double y,double len,double w,double slope=0,double bend=0){
 M(c,x,y);C(c,x+len*.19,y-w+bend,x+len*.81,y-w*.5+slope+bend,x+len,y+slope);
 C(c,x+len*.7,y+w*.6+bend+slope,x+len*.12,y+w*.78+bend,x,y);close(c);
}
inline void drift(Ctx c,double x,double y,double len,double h){
 M(c,x,y);C(c,x+len*.3,y-h*.1,x+len*.22,y-h*.86,x+len*.47,y-h*.4);
 C(c,x+len*.55,y-h*1.12,x+len*.73,y-h*1.03,x+len*.76,y-h*.4);
 C(c,x+len*.8,y-h*.23,x+len*.91,y-h*.16,x+len,y);
 Q(c,x+len*.67,y+h*.6,x,y);close(c);
}
inline void cloud(Ctx c,Pt a,double length,double thick,double tilt,double shear,Ink color,double alpha,uint32_t key){
 Dice r(key);push(c);shift(c,a.x,a.y);CGContextRotateCTM(c,tilt);
 fill(c,color,alpha*.7);
 M(c,0,0);C(c,length*.21,-thick*.31,length*.29,-thick*.45,length*.43,-thick*.63);
 C(c,length*.59,-thick*.83,length*.62,-thick*.3,length*.72,-thick*.32);
 C(c,length*.83,-thick*.33,length*.92,-thick*.15,length,0);
 Q(c,length*.62,thick*.07,length*.47,0);
 C(c,length*.33,-thick*.15,length*.12,thick*.14,0,0);solid(c);
 for(int i=0;i<13;i++){
  double l=length*r(.06,.78),x=r(-.12*length,length-l),y=r(-.63,1.15)*thick;
  fill(c,color,r(.15,.98)*alpha);linecut(c,x+shear*y,y,l,r(.65,3.2)*thick/12.,r(-1,1),r(-1.3,1.3));solid(c);
 }
 pop(c);
}
inline double wrinkle(double t,int seed){
 int i=(int)std::floor(t);double k=t-i;
 double a=stir(i*35723u+seed)*4.65661287e-10-1,b=stir((i+1)*35723u+seed)*4.65661287e-10-1;
 return mix(a,b,k*k*(3-2*k));
}
inline void sky(Ctx c,const View& v,double distance=0){
 push(c);v.project(c,.35);
 wash(c,0x2d577a,0xf8eaca,-44,410);
 push(c);clip(c,-4000,-1350,8000,1580);
 wash(c,0x183958,0x98b1ba,-8,230,.45);pop(c);
 push(c);clip(c,-4000,230,8000,700);
 wash(c,0x98b1ba,0xf5deb2,230,535,.28);pop(c);
 pop(c);
 push(c);v.project(c,.43);
 shift(c,-distance*.38,0);
 const double sx=952,sy=437,sr=365;
 fill(c,0xd07b44,.64);dot(c,sx-.85,sy+1.,sr+1.6,sr+1.2);
 push(c);
 CGContextAddEllipseInRect(c,CGRectMake(sx-sr,sy-sr,sr*2,sr*2));CGContextClip(c);
 wash(c,0xd6492b,0xffbc70,88,620);
 push(c);clip(c,sx-sr,187,2*sr,640);wash(c,0xdf6637,0xffc676,187,572,.37);pop(c);
 Dice r(998);
 for(int i=0;i<125;i++){
  double y=r(sy-sr,sy+sr*.6),x=r(sx-sr*1.2,sx+sr*.9);
  fill(c,i%5==0?0xa33220:0xfcdc96,r(.045,.15));
  linecut(c,x,y,r(40,410),r(.45,2.35),r(-4.,3.5),r(-2,2));solid(c);
 }
 pop(c);pop(c);
 push(c);v.project(c,.49);
 shift(c,-distance*.48+v.time*1.6,0);
 cloud(c,{-210,143},849,24,.003,-2,0xffe4bf,.39,3551);
 cloud(c,{-190,171},556,11,-.003,-1.6,0xfff2d6,.51,342);
 cloud(c,{446,178},239,4,-.006,-3,0xffeac9,.4,3482);
 cloud(c,{1075,224},798,29,-.019,-3,0xffedce,.7,345);
 cloud(c,{992,245},544,8,-.008,-2,0xffeecb,.56,786);
 cloud(c,{1418,146},641,14,-.008,-1,0xf5eed5,.33,787);
 cloud(c,{192,365},1010,21,-.012,-2,0xffe1a7,.51,7431);
 cloud(c,{231,388},627,8,-.005,-1,0xfff0ce,.44,7127);
 cloud(c,{657,436},960,34,-.008,-1.7,0xffe0af,.57,4216);
 cloud(c,{734,453},612,6,-.015,-2,0xffefcf,.56,1125);
 pop(c);
}
} // namespace
