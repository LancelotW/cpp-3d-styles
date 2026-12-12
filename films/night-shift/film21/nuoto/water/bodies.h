#pragma once
#include "sun.h"
namespace water::pool {
// A refracted ray at the waterline can turn through nearly fifty degrees.
// It will often see the underside of a sleeve, an immersed chin or the
// inside of an arm that the camera cannot see directly. Keep a compact
// hierarchy of just the moving cast and trace that ray in metres.
struct Bodies {
    bool ready=false;
#if defined(USE_WATER)
    struct Box {
        V lo{1.e7f,1.e7f,1.e7f},hi{-1.e7f,-1.e7f,-1.e7f};
        static inline V minimum(V a,V b){
            return {std::min(a.x,b.x),std::min(a.y,b.y),std::min(a.z,b.z)};
        }
        static inline V maximum(V a,V b){
            return {std::max(a.x,b.x),std::max(a.y,b.y),std::max(a.z,b.z)};
        }
        inline void add(V p){lo=minimum(lo,p);hi=maximum(hi,p);}
        inline void add(const Box& q){lo=minimum(lo,q.lo);hi=maximum(hi,q.hi);}
        inline float area()const{
            V s=hi-lo;
            return s.x*(s.y+s.z)+s.y*s.z;
        }
        inline float entry(V p,V reciprocal,float stop)const{
            V a=(lo-p)*reciprocal,b=(hi-p)*reciprocal;
            V m=minimum(a,b),n=maximum(a,b);
            float t=std::max(std::max(m.x,m.y),std::max(0.f,m.z));
            float u=std::min(std::min(n.x,n.y),std::min(stop,n.z));
            return u>=t?t:1.e8f;
        }
    };
    struct Node {
        Box box;
        int start=0,n=0;
    };
    struct Item {
        Box box;
        int id;
    };
    struct Hit {
        float distance;
        int face=-1;
    };
    std::vector<Item> tiles;
    std::vector<Node> nodes;
    inline static float axis(V a,int j){return j==0?a.x:j==1?a.y:a.z;}
    inline static float middle(const Box& box,int j){
        return axis(box.lo,j)+axis(box.hi,j);
    }
    void build(int id,int first,int n,int depth){
        constexpr int bins=8;
        Box bounds;
        for(int i=first;i<first+n;i++)bounds.add(tiles[i].box);
        nodes[id]={bounds,first,n};
        if(n<=6||depth>48)return;
        V span=bounds.hi-bounds.lo;
        int j=span.x>span.y?(span.x>span.z?0:2):(span.y>span.z?1:2);
        float size=axis(span,j);
        if(size<.000002f)return;
        float base=2.f*axis(bounds.lo,j),factor=(.5f*bins)/size;
        Box group[bins];
        int count[bins]{};
        for(int i=first;i<first+n;i++){
            auto& a=tiles[i];
            int k=std::clamp(int((middle(a.box,j)-base)*factor),0,bins-1);
            group[k].add(a.box);count[k]++;
        }
        float cost[bins-1];
        Box right,left;
        int nr=0,nl=0;
        for(int k=bins-1;k>=1;k--){
            right.add(group[k]);nr+=count[k];
            cost[k-1]=nr?right.area()*nr:1.e17f;
        }
        float cheap=bounds.area()*n;
        int pivot=0;
        for(int k=0;k<bins-1;k++){
            left.add(group[k]);nl+=count[k];
            if(!nl)continue;
            float price=left.area()*nl+cost[k];
            if(price<cheap){cheap=price;pivot=k+1;}
        }
        if(!pivot&&n<31)return;
        float cut=base+(pivot?pivot:bins/2)/factor;
        auto start=tiles.begin()+first;
        int m=int(std::partition(start,start+n,[&](const Item& a){return middle(a.box,j)<cut;})-start);
        if(m<=0||m>=n)m=n/2;
        int next=int(nodes.size());
        nodes[id].n=0;nodes[id].start=next;
        nodes.resize(next+2);
        build(next,first,m,depth+1);build(next+1,first+m,n-m,depth+1);
    }
    void read(const Cue& c,float age){
        ready=false;tiles.clear();nodes.clear();
        bool solo=c.shot==SWAN||c.shot==PIKE;
        if((c.shot==TWO||solo)&&age<-.006f)return;
        if(c.shot!=AIR&&c.shot!=TWO&&c.shot!=DEEP&&c.shot!=FOAM&&!solo)return;
        float high=c.shot==AIR?.85f:c.shot==TWO?.391f:.107f;
        for(int i=0;i<int(stage::mesh.size());i++){
            const auto& f=stage::mesh[i];
            if(f.layer!=stage::STAR&&f.layer!=stage::PLAYERS)continue;
            if(std::min({f.a.y,f.b.y,f.c.y})>high)continue;
            Box box;box.add(f.a);box.add(f.b);box.add(f.c);
            if(box.lo.z>2.62f||box.hi.z<-2.62f||box.hi.x<-10.f)continue;
            tiles.push_back({box,i});
        }
        if(tiles.empty())return;
        nodes.reserve(1+tiles.size()/2);nodes.resize(1);
        build(0,0,int(tiles.size()),0);
        ready=true;
    }
    inline static float reciprocal(float x){
        return copysignf(1.f/std::max(.00000001f,fabsf(x)),x);
    }
    inline Hit intersect(V p,V r,float limit)const{
        Hit best{limit};
        if(!ready)return best;
        V inv{reciprocal(r.x),reciprocal(r.y),reciprocal(r.z)};
        if(nodes[0].box.entry(p,inv,limit)>=limit)return best;
        struct Next{int i;float t;};
        Next stack[57];
        stack[0]={0,0.f};int n=1;
        while(n){
            auto choice=stack[--n];
            if(choice.t>=best.distance)continue;
            const auto& q=nodes[choice.i];
            if(!q.n){
                int first=q.start;
                float a=nodes[first].box.entry(p,inv,best.distance);
                float b=nodes[first+1].box.entry(p,inv,best.distance);
                int near=a<b?first:first+1;
                int far=a<b?first+1:first;
                if(std::max(a,b)<best.distance)stack[n++]={far,std::max(a,b)};
                if(std::min(a,b)<best.distance)stack[n++]={near,std::min(a,b)};
                continue;
            }
            for(int i=q.start;i<q.start+q.n;i++){
                int id=tiles[i].id;
                const auto&f=stage::mesh[id];
                V e1=f.b-f.a,e2=f.c-f.a;
                V h=cross(r,e2);
                float det=dot(e1,h);
                if(fabsf(det)<1.e-14f)continue;
                float inverse=1.f/det;
                V v=p-f.a;
                float u=dot(v,h)*inverse;
                if(u<-.000001f||u>1.000001f)continue;
                V d=cross(v,e1);
                float w=dot(r,d)*inverse;
                if(w<-.000001f||u+w>1.000001f)continue;
                float t=dot(e2,d)*inverse;
                if(t>.000031f&&t<best.distance)best={t,id};
            }
        }
        return best;
    }
    inline bool trace(V p,V r,float range,float& distance,V& normal,C& colour)const{
        auto best=intersect(p,r,distance);
        if(best.face<0)return false;
        const auto& f=stage::mesh[best.face];
        distance=best.distance;
        V at=p+r*distance;
        normal=stage::faceNormal(f,at,r);
        colour=stage::dress(f,at,r,normal,distance+range,.064f,true);
        return true;
    }
#else
    void read(const Cue&,float){}
    inline bool trace(V,V,float,float&,V&,C&)const{return false;}
#endif
};
} // namespace water::pool
