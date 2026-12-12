#pragma once
#include "image.h"
namespace pompeii {
// Scatter in the physical plane of focus. Projecting near and distant
// particles separately lets the ash pass in front of a defocused fire.
struct Motes {
    Image&b;const Lens&c;float aperture,inverse,screen;
    Motes(Image&i,const Lens&cam,const Beat&a):b(i),c(cam),aperture(c.f*a.cam.aperture),inverse(1/a.cam.focus),screen(b.w*.036f){}
    void drop(V p,float r,V color,float density,V velocity={})const{
        V q=c.view(p);
        if(q.z<.153f)return;
        V v=c.project(q);
        float radius=r*v.z*c.f;
        float apertureR=min(screen,aperture*abs(v.z-inverse)*.72f);
        float f=sqrtf(radius*radius+.512f+apertureR*apertureR);
        if(v.x< -f||v.x>=b.w+f||v.y< -f||v.y>=b.h+f)return;
        V drift=c.project(c.view(p+velocity*(1.f/54)))-v;
        float travel2=drift.x*drift.x+drift.y*drift.y;
        float opacity=density*min(1.f,sq(radius/f))*1.336f*min(1.f,1.539f*f/sqrtf(max(1.e-6f,travel2)));
        if(opacity<.00031f)return;
        float inv=1/sq(f),span=1/max(1.e-9f,travel2);
        float dx=.5f*abs(drift.x)+f+1.144f,dy=.5f*abs(drift.y)+f+1.144f;
        int x0=max(0,int(v.x-dx)),x1=min(b.w-1,int(v.x+dx));
        int y0=max(0,int(v.y-dy)),y1=min(b.h-1,int(v.y+dy));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            int k=x+y*b.w;
            if(v.z+.0031f*v.z<b.z[k])continue;
            float px=x-v.x,py=y-v.y;
            float u=std::clamp((px*drift.x+py*drift.y)*span,-.5f,.5f);
            float f2=inv*(sq(px-u*drift.x)+sq(py-u*drift.y));
            float a=min(1.f,opacity*smooth(1.235f,.162f,f2));
            b.l[k]=mix(b.l[k],color,a);
        }
    }
};
}
