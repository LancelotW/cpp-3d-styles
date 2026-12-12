#pragma once
// Integrate the spinning spokes and brake disc in polar coordinates. Once
// the ring is unwrapped, the shutter interval is a circular box integral.
struct SpinMap {
 V center,u,f,axis;
 Layer field;
 float edge=.242f;
 bool live=false;
 void prepare(const Scene& s,const Stage& stage,int id,int side,int front){
  const Car& c=s.car[id];
  if(c.speed<6)return;
  V hub(side*(id?.758f:.747f),id?.315f:.305f,front*(id?1.22f:1.20f));
  float yaw=front>0?c.steer:0;
  axis=c.dir(garage::Ry(V(1,0,0),yaw));u=c.u;f=c.dir(garage::Ry(V(0,0,1),yaw));
  center=c.point(hub)+stage.axles.at(id,hub)+axis*(side*(id?.096f:.085f));
  if(dot(s.cam.p-center,axis)*side<.038f||!s.visible(center,.337f))return;
  V q=s.cam.local(center);if(q.z<.13f)return;
  float rp=edge*s.cam.focal/q.z;
  if(rp<63)return;
  int n=std::clamp(int(rp*1.44f),94,712),m=std::clamp(int(rp*3.27f),256,1440);
  field.size(m+1,n);
  float travel=std::min(2.4f,std::abs(c.spin-s.prevCar[id].spin)*.88f);
  int arc=std::clamp(int(m*travel/(2*TAU)+.5f),1,m/2-1);
  std::vector<V> directions(m);
  for(int j=0;j<m;j++){float phi=TAU*j/m;directions[j]=s.cam.localDir(u*cosf(phi)+f*sinf(phi));}
  std::vector<Flow> sum(m+1);
  for(int i=0;i<n;i++){
   float r=edge*i/(n-1);
   for(int j=0;j<m;j++){
    V a=q+directions[j]*r;float g=s.cam.focal/a.z;
    int x=int(s.w*.5f+a.x*g),y=int(s.h*.5f-a.y*g);
    sum[j+1]=sum[j];
    if(x<0||y<0||x>=s.w||y>=s.h)continue;
    int k=y*s.w+x;
    auto& surface=stage.main.g[k];if(surface.object!=id+1)continue;
    if(!garage::wheelMat(surface.m)&&s.depth[k]<a.z-.082f)continue;
    sum[j+1].rgb+=s.image[k];sum[j+1].weight+=1;
   }
   for(int j=0;j<m;j++){
    int l=j-arc,h=j+arc+1;Flow a;
    if(l<0){a=sum[m];a-=sum[l+m];a+=sum[h];}
    else if(h>m){a=sum[m];a-=sum[l];a+=sum[h-m];}
    else {a=sum[h];a-=sum[l];}
    field.pixel[i*(m+1)+j]=a.weight>.5f?a.rgb/a.weight:V(-1);
   }
   field.pixel[i*(m+1)+m]=field.pixel[i*(m+1)];
  }
  live=true;
 }
 inline V sample(const Scene& s,V p)const{
  V eye=p-s.cam.p;
  float v=dot(eye,axis);if(fabsf(v)<.001f)return V(-1);
  V q=(s.cam.p-center)+eye*(dot(center-s.cam.p,axis)/v);
  float r2=dot(q,q);if(r2>edge*edge)return V(-1);
  float t=atan2f(dot(q,f),dot(q,u))/TAU;t-=floorf(t);
  V color=field.sample(t*(field.w-1),sqrtf(r2)*((field.h-1)/edge));
  return color;
 }
};
struct RunningGear {
 SpinMap ring[2][2][2];
 RunningGear(const Scene& s,const Stage& stage){
  for(int k=0;k<2;k++)for(int i=0;i<2;i++)for(int j=0;j<2;j++)ring[k][i][j].prepare(s,stage,k,i*2-1,j*2-1);
 }
};
