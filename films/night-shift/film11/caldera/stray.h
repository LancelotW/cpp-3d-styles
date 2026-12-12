#pragma once
#include "film.h"
namespace glasshouse {
// Exposure of the aperture is measured after the rig and the sky are
// composited. Only the tiny surviving core of the disc drives the ghosts.
inline void stray(Pic& colour,const Camera&cam,V sun){
    V source=cam.project(cam.p+sun*100.f);if(source.z<.1f)return;
    float r=.0076f*cam.F;
    if(source.x<-2*r||source.x>cam.w+2*r||source.y<-2*r||source.y>cam.h+2*r)return;
    float weight=.01f,value=0;
    for(int j=-6;j<=6;j++)for(int i=-6;i<=6;i++){
        float x=source.x+r*i/6.f,y=source.y+r*j/6.f;
        float w=ss(38,5,float(i*i+j*j));weight+=w;
        if(x<0||x>=cam.w||y<0||y>=cam.h)continue;
        value+=w*ss(4.72f,16.3f,luma(colour.sample(x,y)));
    }
    value=sat(value/weight*1.76f);
    if(value<.003f)return;
    int w=cam.w,h=cam.h;
    float x0=source.x/w,y0=source.y/w;
    float mx=cam.cx/w,my=cam.cy/w;
    float sx=x0-mx,sy=y0-my;
    V warm=V(.0321f,.0187f,.0087f)*value;
    V white=V(.228f,.201f,.167f)*value;
    V dim=V(.0091f,.0142f,.0103f)*value;
    float ax=mx-.263f*sx,ay=my-.263f*sy;
    float bx=mx-.719f*sx,by=my-.719f*sy;
    float cx=mx+.411f*sx,cy=my+.411f*sy;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        float X=(x+.5f)/w,Y=(y+.5f)/w,dx=X-x0,dy=Y-y0;
        float dist=dx*dx+dy*dy;
        float diffuse=1/(1+12.3f*dist);
        float line=1/(1+sq((dx+.013f*dy)*310.f)+sq(dy*6.13f));
        float split=1/(1+sq(dx*13.12f)+sq(dy*188.f));
        float a=sq(X-ax)+sq(Y-ay),b=sq(X-bx)+sq(Y-by),c=sq(X-cx)+sq(Y-cy);
        float green=ss(.0231f,.0097f,a)*(.17f+.74f*ss(.0021f,.0167f,a));
        float rear=ss(.0171f,.0094f,b)*(.29f+.471f*ss(.0057f,.0127f,b));
        float wash=ss(.00231f,.00043f,c);
        colour(x,y)+=warm*(diffuse+.373f*rear)+white*(line*.48f+split*.38f)+dim*(green+.886f*wash);
    }
}
}
