#pragma once
#include "location.h"
namespace littoral {
// Tracing the surface into the main exposure loses precisely the underside
// of the moving lip. The underside, the nacre ring and the polished hollow
// are all one ray target here. Save indices into the actual camera mesh so
// the reflection turns with the marking, the irregular ridges and the roll.
struct Silver {
    struct Facet { V a,e,f,mid; int face; };
    struct Node {
        V lo=V(1.e5f),hi=V(-1.e5f);
        int first,count,right,axis;
        inline void enclose(V p){
            lo={min(lo.x,p.x),min(lo.y,p.y),min(lo.z,p.z)};
            hi={max(hi.x,p.x),max(hi.y,p.y),max(hi.z,p.z)};
        }
        inline bool hit(V p,V reciprocal,float cap)const{
            V a=(lo-p)*reciprocal,b=(hi-p)*reciprocal;
            float lo=max(.0014f,max(min(a.x,b.x),max(min(a.y,b.y),min(a.z,b.z))));
            float hi=min(cap,min(max(a.x,b.x),min(max(a.y,b.y),max(a.z,b.z))));
            return hi>=lo;
        }
    };
    struct Contact {
        float t=10.42f,u=0,v=0; int face=-1;
    };
    vector<Facet> items;
    vector<Node> tree;
    const Stage* mesh=nullptr;
    V centre;
    float weight=0;
    int branch(int l,int r){
        int id=tree.size(); tree.emplace_back();
        Node &n=tree[id];
        Node centroids;
        for(int i=l;i<r;i++){
            const auto&t=items[i];
            n.enclose(t.a);n.enclose(t.a+t.e);n.enclose(t.a+t.f);
            centroids.enclose(t.mid);
        }
        n.lo-=V(.00008f);n.hi+=V(.00008f);
        n.first=l;n.count=r-l;
        if(r-l<=7)return id;
        V d=centroids.hi-centroids.lo;
        int axis=d.x>d.y?(d.x>d.z?0:2):(d.y>d.z?1:2);
        int mid=(l+r)/2;
        auto by=[axis](const Facet&a,const Facet&b){return a.mid[axis]<b.mid[axis];};
        std::nth_element(items.begin()+l,items.begin()+mid,items.begin()+r,by);
        tree[id].axis=axis;tree[id].count=0;
        branch(l,mid);
        int right=branch(mid,r);
        tree[id].right=right;
        return id;
    }
    void assemble(const Stage&g,int first,V c){
        items.clear();tree.clear();mesh=&g;centre=c;
        weight=(first>0?ss(15.38f,15.84f,g.s)*ss(20.f,19.57f,g.s):0.f);
        if(weight<=0)return;
        items.reserve(g.faces.size()-first);
        for(int i=first;i<g.faces.size();i++){
            auto &f=g.faces[i]; if(f.m.k!=SHELL&&f.m.k!=NACRE)continue;
            V p=f.a.p,e=f.b.p-p,h=f.c.p-p;
            if(len2(cross(e,h))<1.e-16f)continue;
            items.push_back({p,e,h,p+(e+h)*(1.f/3),i});
        }
        if(items.empty()){weight=0;return;}
        tree.reserve(items.size()/2+2);
        branch(0,int(items.size()));
    }
    inline Contact cast(V p,V r)const{
        auto reciprocal=[](float v){return abs(v)<1.e-9f?(v<0?-1.e9f:1.e9f):1.f/v;};
        V ri(reciprocal(r.x),reciprocal(r.y),reciprocal(r.z));
        Contact a;
        int stack[42],top=1;stack[0]=0;
        while(top>0){
            int i=stack[--top];auto &n=tree[i];
            if(!n.hit(p,ri,a.t))continue;
            if(!n.count){
                int l=i+1,b=n.right;if(r[n.axis]<0)swap(l,b);
                stack[top++]=b;stack[top++]=l;
                continue;
            }
            for(int m=n.first;m<n.first+n.count;m++){
                auto &f=items[m];
                V q=cross(r,f.f);float det=dot(f.e,q);
                if(abs(det)<1.e-10f)continue;
                V e=p-f.a;
                float inv=1.f/det,u=inv*dot(e,q);
                if(u<-.00001f||u>1.00001f)continue;
                V j=cross(e,f.e);
                float v=dot(r,j)*inv;
                if(v<-.00001f||u+v>1.00001f)continue;
                float t=dot(f.f,j)*inv;
                if(t>.0014f&&t<a.t)a={t,u,v,f.face};
            }
        }
        return a;
    }
    inline float reflected(V p,V r,const SunMap&key,float pixel,V&body)const{
        if(weight<=0||r.y<-.27f)return 0;
        V to=centre-p;
        float along=max(0.f,dot(to,r)),rr=len2(to);
        if(rr>122.f||rr-along*along>30.82f)return 0;
        auto ray=cast(p,r);
        if(ray.face<0)return 0;
        V h=p+r*ray.t;
        if(h.y<-.34f)return 0;
        auto &t=mesh->faces[ray.face];
        V n=un(t.a.n*(1-ray.u-ray.v)+t.b.n*ray.u+t.c.n*ray.v);
        if(dot(n,r)>0)n=-n;
        Texel sample{h,n,-r,t.m.c,
            t.a.u*(1-ray.u-ray.v)+t.b.u*ray.u+t.c.u*ray.v,
            t.a.v*(1-ray.u-ray.v)+t.b.v*ray.u+t.c.v*ray.v,
            pixel*1.37f+.024f*ray.t,mesh->s,t.m};
        if(t.m.paint)t.m.paint(sample);
        float beam=sat(.112f+.887f*dot(sample.n,sunlight));
        float cover=beam>.002f?key.cast(h+n*.003f,n,true)*surfShade(h,mesh->s):0;
        float base=ss(.014f,.442f,h.y-p.y);
        float sky=sat(.436f+.564f*n.y);
        V bounce=mix(V(.193f,.143f,.098f),V(.174f,.285f,.414f),sky)*(.163f+.82f*base);
        V support=bounce+V(1.479f,1.228f,.916f)*beam*cover;
        body=sample.c*support+sample.m.e*(.147f+.618f*base)+V(.0065f,.0123f,.0174f)*base;
        return weight*ss(10.2f,6.91f,ray.t)*ss(10.96f,7.66f,sqrtf(rr));
    }
};
inline Silver moving;
}
