#pragma once
#include "mesh.h"
namespace animals::sleeve {
// A tactile map for the underside of the flipper. Local x runs out along
// the reach of the fin, local z points through the cleft into open water.
// y retains its world elevation, including the fall of the soft substrate.
struct Basin {
    static constexpr int W=255,H=211;
    static constexpr float dx=.009f,x0=-1.143f,z0=-.928f;
    V center,Xaxis,Zaxis;
    Mask lower{W,H},upper{W,H};
    explicit Basin(const cetus::Pose&p){
        center=dark::refuge(p);center.y=0;
        Zaxis=p.fin(-1,.536f,0)-p.fin(-1,.536f,.73f);Zaxis.y=0;Zaxis=un(Zaxis);
        Xaxis=cross(Zaxis,Y);if(dot(Xaxis,p.fin(-1,.59f)-center)<0)Xaxis=-Xaxis;
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            V q=world({x0+x*dx,0,z0+y*dx});
            lower(x,y)=dark::bed(q.x,q.z)+.00091f;upper(x,y)=1.24f;
        }
        // Rasterise the exact underside in plan. The plane of each small
        // triangle, not a generic arch, sets the amount of room to turn.
        constexpr int m=107,n=286;
        V a[m+1],b[m+1];
        auto flatten=[&](V p){
            V q=p-center;
            return V((dot(q,Xaxis)-x0)/dx,(dot(q,Zaxis)-z0)/dx,q.y);
        };
        auto cover=[&](V l,V q,V r){
            int left=max(0,int(ceilf(min(l.x,min(q.x,r.x)))));
            int right=min(W-1,int(floorf(max(l.x,max(q.x,r.x)))));
            int top=max(0,int(ceilf(min(l.y,min(q.y,r.y)))));
            int bottom=min(H-1,int(floorf(max(l.y,max(q.y,r.y)))));
            V ab=q-l,ac=r-l;float det=ab.x*ac.y-ab.y*ac.x;
            if(abs(det)<1.e-7f)return;
            for(int j=top;j<=bottom;j++)for(int i=left;i<=right;i++){
                float u=((i-l.x)*ac.y-(j-l.y)*ac.x)/det;
                float v=((j-l.y)*ab.x-(i-l.x)*ab.y)/det;
                if(u>=-.0001f&&v>=-.0001f&&u+v<=1.0001f)
                    upper(i,j)=min(upper(i,j),l.z+u*ab.z+v*ac.z-.00047f);
            }
        };
        for(int i=0;i<=n;i++){
            float t=mix(.216f,.876f,i/float(n));
            for(int j=0;j<=m;j++){
                float u=j/float(m);
                b[j]=flatten(p.fin(-1,t,u*u*(1.445f-.445f*u),-1));
                if(i&&j>0){
                    cover(a[j-1],a[j],b[j]);cover(a[j-1],b[j],b[j-1]);
                }
            }
            std::copy_n(b,m+1,a);
        }
    }
    V world(V q)const{return center+Xaxis*q.x+Zaxis*q.z+Y*q.y;}
    V local(V q)const{return V(dot(q-center,Xaxis),q.y,dot(q-center,Zaxis));}
    float bed(V p)const{
        float u=(p.x-x0)/dx,v=(p.z-z0)/dx;
        if(u>=0&&u<W-1&&v>=0&&v<H-1)return lower.sample(u,v);
        V q=world(p);return dark::bed(q.x,q.z);
    }
    float roof(V p)const{
        if(p.z>.186f||p.x<-.93f)return 1.24f;
        float u=(p.x-x0)/dx,v=(p.z-z0)/dx;
        if(u>=0&&u<W-1&&v>=0&&v<H-1)return upper.sample(u,v);
        return 1.24f;
    }
    V raised(V p)const{p.y+=bed(p);return p;}
    V clamp(V p,float radius)const{
        float y0=bed(p)+radius;
        float y1=max(y0,roof(p)-radius);
        p.y=clip(p.y,y0,y1);return p;
    }
};
inline const Basin& basin(){
    // The whale and the floor are still throughout this shot. Sampling the
    // same resting pose makes random access independent of seek order.
    static const Basin g(dark::whale(83.f));
    return g;
}
}
