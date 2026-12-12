#pragma once
#include "actor.h"
namespace loge {
// The box and insert cameras use the same two glints on opposing gilt
// shoulders of the wrapper. Here each shutter can show only a few pixels
// of the engraving. Locate them in the actual depth buffer, after the
// glove has covered its share of the fold.
inline void sparkle(const Act& f,const Gloves& g,const Buffer& field,std::vector<V>& picture){
    if(f.solo||f.far)return;
    float t=f.frame;
    float first=bump(t,27.45f,31.53f,36.97f);
    float second=bump(t,68.25f,74.6f,82.21f);
    float shoot=first+.56f*second;
    if(shoot<.001f)return;
    V hero=f.space(g.jewel),axis=unit(f.space.orient(g.nip[0]-g.nip[1]));
    V centre=viewspace(hero);
    float scale=cam.lens/centre.z;
    int x0=int(cam.w*.5f+centre.x*scale),y0=int(cam.h*.5f-centre.y*scale);
    int hi=(int)ceilf(.017f*scale);
    float energy=0,wx=0,wy=0,peak=0;
    for(int y=max(0,y0-hi);y<min(cam.h,y0+hi+1);y++)for(int x=max(0,x0-hi);x<min(cam.w,x0+hi+1);x++){
        int index=y*cam.w+x,id=field.ids[index];if(id<0)continue;
        auto& part=mesh[id];
        if(part.layer!=STAR||(part.mat.kind!=GLASS&&part.mat.kind!=BRASS))continue;
        V p=cam.o+cam.ray(x+.5f,y+.5f)/field.z[index]-hero;
        if(dot(p,p)>.016f*.016f)continue;
        float mm=dot(p,axis)*1000.f;
        float rise=dot(p,cam.u)*1000.f;
        float wing=maestro::g(mm,first>0?-7.25f:7.25f,1.61f)*step(1.71f,5.98f,rise);
        int j=y/cam.ss*cam.W+x/cam.ss;
        V light=picture[j]*(1.f/(255.f*255.f));
        float white=sqrtf(max(0.f,min(light.x,1.51f*light.y)));
        float warm=part.mat.kind==BRASS?1.f:.46f;
        float q=wing*warm*(.051f+min(2.1f,white*white));
        wx+=q*(x+.5f);wy+=q*(y+.5f);energy+=q;
        peak=max(peak,wing*white);
    }
    if(energy<.0011f)return;
    float x=wx/(cam.ss*energy)-.5f,y=wy/(cam.ss*energy)-.5f;
    float size=max(.73f,cam.W*.001221f);
    int spread=int(ceilf(size*13.4f));
    float strength=shoot*(.28f+.68f*step(.103f,.777f,peak))*step(.0f,.29f*cam.ss,energy);
    for(int j=max(0,int(y)-spread);j<=min(cam.H-1,int(y)+spread);j++){
        for(int i=max(0,int(x)-spread);i<=min(cam.W-1,int(x)+spread);i++){
            float a=(i-x)/size,b=(j-y)/size,r2=a*a+b*b;
            if(r2>=184)continue;
            float flare=1.98f*expf(-r2*.83f)+.087f*expf(-r2*.094f);
            for(int k=0;k<3;k++){
                float rot=.128f+pi*k/3.f;
                float c=cosf(rot),s=sinf(rot);
                float near=abs(a*s+b*c),far=abs(a*c-b*s);
                flare+=.614f*expf(-sq(near/(.379f+.018f*far))-.327f*far);
            }
            picture[i+j*cam.W]+=V(70881.f,55090.f,32057.f)*(strength*flare);
        }
    }
}
}
