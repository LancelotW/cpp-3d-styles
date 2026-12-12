#pragma once
#include "stockedge.h"
inline float stock(float level){
  float f=max(0.f,level);
  // Bellini blues have to stay clean. A soft shoulder retains texture
  // in the terry pile and the pinpoints on the polished brass.
  return sqrtf(f<.59f?f:(.59f+.428f*(1.f-expf(-2.43f*(f-.59f)))));
}
void World::expose(){
 sample.assign(W*H,{});
 for(auto it=meshes.rbegin();it!=meshes.rend();++it)if(it->mat!=SHADOWONLY)raster<false>(*it,key);
 vector<V> lit(W*H);
 vector<float> coc(W*H),depthPlane(w*h);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  lit[k]=shade(sample[k],i,j);
  // A slight swing in the lensboard keeps the lettering and the
  // threshold of the hamper in the same region of focus.
  float delta=sample[k].dep-focus+diopter*(sample[k].p.y-intercept.y)+swing*(sample[k].p.x-intercept.x);
  coc[k]=min(W*.018f,max(0.f,fabsf(delta)-5.6f)*blur*W*.000010f);
 }
 fibres(lit);
 // Oversample crossing fine relief, then integrate a depth-aware ellipse on
 // the film plane. Minute near-field speculars retain their bright pupil.
 vector<unsigned char> out(w*h*3);
 vector<V> filmPlane(w*h);
 vector<float> blurMM(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float fx=(i+.5f)*W/w-.5f,fy=(j+.5f)*H/h-.5f;
  int ix=int(fx+.5f),iy=int(fy+.5f),k=j*w+i;
  V sum;float sw=0;
  depthPlane[k]=sample[ix+iy*W].dep;
  for(int dj=-1;dj<=1;dj++)for(int di=-1;di<=1;di++){
   int xx=clamp(ix+di,0,W-1),yy=clamp(iy+dj,0,H-1);
   float a=max(.0f,1.17f-fabsf(xx-fx))*max(.0f,1.17f-fabsf(yy-fy));
   if(sample[xx+yy*W].dep+28.f<sample[ix+iy*W].dep)a*=.004f+.84f*(1.f-ss(.9f,3.4f,coc[ix+iy*W]));
   sum+=lit[xx+yy*W]*a;sw+=a;
  }
  filmPlane[k]=sum/sw;blurMM[k]=coc[ix+iy*W]*(float(w)/W);
 }
 int w2=(w+1)/2,h2=(h+1)/2;
 vector<V> diffuse(w2*h2);
 for(int j=0;j<h2;j++)for(int i=0;i<w2;i++){
  V sum;
  for(int dj=-1;dj<3;dj++)for(int di=-1;di<3;di++){
   int x=clamp(2*i+di,0,w-1),y=clamp(2*j+dj,0,h-1);
   float weight=(di==-1||di==2?1:3)*(dj==-1||dj==2?1:3);
   float z0=blurMM[min(2*j,h-1)*w+min(2*i,w-1)];
   if(blurMM[x+y*w]<.6f*z0)sum+=filmPlane[min(2*j,h-1)*w+min(2*i,w-1)]*weight;
   else sum+=filmPlane[x+y*w]*weight;
  }
  diffuse[i+j*w2]=sum*(1.f/64.f);
 }
 constexpr int count=39;V disk[count];
 for(int p=0;p<count;p++){
  float a=2.39996323f*p,r=sqrtf((p+.5f)/count);
  disk[p]={r*cosf(a)*.86f,r*sinf(a)};
 }
 vector<V> resolved(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  float radius=blurMM[k];V col=filmPlane[k];
  if(radius>.51f){
   V acc=col*.58f;float sum=.58f;
   for(int p=0;p<count;p++){
    V pt=disk[p]*radius;int xx=min(w-1,max(0,int(i+pt.x+.5f))),yy=min(h-1,max(0,int(j+pt.y+.5f)));
    int l=yy*w+xx;
    float wt=ss(radius*.13f,radius*.79f,blurMM[l]);
    // The far plane can borrow light from another point on its own
    // surface, but never a sharp reflection crossing in front of it.
    if(depthPlane[l]+27.f+radius*.79f<depthPlane[k])wt=0.f;
    V f=filmPlane[l];
    if(radius>3.3f && wt>.93f && blurMM[yy/2*2*w+xx/2*2]>radius*.76f)
      f=mix(f,diffuse[yy/2*w2+xx/2],.69f*ss(3.3f,11.f,radius));
    acc+=f*wt;sum+=wt;
   }
   col=acc/sum;
  }
  resolved[k]=col;
 }
 // At a depth break the nearer surface sets coverage of the pupil
 // on both sides of the edge. Integrate that pupil separately to keep
 // a foreground braid from bleeding into the distant velvet.
 vector<float> pupil(w*h,0.f);
 for(int pass=0;pass<2;pass++){
   int step=pass?w:1,limit=pass?h:w;
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
     int k=j*w+i,c=pass?j:i;
     if(c+1>=limit)continue;
     int l=k+step;
     float dz=fabsf(depthPlane[k]-depthPlane[l]);if(dz<11.4f)continue;
     int near=depthPlane[k]<depthPlane[l]?k:l;
     float r=(1.222f+.807f*blurMM[near])*ss(4.35f,17.f,dz);
     if(r<=.96f)continue;
     int n=ceilf(r);
     for(int d=max(1-n,-c);d<=min(n,limit-1-c);d++){
        int t=k+d*step;
        float g=1.f-.23f*ss(.65f*r,r+.25f,fabsf(d-.5f));
        pupil[t]=max(pupil[t],r*g);
     }
   }
 }
 // Blend across the chord of a grazing silhouette. This is a filter
 // on entrance pupil size, not a softening of in-focus picture detail.
 {
  vector<float> kernel(w*h);
  for(int step:{1,w}){
    for(int k=0;k<w*h;k++){
      if(k<4*step||k+4*step>=w*h||(step==1&&((k%w)<4||(k%w)+4>=w))){kernel[k]=pupil[k];continue;}
      float a=10.f*pupil[k];
      a+=8.f*(pupil[k-step]+pupil[k+step]);
      a+=5.f*(pupil[k-2*step]+pupil[k+2*step]);
      a+=2.f*(pupil[k-3*step]+pupil[k+3*step]);
      a+=.5f*(pupil[k-4*step]+pupil[k+4*step]);
      kernel[k]=a/41.f;
    }
    pupil.swap(kernel);
  }
 }
 for(int pass=0;pass<2;pass++){
  int step=pass?w:1,limit=pass?h:w;
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int k=j*w+i,c=pass?j:i;
    float iris=pupil[k];if(iris<1.f){filmPlane[k]=resolved[k];continue;}
    int n=int(iris);
    V acc;float wt=0,rr=1.f/(iris*iris);
    for(int d=max(-n,-c);d<=min(n,limit-1-c);d++){
      int l=k+d*step;
      float g=sq(max(0.f,1.f-rr*d*d));
      float a=blurMM[l];
      if(depthPlane[l]+5.f<depthPlane[k]&&a<iris*.43f)
         g*=1.f-ss(1.f+1.15f*a,1.6f+1.54f*a,float(abs(d)));
      acc+=resolved[l]*g;wt+=g;
    }
    filmPlane[k]=acc/wt;
  }
  resolved.swap(filmPlane);
 }


 integrateCut(*this,depthPlane,resolved,filmPlane,pupil);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  V col=resolved[k];
  float u=i/float(w)-.5f,v=j/float(h)-.5f;
  float vig=1.f-(.036f)*(sq(u*1.65f)+sq(v*1.56f));
  col*=powf(vig,1.85f);
  float d=grainHash(i,j)-.5f;
  for(int c=0;c<3;c++){
   float f=(c==0?col.x:c==1?col.y:col.z);
   out[3*k+c]=(unsigned char)clamp(int(stock(f)*253.f+1.94f+d*1.71f),0,255);
  }
 }
 if(fwrite(out.data(),1,out.size(),stdout)!=out.size())exit(1);
}
