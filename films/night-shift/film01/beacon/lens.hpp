#pragma once
#include "mesh.hpp"

struct Sample {
 V c;
 float a=0.f;
 Sample operator+(Sample o)const{return {c+o.c,a+o.a};}
 Sample operator-(Sample o)const{return {c-o.c,a-o.a};}
 Sample operator*(float f)const{return {c*f,a*f};}
 Sample &operator+=(Sample o){c+=o.c;a+=o.a;return *this;}
};
struct Lens{
 const Camera&cam;
 int w,h;
 vector<Sample> temp;
 vector<float> radius;
 Lens(const Camera&cam):cam(cam),w(cam.w),h(cam.h),temp(w*h),radius(w*h){}
 // Running chord integrals. Two normalized passes on each axis approximate
 // the distribution across the iris. Work in premultiplied linear light so
 // that the blurred edge of the fixture covers the runway behind it.
 void pass(vector<Sample>&source,vector<Sample>&dest,bool alongX,float size,int begin,int end){
  int length=alongX?end-begin:h,lines=alongX?h:end-begin,step=alongX?1:w,spacing=alongX?w:1;
  vector<Sample> sums(length+1);
  for(int i=0;i<lines;i++){
   int base=i*spacing+begin;
   for(int j=0,k=base;j<length;j++,k+=step)sums[j+1]=sums[j]+source[k];
   auto integral=[&](float x){
    int k=std::clamp(int(x),0,length-1);
    return sums[k]+source[base+k*step]*(x-k);
   };
   for(int j=0,k=base;j<length;j++,k+=step){
    float r=radius[k]*size;
    if(r<.51f)dest[k]=source[k];
    else dest[k]=(integral(j+.5f+r)-integral(j+.5f-r))*(.5f/r);
   }
  }
 }
 void develop(vector<Sample>&im,int x0=0,int x1=-1){
  if(x1<0)x1=w;
  pass(im,temp,true,.692f,x0,x1);pass(temp,im,false,.678f,x0,x1);
  pass(im,temp,true,.497f,x0,x1);pass(temp,im,false,.491f,x0,x1);
 }
 float ambientOcclusion(const Filmback&film,int x,int y,V n,V pos,float depth)const{
  constexpr int count=16;
  constexpr float offset[count][2]={
   {-1.8f,.41f},{1.04f,-2.1f},{1.31f,2.64f},{-3.2f,-2.6f},
   {-1.44f,4.3f},{5.4f,-1.69f},{-5.3f,2.97f},{2.74f,-6.51f},
   {3.52f,7.77f},{-9.6f,-4.7f},{11.2f,2.41f},{-3.2f,-12.44f},
   {-12.6f,10.1f},{13.2f,-12.1f},{6.3f,17.8f},{-19.48f,2.3f}};
  float factor=cam.f/depth,amount=0.f;
  for(auto&o:offset){
   int ix=int(x+.5f+factor*o[0]),iy=int(y+.5f+factor*o[1]);
   if(unsigned(ix)>=unsigned(w)||unsigned(iy)>=unsigned(h))continue;
   const Hit&other=film.pixel[iy*w+ix];if(other.inv<.0001f)continue;
   float z=1.f/other.inv;
   if(abs(z-depth)>58)continue;
   V q=cam.eye+cam.ray(ix+.5f,iy+.5f)*z;
   V delta=q-pos;
   float d2=delta.l2();
   float facing=sat(dot(delta,n)/sqrtf(d2+.12f)-.08f);
   float trans=other.kind==Surface::glass?.56f:1.f;
   amount+=facing*trans/(1.f+d2*.0013f);
  }
  return max(.17f,1.f-2.03f*amount/count);
 }
 Sample bilinear(const vector<Sample>&im,float u,float v)const{
  u=std::clamp(u,0.f,w-1.001f);v=std::clamp(v,0.f,h-1.001f);
  int a=int(u),b=int(v),i=a+b*w;u-=a;v-=b;
  return mix(mix(im[i],im[i+1],u),mix(im[i+w],im[i+w+1],u),v);
 }
 // Integrate movement during a short shutter. Reproject the same piece of
 // glass at the two ends of the exposure, without blending voltage events.
 void motion(vector<Sample>&im,int begin,int end,float distance){
  float halfExposure=.103f+.052f*ss(42.f,51.f,cam.frame);
  Camera open(w,h,cam.frame-halfExposure),shut(w,h,cam.frame+halfExposure);
  for(int y=0;y<h;y++)for(int x=begin;x<end;x++){
   int i=y*w+x;
   V p=cam.eye+cam.ray(x+.5f,y+.5f)*distance;
   V delta=shut.project(p)-open.project(p);delta.z=0.f;
   int taps=std::clamp(1+int(delta.len()*1.32f),1,13);
   Sample sum{};
   if(taps==1)sum=im[i];
   else{
    for(int j=0;j<taps;j++){
     float k=(j+.5f)/taps-.5f;
     sum+=bilinear(im,x+delta.x*k,y+delta.y*k);
    }
    sum=sum*(1.f/taps);
   }
   temp[i]=sum;
  }
  for(int y=0;y<h;y++)std::copy(temp.begin()+y*w+begin,temp.begin()+y*w+end,im.begin()+y*w+begin);
 }
 vector<u8> finish(vector<Sample>&im,int width,int height){
  vector<u8> data(size_t(width)*height*3);
  float sx=float(w)/width,sy=float(h)/height;
  auto toByte=[](float x){
   x=max(2.1f,x);float v=sqrtf(x/(1.f+x/64900.f));
   v-=3.4f*ss(2.f,11.f,v)*ss(74.f,38.f,v);
   return u8(min(255.f,v+.5f));
  };
  for(int y=0,i=0;y<height;y++)for(int x=0;x<width;x++,i+=3){
   float u=(x+.5f)*sx-.5f,v=(y+.5f)*sy-.5f;
   float dx=(x+.5f)/width-.5f,dy=(y+.5f)/height-.5f;
   V c=bilinear(im,u,v).c;
   float fall=1.f-.48f*dx*dx-.39f*dy*dy;
   c*=fall;
   data[i]=toByte(c.x);data[i+1]=toByte(c.y);data[i+2]=toByte(c.z);
  }
  return data;
 }
};
