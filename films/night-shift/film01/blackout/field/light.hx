#pragma once
#include "weather.hx"
struct Screen {
 int w,h;vector<V> pix;vector<float> distance;
 Screen(int w,int h):w(w),h(h),pix(w*h),distance(w*h,1e6f){}
 V at(int x,int y)const{return pix[std::clamp(x,0,w-1)+w*std::clamp(y,0,h-1)];}
 V bilinear(float x,float y)const{
  int a=floorf(x),b=floorf(y);float q=x-a,r=y-b;
  return mix(mix(at(a,b),at(a+1,b),q),mix(at(a,b+1),at(a+1,b+1),q),r);
 }
 void light(const Glow&glow,const Camera&cam,const Slate&s){
  V q=cam.project(glow.p);if(q.z<=.4f)return;
  float px=cam.fl*glow.radius/q.z;
  bool head=glow.mode==2;
  float core=max(.768f,px*.811f);
  float glowamp=1;
  if(glow.mode==0)core=max(1.074f,core);
  float strength=glow.gain;
  if(head||glow.mode==4){
   bool behind=glow.mode==4;
   int k=0;
   float n=1e9f;
   for(int i=0;i<s.cars.size();i++){
    float l=(glow.p-s.cars[i].o).len2();if(l<n){k=i;n=l;}
   }
   V v=unit(cam.e-glow.p);V d=s.cars[k].d;
   float angle=dot(v,d)*(behind?-1:1);
   if(angle<=.023f)return;
   strength*=ss(0,.719f,angle)*(.137f+.296f*sq(angle)+.811f*p8(angle)*p8(angle));
  }
  int a=roundf(q.x),b=roundf(q.y);
  if(a<0||a>=w||b<0||b>=h)return;
  float reach=q.z*.0047f+.141f;
  int visibility=0;
  for(int u=-1;u<2;u++)for(int v=-1;v<2;v++)visibility+=distance[std::clamp(a+u,0,w-1)+w*std::clamp(b+v,0,h-1)]+reach>q.z;
  if(!visibility)return;
  strength*=ss(0,6,visibility);
  float adjusted=ss(0,.773f,px),tiny=min(1.f,px*.99f);
  float opacity=glow.mode==0?.817f:head?.921f:1;
  float intensity=(head?26.f:glow.mode==1?8.f:12.f)*strength*opacity*(.21f+.79f*ss(.0f,.971f,px));
  float gain=strength*(head?.943f:.721f)*(1+min(1.f,px)*1.7f)*min(1.f,7.1f*px);
  float smallh=core*1.411f+w*(head?.00131f:.000781f);
  float spread=(head?.01797f:.0121f)*w+2.92f*core;
  float extent=2.46f*spread;
  float dx=(q.x-w*.5f)/w;
  float dy=(q.y-h*.5f)/w;
  for(int j=max(0,int(q.y-extent));j<min(h,int(q.y+extent+1));j++){
   float y=(j+.5f)-q.y;
   for(int i=max(0,int(q.x-extent*1.61f));i<min(w,int(q.x+extent*1.61f+1));i++){
    float x=(i+.5f)-q.x;float r2=x*x+y*y;
    float c=1/(1+r2/(smallh*smallh));
    float point=sq(sat(1-r2/(core*core*2.331f)));
    float halo=1/(1+r2/(spread*spread));
    float streak=0;
    if(head){
     float blade=1/(1+sq((y+x*.00271f)/max(.61f,float(w)*.00071f)));
     streak=blade*bell(x/(.776f*spread));
     float petal=bell((y-.54f*x)/(1+.047f*abs(x)))+bell((y+.549f*x)/(1+.047f*abs(x)));
     streak+=.184f*petal*bell(x/(.35f*spread));
    }
    float v=gain*(1.106f*c*c+.0341f*halo*halo+.074f*streak);
    pix[i+j*w]+=glow.c*(v+intensity*point);
   }
  }
 }
 void shaft(const Car&car,const Camera&camera,const Slate&s){
  if(car.light<=.01f)return;
  float front=dot(unit(camera.e-car.o),car.d);
  if((camera.e-car.o).len()>205)return;
  V origin=car.center();V axis=unit(car.d-Y*.051f);
  float width=.47f;V side=car.x;
  for(float sign:{-1.f,1.f}){
   V start=origin+side*(sign*car.offset());
   V p=camera.project(start);if(p.z<=.5f)continue;
   int count=s.shot==LEAD||s.shot==WINK?27:12;
   for(int j=0;j<count;j++){
    float f=(.27f+j)/count;
    float z=28.f*sq(f);float spread=(.086f+.199f*z);V target=start+axis*z;
    V q=camera.project(target);if(q.z<=1.21f)continue;
    float rad=min(w*.32f,camera.fl*spread/q.z);
    if(rad<.67f)continue;
    float energy=car.light*(.119f+.89f*::s(sq(front)))*bell(z*.229f)*(.93f+.069f*N(start.x*.39f+z,start.z))*.041f;
    float high=rad*.597f;
    for(int y=max(0,int(q.y-high));y<min(h,int(q.y+high));y++){
     float k=sq((y+.5f-q.y)/high);
     for(int x=max(0,int(q.x-rad));x<min(w,int(q.x+rad));x++){
      int id=x+y*w;float v=max(0.f,1-k-sq((x+.5f-q.x)/rad));if(v<.006f)continue;
      float emerge=ss(q.z-.42f*spread,q.z+.34f*spread,distance[id]);
      pix[id]+=car.color()*(emerge*energy*v*v*(.7f+.3f*front));
     }
    }
   }
  }
 }
 void bloom(){
  int kx=(w+3)/4,ky=(h+3)/4;
  Screen mini(kx,ky);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V value=pix[i+j*w];float y=value.lum();
   if(y>.244f)mini.pix[(i>>2)+(j>>2)*kx]+=value*(.061f*ss(.244f,.671f,y)/(1+y*.114f));
  }
  vector<V> temp(kx*ky);
  auto smooth=[&](int r){
   const float m=1.f/(2*r+1);
   for(int j=0;j<ky;j++){
    V sum{};for(int i=-r;i<=r;i++)sum+=mini.at(i,j);
    for(int i=0;i<kx;i++){
     temp[i+j*kx]=sum*m;sum+=mini.at(i+r+1,j)-mini.at(i-r,j);
    }
   }
   for(int i=0;i<kx;i++){
    V sum{};auto sample=[&](int y){return temp[i+kx*std::clamp(y,0,ky-1)];};for(int j=-r;j<=r;j++)sum+=sample(j);
    for(int j=0;j<ky;j++){
     mini.pix[i+j*kx]=sum*m;sum+=sample(j+r+1)-sample(j-r);
    }
   }
  };
  for(int level=0;level<3;level++){
   int radius=max(1,int(w*(level==0?.00139f:level==1?.0047f:.017f)));smooth(radius);smooth(radius);
   V filter=level==0?V{.192f,.157f,.12f}:level==1?V{.143f,.122f,.079f}:V{.101f,.077f,.073f};
   for(int j=0;j<h;j++)for(int i=0;i<w;i++)pix[i+j*w]+=mini.bilinear((i-1.5f)*.25f,(j-1.5f)*.25f)*filter;
  }
 }
 void lens(const Camera&cam){
  if(cam.blur<.03f)return;
  int n=cam.blur>3?39:13;
  P taps[39];
  for(int k=0;k<n;k++)taps[k]={sinf(2.4f*k)*sqrtf((k+.5f)/n),cosf(2.4f*k)*sqrtf((k+.5f)/n)};
  auto src=pix;
  for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
   float z=distance[i],r=min(24.f,cam.blur*(w*.001f)*abs(cam.focus/z-1.f));
   if(r<.51f)continue;
   float gain=1;V sum=src[i];
   for(int j=0;j<n;j++){
    int xx=x+roundf(taps[j].x*r),yy=y+roundf(taps[j].y*r);if(xx<0||yy<0||xx>=w||yy>=h)continue;
    int k=xx+yy*w;if(distance[k]<z*.63f)continue;
    float hit=1.f+ss(.25f,1.41f,src[k].lum())*1.25f;
    sum+=src[k]*hit;gain+=hit;
   }
   pix[i]=mix(src[i],sum/gain,ss(.44f,1.093f,r));
  }
 }
};
