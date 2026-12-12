#pragma once
#include "raster.h"
struct Frame{
    int w,h;Pic color;Mask z,coverage;vector<int> hull;
    Frame(int w,int h):w(w),h(h),color(w,h),z(w,h),coverage(w,h),hull(w,-1){}
};
inline void drawSpots(Frame&out,const Stage&g,const Camera&cam){
    for(auto&lamp:g.spots){
        V p=cam.project(lamp.p);
        if(p.z<.15f)continue;
        float x=p.x-.5f,y=p.y-.5f;
        float r=lamp.size*cam.F/p.z;
        float sigma=sqrtf(.158f+r*r*.51f);
        float power=r*r/(2*sq(sigma));
        float occl=lamp.occl+.012f;
        int xmin=max(0,int(x-sigma*3.3f)),xmax=min(out.w-1,int(x+sigma*3.3f));
        int ymin=max(0,int(y-sigma*3.3f)),ymax=min(out.h-1,int(y+sigma*3.3f));
        if(xmin>xmax||ymin>ymax)continue;
        int ix=std::clamp(int(x+.5f),0,out.w-1),iy=std::clamp(int(y+.5f),0,out.h-1);
        if(out.z(ix,iy)>0&&out.z(ix,iy)<p.z-occl-max(.06f,p.z*.0025f))continue;
        for(int j=ymin;j<=ymax;j++)for(int i=xmin;i<=xmax;i++){
            float q=(sq(i-x)+sq(j-y))/(2*sq(sigma));
            if(q>8)continue;
            float z=out.z(i,j);if(z>0&&z<p.z-occl-max(lamp.size*2,p.z*.0029f))continue;
            out.color(i,j)+=lamp.c*(power*expf(-q));
        }
    }
}
inline Pic smaller(const Pic&p){
    int w=max(2,(p.w+1)/2),h=max(2,(p.h+1)/2);Pic out(w,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)out(x,y)=(p.at(x*2,y*2)+p.at(x*2+1,y*2)+p.at(x*2,y*2+1)+p.at(x*2+1,y*2+1))*.25f;
    return out;
}
inline void soften(Pic& a,int repetitions=1){
    int w=a.w,h=a.h;
    Pic tmp(w,h);
    for(int pass=0;pass<repetitions;++pass){
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)
            tmp(x,y)=a(x,y)*.375f+(a.at(x-1,y)+a.at(x+1,y))*.25f+(a.at(x-2,y)+a.at(x+2,y))*.0625f;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)
            a(x,y)=tmp(x,y)*.375f+(tmp.at(x,y-1)+tmp.at(x,y+1))*.25f+(tmp.at(x,y-2)+tmp.at(x,y+2))*.0625f;
    }
}
inline void glow(Pic& out,float amount=1){
    Pic light=smaller(out);int n=out.w>=1480?6:5;
    for(V&c:light.a){
        float k=peak(c);float gate=ss(.018f,.39f,k);c*=.026f+.974f*gate;
    }
    for(int i=0;i<n;i++){
        soften(light,i==n-1?2:1);
        float weight=std::array<float,6>{.21f,.174f,.131f,.113f,.09f,.058f}[i]*amount;
        float sx=float(light.w)/out.w,sy=float(light.h)/out.h;
        for(int y=0;y<out.h;y++){
            for(int x=0;x<out.w;x++){
                V c=light.sample((x+.5f)*sx-.5f,(y+.5f)*sy-.5f);
                out(x,y)+=c*V(1.07f,1,.94f)*weight;
            }
        }
        if(i==n-1)break;
        light=smaller(light);
    }
}
inline unsigned char film(float x){
    x=max(0.f,x);
    float y=(x*(1.076f*x+.89f))/(x*(1.076f*x+1.13f)+.92f);
    return (unsigned char)min(255.f,255.f*sqrtf(y)+.5f);
}
inline void writeFrame(const Pic&p){
    vector<unsigned char> rgb24(size_t(p.w)*p.h*3);
    for(int y=0;y<p.h;y++)for(int x=0;x<p.w;x++){
        int k=y*p.w+x;V c=p[k];
        for(int j=0;j<3;++j)rgb24[k*3+j]=film(c[j]);
    }
    if(fwrite(rgb24.data(),1,rgb24.size(),stdout)!=rgb24.size())std::exit(1);
}
