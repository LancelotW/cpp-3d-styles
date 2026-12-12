#pragma once
// Numeric camera tests. The public --tests path accepts a single optional
// optical override per frame. The production six-argument call never sets it.
namespace choice {
struct Trial {
 int mode=0;float f=0,roll=0,aperture=0,depth=0;
 V from,to;
 void parse(const char* data){
  mode=0;if(!data)return;
  auto n=std::sscanf(data,"%d,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f",&mode,&f,&from.x,&from.y,&from.z,&to.x,&to.y,&to.z,&depth,&aperture,&roll);
  if(n!=11){fprintf(stderr,"bad camera test %s\n",data);std::exit(3);}
 }
 Lens tune(const Lens& original,float t)const{
  if(!mode)return original;
  Basis base;
  auto w=act(t,0),r=act(t,1);
  if(mode==2)base=w;
  if(mode==3)base=r;
  if(mode==4)base=road(.5f*(w.station+r.station));
  V p=base.point(from),q=base.point(to);
  if(mode==5)p+=original.p,q+=original.p+original.f*original.focus;
  Lens c=aim(p,q,q,original.w,original.h,f,roll);
  c.shutter=original.shutter;c.exposure=original.exposure;c.aperture=aperture;
  if(depth>0)c.focus=depth;c.nearZ=.005f;return c;
 }
};
inline Trial trial;
}
