#pragma once
// Nothing touches. The tremor shakes one lengthening drop free under the
// wing. Integrate the image of the rail in that bead over a short shutter.
namespace choice {
inline void thread(Scene& s,Stage& stage,const Lens& lens){
 constexpr float start=57.547f;
 if(s.time<start-.197f||s.time>start+.464f)return;
 defocus(s,stage,lens);
 for(auto& a:stage.motion)a.dof=0;
 struct Vessel {float delay;V offset;float radius;float length;};
 constexpr Vessel beads[]={{0,{0,0,0},.00239f,1.44f},{.023f,{.0002f,-.0003f,-.0007f},.00108f,1.56f},{.061f,{-.0004f,0,.00019f},.00077f,1.20f}};
 const Car& r=s.car[1];
 const V local(.987f,.8075f,.493f);
 constexpr int N=11;
 for(auto b:beads)for(int j=0;j<N;j++){
  float delta=lens.shutter*((j+.5f)/N-.5f)/48.f;
  float age=s.time+delta-start-b.delay;
  if(b.delay>0&&age<0)continue;
  float hang=smooth(-.194f,-.003f,age);
  float t=std::max(0.f,age);
  V p0=coach(r,local+b.offset);
  V p=p0+V(.016f*t,-4.903f*t*t-.064f*t-.0042f*hang,.018f*t);
  if(p.y<0)continue;
  V m=s.cam.project(p),old=s.prevCam.project(p);
  m+=(m-old)*(48*delta);
  float real=(.32f+.68f*hang)*b.radius*lens.focal/m.z;
  float blur=.49f*lens.aperture*lens.focal*fabsf(1.f/m.z-1.f/lens.focus);
  float rad=sqrtf(sq(real)+sq(blur)+.37f);
  float alpha=std::min(1.f,sq(real/rad))*(2.21f/N);
  float vertical=rad*(1+(b.length-1)*smooth(.243f,.007f,t));
  int left=std::max(0,int(m.x-rad-1)),right=std::min(s.w-1,int(m.x+rad+1));
  int top=std::max(0,int(m.y-vertical-1)),bottom=std::min(s.h-1,int(m.y+vertical+1));
  for(int y=top;y<=bottom;y++)for(int x=left;x<=right;x++){
   int k=y*s.w+x;if(s.depth[k]<m.z-.018f)continue;
   float a=(x+.5f-m.x)/rad,z=(y+.5f-m.y)/vertical;
   float q=a*a+z*z;if(q>1)continue;
   int ax=clampIx(int(m.x-a*.161f*s.w),s.w),ay=clampIx(int(m.y-z*.15f*s.w),s.h);
   V sky=s.image[ay*s.w+ax];
   float burn=bell((sq(a-.36f)+sq(z+.48f))/.064f);
   float lip=bell((q-.671f)/.217f)*sat(.16f+.9f*a+.81f*z);
   V out=sky*(.376f-.186f*q)+V(.012f,.014f,.017f)+V(1,.884f,.697f)*(burn*7.8f+lip*1.09f);
   s.image[k]=mix(s.image[k],out,smooth(1,.43f,q)*alpha);
  }
 }
}
}
