#pragma once
#include "water.h"
#include "shutter.h"
namespace dark {
inline float film(float x){
    x=max(.000001f,x);
    return sqrtf(sat(x*(x+.029f)/(x*(x+.506f)+.031f)));
}
inline void shutter(Gate &s,Pic& image){
    bool separate=!s.view.fine.shuttle.empty()&&!getenv("DARK_STILL");
    if(separate)uncover(s,image);
    movements(s,s.plate.n);
    travel(s,image,s.plate.n);
    if(separate)weave(s,image,s.plate.n);
    focus(s,image,s.plate.n);
}
inline Pic scatter(const Pic& big,int k){
    int W=big.w,H=big.h,w=max(2,W/2),h=max(2,H/2);
    Pic a(w,h),b(w,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int j=min(H-2,y*2)*W+min(W-2,x*2);
        V t=.25f*(big[j]+big[j+1]+big[j+W]+big[j+W+1]);
        if(!k){
            float light=peak(t);
            t*=((.097f+.903f*ss(.014f,.611f,light))/(1+.146f*light));
        }
        a(x,y)=t;
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)
        b(x,y)=.25f*(a(max(0,x-1),y)+2*a(x,y)+a(min(w-1,x+1),y));
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)
        a(x,y)=.25f*(b(x,max(0,y-1))+2*b(x,y)+b(x,min(h-1,y+1)));
    return a;
}
// Reconstruct narrow, sharp edges across the aperture before the port
// distortion. For a continuous edge, sample predominantly along the
// local tangent. For a spot smaller than a pixel, let the point spread
// out equally in both directions. The correction vanishes in soft light.
inline void develop(Pic& plate){
    const int w=plate.w,h=plate.h;
    Pic corrected(w,h);
    Mask field(w,h);
    for(int i=0;i<w*h;i++)field[i]=luma(plate[i]);
    for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
        V center=plate[k];
        if(x<2||x>=w-2||y<2||y>=h-2){corrected[k]=center;continue;}
        float m=field[k],u=field[k-w],d=field[k+w],r=field[k+1],l=field[k-1];
        float top=max(m,max(max(l,r),max(u,d))),floor=min(m,min(min(l,r),min(u,d)));
        float spread=top-floor;
        float threshold=.0027f+.242f*top;
        if(spread<threshold){corrected[k]=center;continue;}
        float nw=field[k-w-1],sw=field[k+w-1],ne=field[k-w+1],se=field[k+w+1];
        float dx=2*(u-d)+nw+ne-sw-se,dy=2*(r-l)+ne+se-nw-sw;
        float gradient=sqrtf(sq(dx)+sq(dy));
        float strength=ss(threshold,threshold*2.47f,spread);
        float direction=ss(.416f*spread,2.84f*spread,gradient);
        V point=.25f*(plate[k-1]+plate[k-w]+plate[k+1]+plate[k+w]);
        V blur=mix(center,point,.356f);
        if(direction>.001f){
            float len=.956f/gradient;
            V a=plate.sample(x+dx*len,y+dy*len),b=plate.sample(x-dx*len,y-dy*len);
            V along=center*.279f+(a+b)*.308f+point*.105f;
            blur=mix(blur,along,direction);
        }
        corrected[k]=mix(center,blur,strength);
    }
    plate.a.swap(corrected.a);
}
inline void print(const Gate& s,const Pic& image){
    int w=s.w,h=s.h;
    Pic light[6];
    for(int i=0;i<6;i++)light[i]=scatter(i?light[i-1]:image,i);
    vector<unsigned char> out(size_t(w)*h*3);
    float vignette=s.shot==SCENT?1.067f:.885f;
    for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
        float u=x+.5f-w*.5f,v=y+.5f-h*.5f;
        float d=(u*u+v*v)/(float(w)*w);
        float skirt=1-vignette*d;
        // Mild lateral chromatic separation through the housing port.
        float tx=x-u*(d*.0181f),ty=y-v*(d*.0181f);
        float U=(tx+.5f)/w,V0=(ty+.5f)/h;
        V radiance=image.sample(tx,ty);
        float offset=d*.00294f;
        radiance.x=mix(radiance.x,image.sample(tx+offset*u,ty+offset*v).x,.731f);
        radiance.z=mix(radiance.z,image.sample(tx-offset*u,ty-offset*v).z,.717f);
        constexpr float scatterWeights[6]={.016f,.017f,.014f,.019f,.024f,.037f};
        V bleed;
        for(int level=0;level<6;level++){
            auto& q=light[level];
            bleed+=q.sample(U*q.w-.5f,V0*q.h-.5f)*scatterWeights[level];
        }
        V color=(radiance+bleed*V(.943f,.994f,1.042f))*s.lens.exposure*skirt;
        color+=V(.000121f,.000497f,.000697f);
        float middle=luma(color);
        color=mix(V(middle),color,1.047f);
        for(int j=0;j<3;j++){
            float c=film(color[j]);
            out[3*k+j]=(unsigned char)std::clamp(int(c*255.f+hash(3*k+j)),0,255);
        }
    }
    if(fwrite(out.data(),1,out.size(),stdout)!=out.size())exit(3);
}
}
