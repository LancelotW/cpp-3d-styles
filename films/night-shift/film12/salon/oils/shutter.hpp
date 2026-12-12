#pragma once
#include "bristle.hpp"
namespace oils {
// The lens tracks the hound. A short traversal across the wet surface
// is visible on the tiles, a longer one on the nearest piece of bronze.
// The two integrations run on premultiplied colour, keeping the contours
// transparent where the urn passes the head.
inline void travel(CGContextRef cg,double length){
    if(length<.06)return;
    CGContextFlush(cg);
    if(CGBitmapContextGetBitsPerPixel(cg)!=32)return;
    const int w=int(CGBitmapContextGetWidth(cg)),h=int(CGBitmapContextGetHeight(cg));
    if(w<16||h<1)return;
    const int stride=int(CGBitmapContextGetBytesPerRow(cg))/4;
    auto* px=static_cast<RGBA*>(CGBitmapContextGetData(cg));
    if(!px||stride<w)return;
    double scale=std::abs(CGContextGetCTM(cg).a);
    length=min(.47*w,length*scale);
    std::vector<RGBA> spare(w);
    auto span=[&](double extent,RGBA* a,RGBA* b){
        int radius=int(extent);
        int f=std::clamp(int((extent-radius)*256.),0,255);
        int k=(2*radius+1)*256+2*f;
        int reciprocal=int((1LL<<27)/k);
        int red=0,green=0,blue=0,alpha=0;
        auto add=[&](RGBA color){red+=color.r;green+=color.g;blue+=color.b;alpha+=color.a;};
        for(int i=0;i<radius;i++)add(a[i]);
        for(int i=0;i<w;i++){
            if(i+radius<w)add(a[i+radius]);
            RGBA p{},q{};
            if(i>radius){
                p=a[i-radius-1];red-=p.r;green-=p.g;blue-=p.b;alpha-=p.a;
            }
            if(i+radius+1<w)q=a[i+radius+1];
            auto sum=[&](int src,int ends){
                return uint8_t(((int64_t(src*256+f*ends)*reciprocal)+(1<<26))>>27);
            };
            b[i]={sum(red,p.r+q.r),sum(green,p.g+q.g),sum(blue,p.b+q.b),sum(alpha,p.a+q.a)};
        }
    };
    for(int y=0;y<h;y++){
        RGBA* row=px+y*stride;
        span(.354*length,row,spare.data());
        span(.146*length,spare.data(),row);
    }
}
} // namespace oils
