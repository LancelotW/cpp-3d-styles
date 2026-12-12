#pragma once
#include "action.hx"
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iomanip>
#include <random>
#include <stdexcept>
#include <chrono>
namespace wagon {
#include "shared/rover.cpp"
}
inline V colorSq(V col){return col*col;}
void heroBody(Geometry&g,Geometry&glass,const Car&car,const Slate&slate,const Camera&camera){
 wagon::Set set;
 wagon::RoverPose p;
 p.lod=slate.shot==WINK||slate.shot==LEAD||slate.shot==RUNWAY?0:1;
 if(car.style<0){
  p.yellow=car.style==-1?wagon::V{.282f,.048f,.019f}:wagon::V{.423f,.506f,.461f};
  p.roof=p.yellow*.753f;p.lod=(camera.e-car.o).len()<57.2f?1:2;
 }
 p.power=car.light;p.pitch=car.dip;p.steer=car.steer;p.rotation=car.motion/.381f;
 p.shake=.00117f*sin(slate.sec*39.63f);p.gesture=slate.shot==WINK?.91f*(ss(.06f,.266f,slate.t)-ss(.496f,.741f,slate.t)):.22f*ss(.1f,.44f,slate.t);
 wagon::rover(set,p);
 auto trn=[&](wagon::V v)->V{return {v.x,v.y,v.z};};
 auto make=[&](wagon::V v,wagon::V n){
  return Vert{car.o+car.axis(trn(v)),car.axis(trn(n)),{v.x,v.y}};
 };
 for(auto &t:set.ts){
  bool sheet=false;Kind k=CAR;
  V c=trn(t.m.c);
  switch(t.m.k){
   case wagon::WINDSCREEN: k=FROST;sheet=true;break;
   case wagon::SIDEGLASS: k=CRYSTAL;sheet=true;break;
   case wagon::ROOFSHELL:k=ENAMEL;break;
   case wagon::FLANK:k=CAR;break;
   case wagon::REFLECTOR:case wagon::RIM:k=RIM;break;
   case wagon::PAINT:k=BADGE;break;
   case wagon::LIGHT:k=LENS;break;
   case wagon::INDICATOR:k=EYE;break;
   case wagon::BRAKE:k=BRAKE;break;
   case wagon::TIRE:case wagon::BLK:case wagon::CHASSIS:k=TIRE;break;
   case wagon::FLESH:k=FACE;break;
   case wagon::DRIVERCLOTH:case wagon::VELVET:k=CLOTH;break;
   case wagon::GALVANIZED:case wagon::STEEL:case wagon::METAL:case wagon::MIRROR:k=METAL;break;
   case wagon::PANE:k=GLASS;break;
   default:k=BADGE;break;
  }
  if(car.style<0&&sheet){k=GLASS;sheet=false;}
  if(car.style<0&&k==LENS)k=LAMP;
  auto &dst=sheet?glass:g;
  dst.tri(make(t.p,t.np),make(t.q,t.nq),make(t.r,t.nr),Mat{k,c,t.m.b});
 }
}
void runabout(Geometry&g,const Car&car,const Camera&cam){
 const int type=car.style;
 bool van=type>=3,estate=type==2||type==4,pickup=type==5;
 float length=car.nose()-.057f,hood=van?.986f:.825f,top=van?(type==3?2.09f:1.834f):1.457f;
 float w=van?.861f:.828f;
 static const U paints[]={0x77352b,0x576978,0xc4bcb0,0x3a4152,0x742c2a,0x475649,0x827668,0x71796d,0xc9b58d,0x274258,0x682e2e,0x39494c,0xa49684};
 auto c=colorSq(rgb(paints[int(car.seed*17)%13]));
 const bool detailed=(cam.e-car.o).len()<112;
 Mat body{CAR,c},rubber{TIRE,V{.011f,.011f,.009f}},silver{METAL,V{.241f,.244f,.239f}},glass{GLASS,V{.06f,.073f,.084f}};
 auto pt=[&](float x,float y,float z){return car.at(x,y,z);};
 auto box=[&](float x,float y,float z,float a,float b,float c,Mat m){g.brick(pt(x,y,z),car.x*(a*.5f),Y*(b*.5f),car.d*(c*.5f),m);};
 auto bar=[&](V a,V b,float r,Mat m){g.stick(a,b,r,m,5);};
 // Angled three-box and short and long wheelbase estate body sections.
 struct Section{float y,width,nose,back;};
 float baseN=van?(pickup?.63f:1.42f):.986f,baseB=estate||type==3?-length+.11f:pickup?-.394f:-1.308f;
 vector<Section> rings{{.235f,w-.101f,length-.204f,-length+.204f},{.375f,w-.017f,length-.023f,-length+.027f},{hood-.071f,w,length,-length},{hood,w-.021f,length-.082f,-length+.071f},{hood+.028f,w-.036f,baseN,baseB},{top-.047f,w-.14f,baseN-(van?.276f:.584f),baseB+(estate||van?.123f:.391f)},{top,w-.201f,baseN-(van?.34f:.658f),baseB+(estate||van?.198f:.492f)}};
 auto corner=[&](int i,float s,float front){auto&r=rings[i];return pt(r.width*s,r.y,front>0?r.nose:r.back);};
 for(int i=1;i<rings.size();i++){
  Mat paint=i==5?glass:body;
  for(float side:{-1.f,1.f}){
   g.quad(corner(i-1,side,-1),corner(i-1,side,1),corner(i,side,1),corner(i,side,-1),paint);
   g.quad(corner(i-1,-1,side),corner(i-1,1,side),corner(i,1,side),corner(i,-1,side),paint);
  }
 }
 g.quad(corner(6,-1,1),corner(6,1,1),corner(6,1,-1),corner(6,-1,-1),body);
 box(0,.427f,length,1.672f,.096f,.085f,silver);
 box(0,.443f,-length,1.671f,.084f,.106f,silver);
 box(0,car.lamps(),length+.017f,.876f,van?.22f:.21f,.034f,rubber);
 box(0,.352f,length+.053f,.427f,.107f,.014f,{PLATE,V{.29f,.241f,.18f}});
 for(float side:{-1.f,1.f}){
  box(side*car.offset(),car.lamps(),length+.014f,.301f,.173f,.067f,silver);
  box(side*car.offset(),car.lamps(),length+.053f,.261f,.136f,.01f,{LAMP,car.light*car.color()*14.5f+V{.048f,.047f,.044f}});
  box(side*.633f,.723f,-length,.273f,.147f,.087f,{BRAKE,navred*car.light});
  for(int s:{1,-1})bar(corner(4,side,s),corner(5,side,s),s==1?.036f:.064f,body);
  if(estate||van)bar(mix(corner(4,side,1),corner(4,side,-1),.62f),mix(corner(5,side,1),corner(5,side,-1),.62f),.048f,body);
  if(detailed){
   bar(mix(corner(4,side,1),corner(4,side,-1),.389f),mix(corner(5,side,1),corner(5,side,-1),.389f),.039f,rubber);
   bar(corner(4,side,1),corner(4,side,-1),.019f,silver);
   box(.918f*side,hood+.11f,baseN-.133f,.215f,.117f,.103f,rubber);
   if(estate||van){
    bar(corner(6,side,1)+Y*.051f,corner(6,side,-1)+Y*.051f,.016f,silver);
    for(float p:{.21f,.81f}){
     V a=mix(corner(6,side,1),corner(6,side,-1),p);bar(a,a+Y*.063f,.014f,rubber);
    }
   }
   for(int j=0;j<4;j++)box(0,car.lamps()+.05f-j*.039f,length+.036f,.866f,.01f,.017f,silver);
   box(side*w,.565f,0,.023f,.051f,length*1.82f,rubber);
  }
  for(int s:{1,-1}){
   V hub=pt(side*(w-.026f),.323f,s*length*.636f);
   g.stick(hub-car.x*(side*.151f),hub+car.x*(side*.031f),.339f,rubber,detailed?16:7);
   g.ell(hub+car.x*(side*.023f),{.093f,.327f,.326f},rubber,detailed?16:6,car.x,Y,car.d);
   if(detailed)g.ell(hub+car.x*(side*.107f),{.041f,.193f,.193f},silver,12,car.x,Y,car.d);
  }
 }
}
