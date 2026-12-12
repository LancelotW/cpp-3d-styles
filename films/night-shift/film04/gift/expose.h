#pragma once
#include "fill.h"
namespace gift {
// Near-grazing sight lines in the lip close-up can run just above the
// break of slope, with the beach then falling away towards the water.
// A signed bracket here avoids the backward intersection of a plane on
// the far side of the crest.
inline float edgeOfSand(V eye,V ray) {
    if(ray.y>=-.0001f)return 0;
    float d=-eye.y/ray.y;
    if(d<.034f)return 0;
    V q=eye+ray*d;
    if(q.z>4.f){
        float m=ray.y+.022f*ray.z;
        if(m>=-.0001f) return 0;
        d=-(eye.y+.022f*(eye.z-4.f))/m;
        if(d<.034f)return 0;
        q=eye+ray*d;
    }
    if(q.z>34.5f||q.z< -188.f||abs(q.x)>185.f||d>280)return 0;
    float slope=ray.y+(q.z>4?.022f*ray.z:0.f);
    if(d<109.f&&slope<-.009f){
        d+=(ground(q.x,q.z)-q.y)/slope;
        q=eye+ray*d;
        d+=(ground(q.x,q.z)-q.y)*.656f/slope;
    }
    return d;
}
using namespace coast;
inline void develop(const Stage&g,Frame&frame,const StageFloor&floor,Witness& look,int samples=2,Exposure*shutter=nullptr,Footing*shade=nullptr){
    Camera cam=g.cam;
    Timer watch;
    Raster raster(cam.scaled(samples));raster.draw(g);watch.mark("geometry");
    Illumination light;fixtures(light,g);watch.mark("shadeMap");
    if(shutter)look.prepare(g,light,*shutter);
    watch.mark("pupils");
    float S=1.f/(samples*samples);
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int a=x*samples,b=y*samples;
        auto a0=raster.image(a,b),a1=raster.image(a+samples-1,b+samples-1);
        bool single=a0.id==a1.id&&a0.id==raster.image(a,b+samples-1).id&&a0.id==raster.image(a+samples-1,b).id;
        V primary=cam.ray(x+.5f,y+.5f);float pw=1/cam.F;
        V view=un(-primary);
        float sand=edgeOfSand(cam.p,primary);V sandColor=0;bool has=false;
        int n=single?1:samples;
        float depth=1.e8f;V c=0;
        for(int j=0;j<n;j++)for(int i=0;i<n;i++){
            RayHit v=raster.image(a+i,b+j);
            V ray=single?primary:raster.cam.ray(a+i+.5f,b+j+.5f);
            if(single&&v.id){v.iz=(a0.iz+a1.iz)*.5f;v.u=(a0.u+a1.u)*.5f;v.v=(a0.v+a1.v)*.5f;}
            float z=v.id?1/v.iz:1.e7f;
            if(v.id&&(sand<=0||z<=sand)){
                V p=cam.p+ray*z;
                V color=opaque(g.faces[v.id-1],v.u*z,v.v*z,p,view,pw*z,g.s,light);
                if(shutter&&(g.faces[v.id-1].m.k==EYE||((look.fill||look.shade)&&g.faces[v.id-1].m.k==CHITIN)))color=look.reflect(color,g.faces[v.id-1],shutter->face[v.id],v.u*z,v.v*z,view);
                c+=color;
                if(shutter&&z<depth)shutter->part(x,y)=shutter->face[v.id];
                depth=min(depth,z);
            }else{
                if(!has){
                    if(sand>0)sandColor=floor.sand(cam.p+primary*sand,view,pw*sand,g.s,light);
                    else sandColor=surfSky(-view,g.s);
                    has=true;
                }
                c+=sandColor;
                if(sand>0)depth=min(depth,sand);
            }
        }
        frame.color(x,y)=single?c:c*S;frame.z(x,y)=depth<1e7f?depth:0;
    }
    if(shade)*shade=std::move(light.contact);
    watch.mark("pixels");
}
}
