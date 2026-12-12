#pragma once
#include "navigation.h"

namespace littoral {

// Reflect the exposed HDR plate about the still-water datum into a virtual
// eye below the bay. Reprojecting actual stone and sail radiance preserves
// their own cast shadows, lantern light and woven colour in the sea. The
// second projection below uses the true normal of a displaced water point.
struct Echo { V c;float z=FAR; };
struct Mirror {
    Image<Echo> plate;
    V forward,right,eye;
    float focus,cx;
    struct Target{V p;float radius,start,end;};
    vector<Target> hull;
    Mirror(const Frame&f,const Stage&g,const Fleet&fleet){
        const auto&cam=g.cam;
        forward=un(V(cam.f.x,0,cam.f.z));right=cross(Y,forward);
        eye=cam.p-Y*(2*cam.p.y);
        int w=int(.67f*f.w+6),h=int(.365f*f.w+5);
        plate=Image<Echo>(w,h);focus=cam.F*.535f;cx=.5f*w;
        for(auto&b:fleet.ships){
            float d=dot(b.p-eye,forward);
            if(d>-.5f*b.L&&b.rig!=LENS)
                hull.push_back({b.p,b.L*.65f,d-.75f*b.L,d+.75f*b.L});
        }
        std::sort(hull.begin(),hull.end(),[](const Target&a,const Target&b){return a.start<b.start;});
        float invf=1.f/cam.F;
        V step=cam.r*invf;
        for(int y=0;y<f.h;y++){
            V ray=cam.ray(.5f,y+.5f);
            for(int x=0;x<f.w;x++){
                float z=f.z(x,y);if(z>=FAR-.1f)continue;
                V q=(ray+step*x)*z;
                if(q.y+cam.p.y<-.045f)continue;
                q.y+=2*cam.p.y;
                float d=dot(q,forward);if(d<.15f)continue;
                float F=focus/d;
                int i=int(cx+F*dot(q,right)),j=int(F*q.y);
                if(unsigned(i)>=unsigned(w)||unsigned(j)>=unsigned(h))continue;
                Echo&hit=plate(i,j);
                if(d<hit.z)hit={f.color(x,y),d};
            }
        }
        for(int j=1;j<h-1;j++){
            Echo*p=&plate(0,j);
            for(int i=1;i<w-1;i++){
                if(p[i].z<FAR-.1f)continue;
                if(p[i-1].z<FAR-.1f&&p[i+1].z<FAR-.1f)
                    p[i]=p[i-1].z<p[i+1].z?p[i-1]:p[i+1];
                else if(p[i-w].z<FAR-.1f&&p[i+w].z<FAR-.1f)
                    p[i]=p[i-w].z<p[i+w].z?p[i-w]:p[i+w];
            }
        }
    }
    inline const Echo*sample(float u,float v,float d)const{
        if(d<.025f)return nullptr;
        float inv=focus/d;
        int x=int(cx+inv*u),y=int(v*inv);
        if(unsigned(x)>=unsigned(plate.w)||unsigned(y)>=unsigned(plate.h))return nullptr;
        return &plate(x,y);
    }
    inline const Echo*query(V p,V d)const{
        if(d.y<-.055f)return nullptr;
        V a=p-eye;
        float front=dot(a,forward),side=dot(a,right);
        float fd=dot(d,forward),sd=dot(d,right);
        float inv=1.f/max(.024f,1-d.y*d.y);
        for(auto&b:hull){
            if(b.end<front-.51f)continue;
            V v=b.p-p;
            float along=(v.x*d.x+v.z*d.z)*inv;
            if(along<-.56f*b.radius)continue;
            float miss=v.x*d.z-v.z*d.x;
            if(miss*miss>sq(b.radius))continue;
            float r=max(.0f,along);
            auto q=sample(side+r*sd,a.y+r*d.y,front+r*fd);
            if(q&&q->z>front-.32f&&q->z>b.start&&q->z<b.end)return q;
        }
        if(d.z<.012f||d.y>.95f)return nullptr;
        float r=max(0.f,(22.7f-p.z)/d.z);
        auto q=sample(side+r*sd,a.y+r*d.y,front+r*fd);
        if(q&&q->z>front-.18f&&q->z<FAR-.1f)return q;
        return nullptr;
    }
};
}
