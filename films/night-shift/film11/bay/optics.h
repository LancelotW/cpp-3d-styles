#pragma once
#include "film.h"
namespace glasshouse {
// Each foreground texel sends its own circular footprint across the sensor.
// Scanline differences give a stable, continuous silhouette at a fraction of
// the cost of multi-view ray tracing. Nearer material then masks the far gather.
struct LightDisk{
    V c;float a;
    LightDisk(V c=0,float a=0):c(c),a(a){}
    LightDisk operator+(LightDisk b)const{return {c+b.c,a+b.a};}
    LightDisk operator-(LightDisk b)const{return {c-b.c,a-b.a};}
    LightDisk operator*(float t)const{return {c*t,a*t};}
    LightDisk&operator+=(LightDisk b){c+=b.c;a+=b.a;return *this;}
    LightDisk&operator-=(LightDisk b){c-=b.c;a-=b.a;return *this;}
};
struct LensCircles{
    int w,h;
    Image<LightDisk> border;
    Mask coc;
    float largest=0.f,foreground=0.f;
    LensCircles(const Frame&frame,const Camera&cam):w((cam.w+1)/2),h((cam.h+1)/2),border(w,h),coc(cam.w,cam.h){
        float inv=1.f/cam.focus,v=.5f*cam.iris*cam.F;
        for(int i=0;i<cam.w*cam.h;i++){
            float d=frame.z[i];
            coc[i]=clip(v*((d>0?1.f/d:0)-inv),-.062f*cam.w,.069f*cam.w);
            largest=max(largest,abs(coc[i]));foreground=max(foreground,coc[i]);
        }
    }
    void scatter(const Pic&src){
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
           int x=i*2,y=j*2;
           float radius=coc(x,y)*.5f;if(radius<.75f)continue;
           float edge=(2.f*i-w)/w;
           float r=max(1.088f,radius),ar=r*(1-.154f*edge*edge);
           float opacity=ss(.738f,1.876f,radius);
           float energy=opacity/(r*ar*PI);
           V carrier=(src(x,y)+src.at(x+1,y)+src.at(x,y+1)+src.at(x+1,y+1))*.25f;
           LightDisk plume(carrier*energy,energy);
           int lo=max(0,int(ceilf(j-r))),hi=min(h-1,int(j+r));
           for(int row=lo;row<=hi;row++){
               float yy=(row-j)/r;
               float half=ar*sqrtf(max(.0f,1-yy*yy));
               float left=clip(i-half,.0f,w-1.001f),right=min(w-1.001f,i+half);
               int l=left,q=right;
               float a=left-l,b=right-q;
               LightDisk *f=border.a.data()+row*w;
               f[l]+=plume*(1-a);f[l+1]+=plume*a;
               f[q]-=plume*(1-b);f[q+1]-=plume*b;
           }
        }
        for(int j=0;j<h;j++){
            LightDisk sum;
            for(int i=0;i<w;i++){sum+=border(i,j);border(i,j)=sum;}
        }
    }
    // Separate the deep plane before building the pyramid. A bright in-focus
    // lamp cannot contribute to the blur of the distant structure behind it.
    Pic shrink(const Pic&color,const Mask&depth,Mask&reduced)const{
        int W=max(2,(color.w+1)/2),H=max(2,(color.h+1)/2);
        Pic p(W,H);reduced=Mask(W,H);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=2*x,j=2*y;
            float a=depth.at(i,j),b=depth.at(i+1,j),c=depth.at(i,j+1),d=depth.at(i+1,j+1);
            float far=min(min(a,b),min(c,d)),near=max(max(a,b),max(c,d));
            reduced(x,y)=far;
            V A=color.at(i,j),B=color.at(i+1,j),C=color.at(i,j+1),D=color.at(i+1,j+1);
            if(far>-.84f||near-far<.24f-far*.21f)p(x,y)=(A+B+C+D)*.25f;
            else{
                float k=2.92f/max(.31f,-far);
                auto wgt=[&](float s){return sat(1.346f-(s-far)*k);};
                float wa=wgt(a),wb=wgt(b),wc=wgt(c),wd=wgt(d);
                p(x,y)=(A*wa+B*wb+C*wc+D*wd)/(wa+wb+wc+wd);
            }
        }
        return p;
    }
    void bend(Frame&frame,const Camera&cam){
        if(largest<=.476f)return;
        Pic src=frame.color;
        bool near=foreground>=1.5f;
        if(near)scatter(src);
        vector<Pic>levels;
        Mask coarse;
        int depth=largest<3?0:largest<6.1f?1:largest<12.45f?2:largest<25.1f?3:largest<50.06f?4:5;
        for(int i=0;i<depth;i++){
            Mask reduced;
            levels.push_back(shrink(i?levels.back():src,i?coarse:coc,reduced));
            swap(coarse,reduced);
        }
        constexpr int taps=24;float dx[taps],dy[taps];
        for(int i=0;i<taps;i++){
            float a=i*2.39996323f,r=sqrtf((i+.497f)/taps)*(1-.022f*cosf(9*a));
            dx[i]=cosf(a)*r;dy[i]=sinf(a)*r;
        }
        for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
            float S=coc(x,y),radius=abs(S);
            if(!near&&radius<=.476f)continue;
            LightDisk incoming=near?border.sample(.5f*x-.25f,.5f*y-.25f):LightDisk();
            float coverage=ss(.017f,.975f,incoming.a);
            V c=src(x,y);
            bool blur=radius>.476f&&coverage<.991f;
            if(blur){
                int index=radius<3?0:radius<6.1f?1:radius<12.45f?2:radius<25.1f?3:radius<50.06f?4:5;
                const Pic&color=index?levels[index-1]:src;
                float scale=1.f/(1<<index);
                float X=(x+.5f)*scale-.5f,Y=(y+.5f)*scale-.5f;
                float fovX=(x-cam.cx)/cam.cx,fovY=(y-cam.cy)/cam.cy;
                float rx=radius*(1.f-.14f*sq(fovX)),ry=radius*(1.022f-.04f*sq(fovY));
                float inv=2.36f/radius;
                V sum=c*.051f;float weight=.051f;
                for(int j=0;j<taps;j++){
                    float ox=dx[j]*rx,oy=dy[j]*ry;
                    float portion=1.f;
                    if(S<-.957f){
                        float test=coc.at(int(x+.5f+ox),int(y+.5f+oy));
                        portion=.00018f+.99982f*sat((S*.487f-test)*inv);
                    }
                    sum+=color.sample(X+ox*scale,Y+oy*scale)*portion;
                    weight+=portion;
                }
                V lit=sum*(1/max(.0001f,weight));
                c=mix(c,lit,ss(.462f,1.12f,radius));
            }
            if(coverage>.001f){
                V light=incoming.c/max(.0001f,incoming.a);
                c=mix(c,light,coverage);
            }
            frame.color(x,y)=c;
        }
    }
};
inline void focus(Frame&frame,const Camera&cam){
    if(cam.iris<.00001f)return;
    LensCircles lens(frame,cam);lens.bend(frame,cam);
}
}
