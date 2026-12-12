#pragma once
#include "light/water.h"
namespace blue {
inline V stock(V a){
    a=vmax(a,V(0));
    float h=peak(a);
    float white=.018f+.161f*ss(.29f,.93f,h)+.62f*ss(.97f,3.45f,h);
    a=mix(a,V(h),white);
    a*=V(1.056f,.942f,1.004f);
    auto roll=[](float x){
        x=x*x/(x+.00168f);
        return sqrtf(sat(x*(1.184f*x+.243f)/(x*(1.168f*x+.697f)+.232f)));
    };
    return {roll(a.x),roll(a.y),roll(a.z)};
}
inline Pic blur(const Pic& src,int width){
    int w=src.w,h=src.h;
    Pic a(w,h),b(w,h);
    float fw=1.f/(width*2+1);
    for(int j=0;j<h;j++){
        V sum=0;
        for(int i=-width;i<=width;i++)sum+=src.at(i,j);
        for(int i=0;i<w;i++){a(i,j)=sum*fw;sum+=src.at(i+width+1,j)-src.at(i-width,j);}
    }
    for(int i=0;i<w;i++){
        V sum=0;
        for(int j=-width;j<=width;j++)sum+=a.at(i,j);
        for(int j=0;j<h;j++){b(i,j)=sum*fw;sum+=a.at(i,j+width+1)-a.at(i,j-width);}
    }
    return b;
}
inline Pic gather(const Pic& src,int n){
    int w=(src.w+n-1)/n,h=(src.h+n-1)/n;
    Pic out(w,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V sum=0;
        for(int j=y*n;j<min(src.h,y*n+n);j++)for(int i=x*n;i<min(src.w,x*n+n);i++){
            V a=src(i,j);float l=luma(a);sum+=a*(ss(.412f,1.161f,l)*min(1.f,14.f/max(.0001f,l)));
        }
        out(x,y)=sum/float(n*n);
    }
    return out;
}
// A restrained radial correction for the dome port. Integrate a small
// line spread in both image axes, with slightly different red and blue
// centroids. Work on linear exposure so a glint can light the next pixel.
inline V transmitted(const Pic& image,int i,int j,float x,float y,float rr){
    float radial=-.00337f*rr*image.w;
    float u=i+radial*x,v=j+radial*y;
    V center=image.sample(u,v);
    float sigma=.324f+.218f*rr;
    V a=image.sample(u+sigma,v),b=image.sample(u-sigma,v);
    V c=image.sample(u,v+sigma),d=image.sample(u,v-sigma);
    V base=center*.552f+(a+b+c+d)*.112f;
    V derivative=(a-b)*x+(c-d)*y;
    float k=.126f+.207f*rr;
    base.x+=k*derivative.x;
    base.z-=k*derivative.z;
    return base;
}
inline void print(const Frame& f,const Stage& s,FILE* out){
    auto& src=f.color;
    auto low=gather(src,4);
    auto glow=blur(blur(low,2),2);
    int b=max(3,int(.014f*s.w));
    auto veil=blur(blur(low,b),b);
    vector<unsigned char> data(s.w*s.h*3);
    for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
        float x=(i+.5f-s.w*.5f)/s.w,y=(j+.5f-s.h*.5f)/s.w;
        float rr=x*x+y*y;
        V color=transmitted(src,i,j,x,y,rr);
        float u=.25f*i-.375f,v=.25f*j-.375f;
        color+=glow.sample(u,v)*V(.111f,.101f,.097f)+veil.sample(u,v)*V(.063f,.073f,.079f);
        color=stock(color*(1-.348f*rr));
        int k=i+j*s.w;
        float dither=h(k,int(s.s*24),7);
        for(int k0=0;k0<3;k0++)data[k*3+k0]=uint8_t(clip(color[k0]*255+dither,0,255));
    }
    if(fwrite(data.data(),1,data.size(),out)!=data.size())std::abort();
}
}
