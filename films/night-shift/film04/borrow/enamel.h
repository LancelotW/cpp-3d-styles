#pragma once
#include "dance.h"

namespace tenants {
// The last fraction of a millimetre between the horny tip and calcite is
// solved on the actual tessellation in this lens. The grip is against a
// curved, slightly chipped, rolled surface, not an imaginary flat ellipse.
struct ContactLip {
    static constexpr int W=47,H=34;
    static constexpr float rate=80.f;
    struct Facet{
        V a,x,y;
        float dx,dy,dz,dw;
        float depth(float s,float t)const{
            float u=(s-a.x)*dx+(t-a.y)*dy;
            float v=(s-a.x)*dz+(t-a.y)*dw;
            return u>=-.0001f&&v>=-.0001f&&u+v<=1.0001f?a.z+u*x.z+v*y.z:-2.f;
        }
    };
    vector<Facet> faces[H*W];
    bool ready=false;
    static int first(float x){return int((x+.353f)*rate);}
    static int second(float y){return int((y+.432f)*rate);}
    void add(V a,V b,V c){
        float det=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
        if(abs(det)<1e-10f)return;
        float inv=1/det;
        Facet f{a,b-a,c-a,(c.y-a.y)*inv,(a.x-c.x)*inv,(a.y-b.y)*inv,(b.x-a.x)*inv};
        int lo=max(0,first(min({a.x,b.x,c.x}))),hi=min(W-1,first(max({a.x,b.x,c.x})));
        int l=max(0,second(min({a.y,b.y,c.y}))),h=min(H-1,second(max({a.y,b.y,c.y})));
        for(int j=l;j<=h;j++)for(int i=lo;i<=hi;i++)faces[i+W*j].push_back(f);
    }
    void build(int id,int level){
        auto&mesh=shellwork::surface(id,level);
        for(size_t k=1;k<mesh.local.size();++k){
            if(mesh.zone[k]<-.18f||mesh.zone[k]>.22f)continue;
            auto&a=mesh.local[k-1];auto&b=mesh.local[k];
            int n=int(min(a.size(),b.size()))-1;
            if(a.size()!=b.size())continue;
            for(int i=0;i<n;++i){
                add(a[i].p,b[i].p,a[i+1].p);
                add(a[i+1].p,b[i].p,b[i+1].p);
            }
        }
        ready=true;
    }
    float gap(V p)const{
        int x=first(p.x),y=second(p.y);
        if((unsigned)x>=W||(unsigned)y>=H)return 10;
        float nearest=-2.f;
        for(auto&f:faces[x+y*W])nearest=max(nearest,f.depth(p.x,p.y));
        return p.z-nearest;
    }
};
inline const ContactLip& lipMesh(const Stage&g,const ShellPose&s){
    static ContactLip lips[6][5];
    auto resolution=shellwork::resolution(g,s,s.D*g.cam.F/max(.01f,dot(shellCenter(s)-g.cam.p,g.cam.f)));
    auto& rim=lips[s.id][resolution];if(!rim.ready)rim.build(s.id,resolution);
    return rim;
}
inline void pinch(Stage&g,const CrabPose&c,int side,size_t begin){
    float hold=side>0?c.bigWeight:c.smallWeight;
    if(hold<.826f||c.twist>.74f||c.home!=c.id)return;
    if(c.id==0&&(side>0||g.s<22.97f||g.s>23.57f))return;
    if(c.id>0&&g.s<40.9f&&(c.id!=4||g.s<31.98f||g.s>33.46f))return;
    auto s=block(g.s).shells[c.id?c.id+1:5];
    auto& contour=lipMesh(g,s);
    V end=side>0?c.tipBig:c.tipSmall;
    V r=s.r()/s.D,u=s.u()/s.D,f=s.f()/s.D;
    float reach=.154f*c.D,maxMove=.015f*c.D;
    float slack=maxMove;
    for(size_t i=begin;i<g.faces.size();i++){
        auto&face=g.faces[i];if(face.m.k==HAIR)continue;
        for(V p:{face.a.p,face.b.p,face.c.p}){
            float q=len2(p-end);
            if(q>reach*reach)continue;
            V v=p-s.p,local(dot(v,r),dot(v,u),dot(v,f));
            float free=contour.gap(local)*s.D;
            if(free<-.027f*c.D)continue;
            float gain=ss(.173f,.066f,sqrtf(q)/c.D);
            if(gain>.22f)slack=min(slack,(free-s.D*(c.id==4&&side<0?.00084f:.00062f))/gain);
        }
    }
    if(slack>=maxMove-.0001f)return;
    V nudge=s.f()*(clip(slack,-.011f*c.D,maxMove)*ss(.826f,.991f,hold));
    auto close=[&](PN& v){v.p-=nudge*ss(.173f,.066f,len(v.p-end)/c.D);};
    for(size_t i=begin;i<g.faces.size();i++){
        auto&face=g.faces[i];
        close(face.a);close(face.b);close(face.c);
    }
}
}
