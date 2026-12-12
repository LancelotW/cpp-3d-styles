#pragma once
#include "bounce.h"
namespace solaire {
// Single-scatter sunlight in the hall. Integrate in a coarse frustum and
// stop at the full-resolution surface, retaining thin shafts at occluders.
struct AirColumn {
    static constexpr int count=22;
    float accum[count+1];
};
inline void shafts(Frame&b,const Lens&lens,const Stage&a,const Sunshine&map,const Arcade&window){
    if(a.shot==10||a.shot==9)return;
    constexpr float spacing=.48f;
    constexpr int pitch=11;
    int cols=(b.w+pitch-1)/pitch+1,rows=(b.h+pitch-1)/pitch+1;
    vector<AirColumn> grid(cols*rows);
    for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
        V v=lens.pixelRay(i*pitch,j*pitch);
        float phase=.42f+.67f*sq(sat(.5f+.5f*dot(norm(v),sun)));
        auto&column=grid[i+cols*j];column.accum[0]=0;
        for(int k=0;k<AirColumn::count;k++){
            V p=lens.eye+v*((k+.5f)*spacing);
            float d=0;
            if(p.y>-.005f&&p.z>=0.f&&p.z<8.933f&&abs(p.x)<5.97f&&p.y<4.f){
                float h=map.visibility(p,.7f);
                float side=window.transmission(p,.74f);
                float local=.78f+.22f*noise(p.x*1.2f+.026f*a.t,p.z*1.56f-.13f*p.y);
                d=(.069f+h*phase+.34f*side)*local;
            }
            column.accum[k+1]=column.accum[k]+d*spacing;
        }
    }
    for(int y=0,m=0;y<b.h;y++)for(int x=0;x<b.w;x++,m++){
        int u=x/pitch,v=y/pitch;
        float dx=(x-u*pitch)*(1.f/pitch),dy=(y-v*pitch)*(1.f/pitch);
        float d=min(AirColumn::count-.001f,1.f/max(1e-4f,b.inv[m]*spacing));
        int q=int(d);float f=d-q;
        const AirColumn*p=grid.data()+v*cols+u;
        auto z=[&](int offset){return lerp(p[offset].accum[q],p[offset].accum[q+1],f);};
        float light=lerp(lerp(z(0),z(1),dx),lerp(z(cols),z(cols+1),dx),dy);
        b.rgb[m]=b.rgb[m]*(1-.0042f*light)+V(.0048,.00352,.00206)*light;
    }
}
inline void motes(Frame&b,const Lens&lens,const Stage&a,const Sunshine&map,const Arcade&window){
    if(a.shot>=9)return;
    Rand r(79684);
    for(int i=0;i<1250;i++){
        float phase=r()*tau;
        float u=phase+a.t*r(.53f,1.58f);
        V p{r(-4.8f,4.81f),r(.17f,3.69f),r(.09f,7.89f)};
        p+=V(.091f*sinf(u+.79f),.066f*sinf(u*.74f),.138f*sinf(u*.653f));
        p.z+=r(.237f,1.45f)*step(46.3f,51.72f,a.t);
        float grain=r(),size=r(.38f,.94f);
        V pt=lens.view(p);if(pt.z<.207f)continue;
        V q=lens.screen(pt);
        if(q.x<0||q.x>=b.w||q.y<0||q.y>=b.h)continue;
        float lit=map.visibility(p,.55f)+.565f*window.transmission(p,.55f);
        if(lit<.28f)continue;
        float rr=max(.46f,min(2.17f,b.w*.00043f*size/sqrtf(max(pt.z*.37f,.18f))));
        float bright=(.053f+.218f*pow4(grain))*lit/(.87f+.29f*rr*rr);
        float k=2.9f*rr;
        for(int y=max(0,int(q.y-k));y<=min(b.h-1,int(q.y+k));y++)
            for(int x=max(0,int(q.x-k));x<=min(b.w-1,int(q.x+k));x++){
                int j=y*b.w+x;if(b.inv[j]>q.z)continue;
                float w=expf(-(sq(x-q.x)+sq(y-q.y))/(rr*rr));
                b.rgb[j]+=V(.96,.749,.409)*(bright*w);
            }
    }
}
}
