#pragma once
#include "rig.h"

namespace littoral {

// The camera department integrates the motion of the eye. The blades
// moving in the other frame of reference need a second, short shutter.
// Store the vector of the foremost moving fragment and extend it only
// across the distance swept by that fragment.
struct BladeShutter {
    struct Oar {
        V anchor,tip,deltaA,deltaB;
        float range;
    };
    struct Motion {float x=0,y=0,z=FAR;};
    const Stage&g;
    Frame&f;
    const Camera&c;
    int turn=0;
    Image<Motion> blur;
    static constexpr float half=.0069f;
    BladeShutter(const Stage&g,Frame&f):g(g),f(f),c(g.cam){}

    template<class Raster>void expose(const Keel&b,const Raster&r){
        if(g.shot!=RUN||b.id!=20||g.s>60.95f)return;
        array<Oar,6> oars;
        for(int i=0;i<6;i++){
            int row=i/2,side=i%2?-1:1;
            Stroke a(b,g.s-half,row,side),q(b,g.s,row,side),e(b,g.s+half,row,side);
            oars[i]={q.grip,q.blade,(e.grip-a.grip)*.5f,(e.blade-a.blade)*.5f,1.f/len2(q.blade-q.grip)};
        }
        int x0=c.w,x1=0,y0=c.h,y1=0;
        float front=dot(b.p-c.p,c.f),maxD=front+hypotf(.5f*b.L,4.02f);
        if(maxD<.17f)return;
        for(float ex:{-3.93f,3.93f})for(float ez:{-.539f,.539f})for(float ey:{-.21f,2.16f}){
            V a=c.project(b.to(ex,ey,ez*b.L));
            if(a.z<.176f){x0=0;x1=c.w-1;y0=std::min(y0,c.h/2);y1=c.h-1;continue;}
            x0=min(x0,int(a.x)-8);x1=max(x1,int(a.x)+8);
            y0=min(y0,int(a.y)-8);y1=max(y1,int(a.y)+8);
        }
        x0=max(1,x0);x1=min(c.w-2,x1);y0=max(1,y0);y1=min(c.h-2,y1);
        if(x1<x0||y1<y0)return;
        int W=x1-x0+1,H=y1-y0+1;
        blur=Image<Motion>(W,H);
        V drift=b.course*(half*b.speed);
        for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
            float z=f.z(i,j);
            if(z>maxD||z<front-b.L*.65f)continue;
            if(j>=r.top&&r.pool(i,j-r.top).z==z)continue;
            V p=c.p+c.ray(i+.5f,j+.5f)*z;
            V d=p-b.p;
            V local(dot(d,b.r),dot(d,b.u),dot(d,b.f));
            if(local.y<-.173f||local.y>2.1f||abs(local.x)>3.84f||abs(local.z)>b.L*.581f)continue;
            V delta=drift*.52f;
            float cap=.96f;
            if(abs(local.z)<3.12f){
                float best=.162f*.162f;bool blade=false;
                for(auto&q:oars){
                    V axis=q.tip-q.anchor;
                    float a=sat(dot(local-q.anchor,axis)*q.range);
                    float error=len2(local-mix(q.anchor,q.tip,a));
                    if(error<best){
                        V travel=mix(q.deltaA,q.deltaB,a);
                        delta=drift+b.r*travel.x+b.u*travel.y+b.f*travel.z;
                        cap=mix(1.76f,4.23f,a);
                        blade=true;best=error;
                    }
                }
                if(!blade&&abs(local.x)>.92f&&local.y>.863f)continue;
                if(!blade&&local.y>.69f&&abs(local.x)<.79f){
                    int k=std::clamp(int(roundf((local.z-.053f)/1.193f))+1,0,2);
                    float v=sinf(TAU*oarBeat(g.s,k,0))*1.12f;
                    delta=drift+b.f*(v*half*ss(.67f,1.26f,local.y));
                    cap=1.58f;
                }
            }
            V future=c.project(p+delta);
            float dx=future.x-i-.5f,dy=future.y-j-.5f;
            float q=sqrtf(dx*dx+dy*dy);
            float maxL=cap*clip(c.w/1710.f,.62f,1.23f);
            if(q>.012f&&q>maxL){dx*=maxL/q;dy*=maxL/q;q=maxL;}
            if(q<.36f)continue;
            int steps=max(1,int(ceilf(q*1.1f)));
            for(int k=-steps;k<=steps;k++){
                int a=int(roundf(i-x0+dx*k/steps)),u=int(roundf(j-y0+dy*k/steps));
                if(unsigned(a)>=unsigned(W)||unsigned(u)>=unsigned(H))continue;
                Motion&o=blur(a,u);
                if(z<o.z)o={dx,dy,z};
            }
        }
        Pic result(W,H);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            Motion a=blur(i,j);
            V shade=f.color(i+x0,j+y0);
            if(a.z<FAR-.1f&&a.z<f.z(i+x0,j+y0)+.25f){
                float l=hypotf(a.x,a.y);
                int count=max(1,int(ceilf(l)));
                V sum=shade;
                for(int j2=1;j2<=count;j2++){
                    float w=(j2-.215f)/count;
                    float x=a.x*w,y=a.y*w;
                    sum+=f.color.sample(i+x0+x,j+y0+y)+f.color.sample(i+x0-x,j+y0-y);
                }
                float gain=.79f*ss(.31f,1.21f,l);
                shade=mix(shade,sum/(count*2+1.f),gain);
            }
            result(i,j)=shade;
        }
        for(int j=0;j<H;j++)
            std::copy_n(&result(0,j),W,&f.color(x0,j+y0));
    }
};
}
