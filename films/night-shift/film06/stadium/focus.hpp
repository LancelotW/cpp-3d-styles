#pragma once
#include "ink.hpp"
namespace plate {
// Optical separation of two physical plates. Only the exposed background is
// diffused, and its colour is restated in a single common ink before the figure.
inline void focus(double radius,Ink wash=bruise,double strength=0.,double slope=0.){
 if(radius<.01&&strength<=0)return;
 CGContextFlush(g);
 auto *pixels=static_cast<unsigned char*>(CGBitmapContextGetData(g));
 if(!pixels)return;
 const int stride=int(CGBitmapContextGetBytesPerRow(g));
 double r=radius*width/2000.;
 int n=std::min({width-1,height-1,int(r*.71)});
 int weight=std::clamp(int((r*.71-n)*256+.5),0,256);
 struct Pixel{unsigned char r,g,b,a;};
 vector<Pixel> tmp(size_t(width)*height);auto *src=reinterpret_cast<Pixel*>(pixels);
 auto pass=[&](const Pixel* in,Pixel* out,int ni,int no,int span,int count,int di,int dt){
  for(int k=0;k<count;k++){
   int j=k*ni,o=k*no;
   int sr=0,sg=0,sb=0;
   for(int q=-n;q<=n;q++){
    Pixel a=in[j+std::max(q,0)*di];sr+=a.r;sg+=a.g;sb+=a.b;
   }
   int w=(n*2+1)*256+2*weight;
   for(int i=0;i<span;i++){
    Pixel&v=out[o+i*dt];
    Pixel l=in[j+max(i-n-1,0)*di],h=in[j+min(span-1,i+n+1)*di];
    v.r=(sr*256+weight*(l.r+h.r)+w/2)/w;
    v.g=(sg*256+weight*(l.g+h.g)+w/2)/w;
    v.b=(sb*256+weight*(l.b+h.b)+w/2)/w;v.a=255;
    Pixel a=in[j+max(i-n,0)*di],b=in[j+min(span-1,i+n+1)*di];
    sr+=int(b.r)-a.r;sg+=int(b.g)-a.g;sb+=int(b.b)-a.b;
   }
  }
 };
 if(r>.001){
  for(int k=0;k<2;k++){
   pass(src,tmp.data(),stride/4,width,width,height,1,1);
   pass(tmp.data(),src,1,1,height,width,width,stride/4);
  }
 }
 if(strength){
  int wr=(wash>>16)&255,wg=(wash>>8)&255,wb=wash&255;
  for(int y=0;y<height;y++){
   int t=int(256.*clamp(strength+slope*(.5-y/double(height)),.0,1.)),u=256-t;
   for(int x=0;x<width;x++){
    auto &v=src[y*stride/4+x];v.r=(v.r*u+wr*t)>>8;v.g=(v.g*u+wg*t)>>8;v.b=(v.b*u+wb*t)>>8;
   }
  }
 }
}
}
