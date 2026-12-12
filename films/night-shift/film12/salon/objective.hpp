#pragma once
#include "diffusion.hpp"
// Single-element defocus before the director's film pass. Use the measured
// space to the painting or a chosen high spot of the carving. The artwork
// itself remains in focus when it fills the lens and becomes a world.
namespace optics {
void kernel(Picture& p,const Cues& c){
 const auto& cam=c.cam;
 int w=p.w,h=p.h;
 if(c.inPicture&&!c.fish)return;
 V target=cam.aim;
 if(c.morning)target=mix(cam.aim,V(1360,1705,72),ss(100.3f,101.37f,c.t));
 if(c.closing){
  float q=ss(.31f,2.23f,c.t);target=mix(asPos(c.p.eye),c.ball,q);
  target=mix(target,cam.aim,ss(2.2f,4.45f,c.t));
 }
 if(c.home&&c.t>93)target=mix(c.ball,asPos(c.p.eye),ss(94.4f,95.6f,c.t));
 float focus=cam.dep(target);
 float aperture=c.morning?.042f:c.closing?.021f:.016f;
 if(c.home)aperture*=ss(89.655f,90.47f,c.t);
 if(c.fish){
   float t=c.t-102.f;
   aperture=.02375f;
   if(t>=2.f&&t<3.7915f)aperture=.0271f;
   if(t<2.f)focus=cam.dep(V(-59.4f,-14.4f,1.04f))+ss(.712f,.021f,t)*20.f;
   if(t>=3.7915f){
     float hey=ss(4.08f,4.193f,t)*ss(4.431f,4.358f,t);
     focus-=2.78f+15.f*flash(t,4.265f,.148f);
     focus=mix(focus,cam.dep(c.irisFocus),hey*.924f);
     aperture=mix(aperture,.00441f,hey);
   }
 }
 float maxRadius=.025f*w;
 int taps=27;
 array<V,43> points;
 for(int i=0;i<taps;i++){
    float a=i*2.399963f,q=sqrtf((i+.44f)/taps);
    points[i]=V(.942f*q*cosf(a),q*sinf(a));
 }
 vector<float> coc(w*h);
 for(int k=0;k<w*h;k++){
   float d=max(p.z[k],.01f),r=abs(d-focus)*cam.scale*aperture;
   float radius=min(maxRadius,r*min(1.35f,cam.focus/d));
   coc[k]=radius;
 }
 Coating aura;
 if(c.morning&&cam.zoom<843) aura.deposit(p,focus,coc,ss(843,423,cam.zoom));
 vector<V> a(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  float r=coc[k];V core=p.rgb[k];
  if(r<=.57f){
    if(i==0||i==w-1||j==0||j==h-1){a[k]=core;continue;}
    a[k]=core*.754f+(p.rgb[k-1]+p.rgb[k+1]+p.rgb[k-w]+p.rgb[k+w])*.0615f;
    continue;
  }
  V q=core;
  float d=1.f;
  for(int n=0;n<taps;n++){
   V m=points[n]*r;
   int x=clamp(int(i+m.x+.5f),0,w-1),y=clamp(int(j+m.y+.5f),0,h-1);
   int l=x+y*w;
   float b=ss(.06f*r,.97f*r,coc[l]);
   if(p.z[l]+.6f/cam.scale<p.z[k]&&coc[l]<.45f*r)b*=.05f;
   q+=p.rgb[l]*b;d+=b;
  }
  a[k]=q/d;
 }
 // Smooth the aperture sampling grid over just one or two sensor pitches.
 auto& b=p.rgb;
 for(int t=0;t<2;t++){
   int step=t?w:1;
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int k=j*w+i;
    if((t?j:i)<2||(t?j:i)>=(t?h:w)-2){b[k]=a[k];continue;}
    float z=coc[k];if(z<1.f){b[k]=a[k];continue;}
    float t0=ss(1.f,4.f,z),t1=ss(4.f,8.f,z);
    V avg=(a[k-step]+a[k+step])*.5f;
    V avg2=(a[k-step*2]+a[k+step*2])*.5f;
    b[k]=mix(a[k],mix(avg,avg2,t1*.26f),.63f*t0);
   }
   a.swap(b);
 }
 b.swap(a);
 aura.expose(p,coc);
}
void dust(Picture&p,const Cues& c,const Illum& light){
 if(c.inPicture||c.fish)return;
 Rng gen(932);
 const auto& cam=c.cam;
 int N=770;
 for(int k=0;k<N;k++){
  float r=gen(.018f,.592f);float rate=gen(2.23f,18.11f),phase=gen(0,2*pi);
  V m(gen(-1640,3460)+54*sinf(c.t*.147f+phase),gen(-1640,2290)+rate*fmodf(c.t,75.f),gen(104,2390));
  V q=cam.proj(m);
  if(q.z<120.f||q.x<0||q.y<0||q.x>=p.w||q.y>=p.h)continue;
  float b=(.072f+light.beam(m.x+m.z*.19f,m.y-m.z*.22f))*light.spot;
  if(light.day>.1f)b+=light.sunlight(m.x,m.y,m.z)*.099f;
  if(b<.018f)continue;
  float radius=min(15.f,c.cam.w*.00027f+r*c.cam.f/q.z+abs(q.z-c.cam.focus)*c.cam.scale*.004f);
  V power=V(1,.81f,.48f)*(.58f*b*sq(.056f+r)/max(radius*radius*.93f,.65f));
  int rr=ceilf(radius*1.44f);
  for(int j=max(0,int(q.y)-rr);j<=min(int(q.y)+rr,p.h-1);j++)for(int i=max(0,int(q.x)-rr);i<=min(int(q.x)+rr,p.w-1);i++){
    float u=(sq(i-q.x)+sq(j-q.y))/sq(radius);
    if(u<2.f)p.rgb[i+j*p.w]+=power*expf(-2.f*u);
  }
 }
}
}
