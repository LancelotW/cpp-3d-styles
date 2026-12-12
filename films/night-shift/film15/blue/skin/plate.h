#pragma once
#include "pigment.h"
namespace cetus {

struct Vertex {V p,n,q;float gate=1.f;};
struct Hit {V q;Ink ink;};
// Recover the corresponding flank at the pectoral root. One tangent
// projection suffices in the almost straight thoracic part of the spine.
inline V shoulderChart(const Pose&p,V world){
    V delta=world-p.root;
    float x=dot(delta,p.axis(X))/p.scale;
    Section s=p.section(x);
    V q=(world-s.p)/(p.scale*p.scale);
    x+=dot(q,s.along);
    float y=dot(q,s.up);
    if(p.mode==CALF)y/=1.f+.081f*ss(1.83f,-3.12f,x);
    return {x,skinArc(profile(x),y),1.f};
}

struct ShadeMap{
    static constexpr bool cheap=true;
    vector<ShadowTri>&out;
    void tri(const Vertex&a,const Vertex&b,const Vertex&c,Ink ink,const Pose&p){
        if(len2(cross(b.p-a.p,c.p-a.p))<1.e-18f)return;
        out.push_back({a.p,b.p,c.p,roughColour(ink,(a.q+b.q+c.q)/3.f,p)});
    }
};

struct Plate {
    static constexpr bool cheap=false;
    const Stage&g;
    Frame&f;
    Image<Hit> record;
    U slot=0;
    Plate(const Stage&g,Frame&f):g(g),f(f),record(f.w,f.h){}
    V project(V q)const{
        auto&c=g.cam;
        q-=c.p;float iz=1.f/dot(q,c.f);
        return {c.cx+c.F*iz*dot(q,c.r),c.cy-c.F*iz*dot(q,c.u),iz};
    }
    void render(const Vertex&a,const Vertex&b,const Vertex&d,Ink ink){
        V A=project(a.p),B=project(b.p),D=project(d.p);
        int x0=max(0,int(floorf(min(A.x,min(B.x,D.x))))),x1=min(f.w-1,int(floorf(max(A.x,max(B.x,D.x)))));
        if(x1<x0)return;
        int y0=max(0,int(floorf(min(A.y,min(B.y,D.y))))),y1=min(f.h-1,int(floorf(max(A.y,max(B.y,D.y)))));
        if(y1<y0)return;
        V v=B-A,w=D-A;
        float det=v.x*w.y-v.y*w.x;
        if(abs(det)<1e-10f)return;
        // Use the projected triangle winding at silhouette samples. A
        // smooth vertex normal can straddle the plane of a narrow pleat.
        float facing=det<0?-1.f:1.f;
        float ax=w.y/det,ay=-w.x/det,bx=-v.y/det,by=v.x/det;
        bool thin=(x1-x0)*(y1-y0)>359&&abs(det)<.387f*(x1-x0)*(y1-y0);
        for(int j=y0;j<=y1;j++){
            int first=x0,last=x1;float y=j+.5f-A.y;
            if(thin){
                float lo=-2.e7f,hi=2.e7f;
                auto crop=[&](float d,float e){
                    if(d>.0f)lo=max(lo,-e/d);else if(d<.0f)hi=min(hi,-e/d);else if(e<-.00002f)hi=-3.e7f;
                };
                crop(ax,ay*y);crop(bx,by*y);crop(-ax-bx,1-y*(ay+by));
                if(lo>hi)continue;
                first=max(first,int(floorf(A.x+lo-.001f)));
                last=min(last,int(floorf(A.x+hi+.001f)));
            }
            for(int i=first;i<=last;i++){
                float x=i+.5f-A.x;
                float u=x*ax+y*ay,t=x*bx+y*by;
                if(u<-.000016f||t<-.000016f||u+t>1.000016f)continue;
                float z=1.f/(A.z+u*v.z+t*w.z);
                if(z>=f.z(i,j)||z<=.0f)continue;
                float r=u*B.z*z,s=t*D.z*z,l=1-r-s;
                f.z(i,j)=z;f.n(i,j)=(a.n*l+b.n*r+d.n*s)*facing;
                record(i,j)={a.q*l+b.q*r+d.q*s,ink};
            }
        }
    }
    void tri(const Vertex&a,const Vertex&b,const Vertex&c,Ink ink,const Pose&){
        const auto&cam=g.cam;
        float da=dot(a.p-cam.p,cam.f),db=dot(b.p-cam.p,cam.f),dc=dot(c.p-cam.p,cam.f);
        constexpr float near=.016f;
        ink.bits|=slot<<28;
        if(min(da,min(db,dc))>=near){render(a,b,c,ink);return;}
        if(max(da,max(db,dc))<=near)return;
        Vertex in[]={a,b,c},cut[5];
        float z[]={da,db,dc};int n=0;
        for(int i=0;i<3;i++){
            int j=(i+1)%3;
            if(z[i]>=near)cut[n++]=in[i];
            if((z[i]>=near)==(z[j]>=near))continue;
            float h=(near-z[i])/(z[j]-z[i]);
            cut[n++]={mix(in[i].p,in[j].p,h),mix(in[i].n,in[j].n,h),mix(in[i].q,in[j].q,h)};
        }
        for(int i=2;i<n;i++)render(cut[0],cut[i-1],cut[i],ink);
    }
    void flush(){
        for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
            Hit hit=record(x,y);
            if(!hit.ink.bits)continue;
            const Pose&p=g.whales[hit.ink.bits>>28];
            V n=un(f.n(x,y));
            V ray=g.cam.ray(x+.5f,y+.5f);

            float pixel=f.z(x,y)/(p.scale*g.cam.F);
            float glancing=sat(-dot(ray,n));
            pixel*=1+.47f*sq(1-glancing);
            Sample a;
            if(hit.ink.part()==WING&&hit.q.x<.056f&&p.loss<.098f){
                // Let the same pigment and weathering cross the crease.
                float w=ss(.056f,.017f,hit.q.x)*ss(.098f,.041f,p.loss);
                V other=n;
                V q=shoulderChart(p,g.cam.p+ray*f.z(x,y));
                Sample base=paint(Ink(HIDE,hit.ink.side()),q,other,pixel,p);
                if(w>=1.f){n=other;a=base;}
                else{
                    a=paint(hit.ink,hit.q,n,pixel,p);
                    n=un(mix(n,other,w));
                    a.c=mix(a.c,base.c,w);a.gloss=mix(a.gloss,base.gloss,w);
                }
            }else a=paint(hit.ink,hit.q,n,pixel,p);
            float back=dot(n,ray);
            if(back>-.001f)n=un(n-ray*((back+.001f)/len2(ray)));
            f.color(x,y)=a.c;f.sheen(x,y)=a.gloss;f.n(x,y)=n;
        }
    }
};
}
