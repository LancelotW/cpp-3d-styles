#pragma once
#include "lens.h"
#include "optics.h"
#include "strand.h"
#include "lettering.h"
#include "exposure.h"
namespace coast {
inline void develop(const Stage&g,Frame&frame,const StageFloor&floor,int samples=2,Exposure*shutter=nullptr,Footing*shade=nullptr){
    Camera cam=g.cam;
    Timer watch;
    Raster raster(cam.scaled(samples));raster.draw(g);watch.mark("geometry");
    Illumination light;light.build(g);watch.mark("shadeMap");
    float S=1.f/(samples*samples);
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int a=x*samples,b=y*samples;
        auto a0=raster.image(a,b),a1=raster.image(a+samples-1,b+samples-1);
        bool single=a0.id==a1.id&&a0.id==raster.image(a,b+samples-1).id&&a0.id==raster.image(a+samples-1,b).id;
        V primary=cam.ray(x+.5f,y+.5f);float pw=1/cam.F;
        V view=un(-primary);
        float sand=seaBed(cam.p,primary);V sandColor=0;bool has=false;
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
// In the last fraction of a millimetre of backwash, a foot or a wide
// shell blocks the sky that a shallow reflection ray would otherwise hit.
// Protect that narrow contact shadow while allowing genuine foam past it.
inline void passLight(Frame&frame,const Frame&bed,const Camera&cam,const Footing&shade){
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int k=x+y*cam.w;
        float z=bed.z[k];
        if(z<.1f||z>89.f||frame.z[k]!=z)continue;
        V dir=cam.ray(x+.5f,y+.5f);
        float height=cam.p.y+dir.y*z;
        if(height<-.072f||height>.061f)continue;
        V p=cam.p+dir*z;
        float amount=ss(.891f,.132f,shade.shade(p));
        if(amount<.007f)continue;
        V delta=frame.color[k]-bed.color[k];
        V sky(max(.0f,delta.x),max(.0f,delta.y),max(.0f,delta.z));
        frame.color[k]-=sky*(.957f*amount);
    }
}
inline void finish(Frame&frame,const Camera&cam){
    if(!getenv("SHARP"))focus(frame,cam);
    glow(frame.color,.287f);
}

inline void shoot(Shot shot,int w,int h){
    Blocking b=block(shot.seconds);
    Camera cam=shot.lens(w,h,b);
    Stage g(cam,shot.seconds);StageFloor floor;
    surfGeometry(g,b);setDress(g,floor,b);
    Exposure shutter(cam);
    shutter.registerPart(g.faces.size(),0);
    for(auto&c:b.crabs)if(c.visible){
        hermit(g,c);shutter.registerPart(g.faces.size(),c.id+1);
    }
    for(auto&sh:b.shells)if(sh.visible){
        spiral(g,sh);shutter.registerPart(g.faces.size(),sh.id+6);
    }
    int samples=2;if(auto x=getenv("SHORE_SAMPLES"))samples=std::clamp(atoi(x),1,3);
    if(getenv("SKYTIME"))fprintf(stderr,"%.3fs %zu triangles ",g.s,g.faces.size());
    Frame frame(w,h);Footing groundShade;develop(g,frame,floor,samples,&shutter,&groundShade);
    Timer watch;
    shutter.roll(frame,shot,b,cam);watch.mark("exposure");
    float s=shot.seconds;
    bool preserve=s<7.84f||(s>15.41f&&s<26.88f)||(s>69.45f&&s<83.3f)||s>84.12f;
    Frame bed(0,0);
    if(preserve)bed=frame;
    surfLayer(frame,cam,shot.seconds,b);
    if(preserve)passLight(frame,bed,cam,groundShade);
    watch.mark("surf");
    finish(frame,cam);watch.mark("optics");
    if(shot.id==1)filmTitle(frame.color,shot.seconds);
    writeFrame(frame.color);
    if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
}
