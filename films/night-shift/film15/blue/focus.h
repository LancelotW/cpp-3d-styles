#pragma once
#include "suspension.h"
namespace blue {
// Occlusion from nearby relief is estimated in the visible hemisphere.
// Tight contact at the bases of shell plates is resolved at the image
// scale, independent of the ocean-wide directional shadow map.
inline void contact(Frame& f,const Stage& g){
    if(g.shot!=MARKINGS&&g.shot!=STILL&&g.shot!=VEIL)return;
    auto& c=g.cam;
    V disk[72];
    for(int i=0;i<72;i++){
        float a=TAU*i/72;disk[i]=V(cosf(a),sinf(a),0);
    }
    for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
        int index=j*f.w+i;
        float z=f.z[index];if(z>8.f)continue;
        V n=f.n[index];
        V camNormal(dot(n,c.r),-dot(n,c.u),dot(n,c.f));
        float scale=c.F/z;
        float ext=min(58.f,.125f*scale);
        float start=2.f;
        float a=0;
        U seed=mixhash(key(i,j,484));
        int p=seed%72;
        float phase=(seed>>12)*.000000953674316f;
        for(int k=0;k<14;k++){
            V d=disk[p];
            float r=start+ext*sq((k+phase)/14.f);
            int x=std::lround(d.x*r),y=std::lround(d.y*r);
            float z2=f.z.at(i+x,j+y);
            float dz=(z2-z)*scale;
            if(abs(dz)<ext*2){
                float dx=x+(i+.5f+x-c.cx)*dz/c.F;
                float dy=y+(j+.5f+y-c.cy)*dz/c.F;
                float distance=sqrtf(max(.01f,dx*dx+dy*dy+dz*dz));
                float mu=dot(camNormal,V(dx,dy,dz))/distance;
                a+=max(0.f,mu-.13f)*ss(ext*2,.17f*ext,distance);
            }
            p+=27;if(p>=72)p-=72;
        }
        float occ=1/(1+.353f*a);
        f.color[index]*=occ;
        f.sheen[index]*=sqrtf(occ);
    }
}
inline void focus(Frame& frame,const Stage& g){
    auto& c=g.cam;
    if(g.shot==WEIGHT)return;
    const int w=frame.w,h=frame.h;
    Mask radii(w,h);
    int cx=(w+15)/16,cy=(h+15)/16;
    Mask near(cx,cy);
    bool some=false;
    float limit=min(16.f,max(6.f,w*.0103f));
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        int k=j*w+i;
        float x=clip(.5f*c.iris*c.F*(1/max(.061f,frame.z[k])-1/c.focus),-limit,limit);
        radii[k]=x;
        if(abs(x)>.46f)some=true;
        near(i/16,j/16)=max(near(i/16,j/16),x);
    }
    if(!some)return;
    Mask tiles=near;
    for(int j=0;j<cy;j++)for(int i=0;i<cx;i++)for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)
        tiles(i,j)=max(tiles(i,j),near.at(i+x,j+y));
    Pic out(w,h);
    constexpr int groups=40;
    V petals[groups][groups+1];
    for(int n=1;n<=groups;n++)for(int i=0;i<n;i++){
        float a=i*2.39996323f,r=sqrtf((i+.51f)/n);
        petals[i][n]=V(r*cosf(a),r*sinf(a),r);
    }
    auto& src=frame.color;
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        int k=j*w+i;
        float center=radii[k],blur=abs(center);
        float spread=max(blur,tiles(i/16,j/16)*.94f);
        if(spread<=.46f){out[k]=src[k];continue;}
        V low=src[k];float total=1.f;
        int count=min(40,4+int(3.05f*spread));
        for(int p=0;p<count;p++){
            V a=petals[p][count]*spread;
            int x=std::clamp(i+int(std::nearbyint(a.x)),0,w-1),y=std::clamp(j+int(std::nearbyint(a.y)),0,h-1);
            int m=y*w+x;
            float r=radii[m];
            // A point in front can cover this sample with its own pupil.
            // A farther surface contributes only through an uncovered pupil.
            float coverage=ss(.61f,-.36f,a.z-max(0.f,r));
            float same=ss(.61f,-.36f,a.z-blur)*ss(2.39f,.378f,abs(center-r));
            float v=max(coverage,same);
            // The pupil travels continuously between pixels in a remote
            // reflection. Use the pixel aperture there without borrowing
            // any light across the edge of the focused animal.
            bool far=center< -1.51f&&abs(center-r)<.27f;
            low+=(far?src.sample(i+a.x,j+a.y):src[m])*v;
            total+=v;
        }
        out[k]=low/total;
    }
    frame.color=std::move(out);
}
}
