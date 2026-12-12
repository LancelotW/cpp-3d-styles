#pragma once
#include "union.hpp"
namespace pond {
struct Section { V a; float r, b; };
inline Section operator+(const Section& a,const Section& b) { return {a.a+b.a,a.r+b.r,a.b+b.b}; }
inline Section operator-(const Section& a,const Section& b) { return {a.a-b.a,a.r-b.r,a.b-b.b}; }
inline Section operator*(const Section& a,float n) { return {a.a*n,a.r*n,a.b*n}; }
template<typename P> inline P cardinal(P a,P b,P c,P d,float t) {
    P v=(c-a)*.5f,w=(d-b)*.5f;
    return b+(v+((c-b)*3.f-v*2.f-w+((b-c)*2.f+v+w)*t)*t)*t;
}
template<typename P> inline P sample(const P* pts,int n,float t) {
    t=std::clamp(t,0.f,float(n-1));
    int i=std::min(n-2,int(t)); return cardinal(pts[std::max(0,i-1)],pts[i],pts[i+1],pts[std::min(n-1,i+2)],t-i);
}
struct Sculpt {
    Scene& s;
    const Life& a;
    int id,lod;
    std::vector<Vertex> grid;
    // 0 standard, 1 rest positions, 2 earlier shutter, 3 exposure.
    int tracing=0;
    Creases folds;
    int q(int near,int mid,int far)const{return lod>=2?near:lod?mid:far;}
    Mat material(int region,float boost=1.f)const{return hide(id,region,boost);}
    template<typename P> void mesh(int nu,int nv,bool loopU,bool loopV,Mat m,P pos){
        int uN=nu+1- int(loopU),vN=nv+1-int(loopV);
        auto point=[&](V p) {
            V world=a.world(p);
            if(m.tag%TAG==Arm||m.tag%TAG==Leg||m.tag%TAG==Toe) {
                float floorHeight=a.floorAt(world)-.00049f*a.size,tissue=.00130f*a.size;
                if(world.y<floorHeight+tissue)
                    world.y=floorHeight+tissue*std::exp((world.y-floorHeight-tissue)/tissue);
            }
            return world;
        };
        if(tracing==1||tracing==2){
            std::vector<V>& records=tracing==1?skinBinding.neutral:skinBinding.previous;
            for(int v=0;v<vN;v++)for(int u=0;u<uN;u++){
                V p=pos(float(u)/nu,float(v)/nv);
                records.push_back(tracing==1?p:point(p));
            }
            return;
        }
        grid.resize(uN*vN);
        auto at=[&](int u,int v)->Vertex&{return grid[v*uN+u];};
        for(int v=0;v<vN;v++)for(int u=0;u<uN;u++) at(u,v).p=point(pos(float(u)/nu,float(v)/nv));
        int origin=0;
        if(tracing==3){
            origin=(int)skinBinding.current.size();
            for(auto& h:grid)skinBinding.current.push_back(h.p);
        }
        for(int v=0;v<vN;v++)for(int u=0;u<uN;u++){
            int u0=u?u-1:loopU?uN-1:0,u1=u+1==uN?loopU?0:u:u+1;
            int v0=v?v-1:loopV?vN-1:0,v1=v+1==vN?loopV?0:v:v+1;
            V du=at(u1,v).p-at(u0,v).p,dv=at(u,v1).p-at(u,v0).p;
            at(u,v).n=norm(cross(du,dv));
        }
        if(tracing==3){
            int area=m.tag%TAG;
            skinBinding.seam.resize(skinBinding.current.size());
            if(area==Hide)folds.torso(a.p+V(0,.028f,0),grid);
            else if(area==Arm||area==Leg||area==Brow||area==Gland){
                int index=origin;
                for(auto& e:grid)skinBinding.seam[index++]=folds.lay(e,area);
            }
        }
        for(int v=0;v<nv;v++)for(int u=0;u<nu;u++){
            int u1=(u+1==uN?0:u+1),v1=(v+1==vN?0:v+1);
            Vertex &aa=at(u,v),&b=at(u1,v),&c=at(u1,v1),&d=at(u,v1);
            if(tracing==3) {
                Mat paint=m;
                int A=origin+v*uN+u,B=origin+v*uN+u1,C=origin+v1*uN+u1,D=origin+v1*uN+u;
                paint.tag=(Registration::PartOffset+int(skinBinding.triangles.size()))*TAG+(m.tag%TAG);
                skinBinding.triangles.push_back({A,B,C});skinBinding.triangles.push_back({A,C,D});
                s.tri(aa.p,b.p,c.p,aa.n,b.n,c.n,paint);paint.tag+=TAG;
                s.tri(aa.p,c.p,d.p,aa.n,c.n,d.n,paint);
            } else s.quad(aa.p,b.p,c.p,d.p,aa.n,b.n,c.n,d.n,m);
        }
    }
    void bean(V c,V x,V y,V z,Mat m,int n,float wrinkle=0) {
        mesh(n,std::max(3,n/2),true,false,m,[&](float u,float v){
            float t=u*TAU,phi=PI*(v-.5f)*.99992f;
            V h=(x*cosf(t)+z*sinf(t))*cosf(phi)+y*sinf(phi);
            V p=c+h;return wrinkle>0?p+norm(h)*(wrinkle*wart(p)):p;
        });
    }
    void seed(V c,V r,Mat m,int n,float wrinkle=0){bean(c,V(r.x,0,0),V(0,r.y,0),V(0,0,r.z),m,n,wrinkle);}
    void rod(V p,V q,float r,Mat m,int n=6){s.line(a.world(p),a.world(q),r*.001f*a.size,m,n);}
    // Parallel transport keeps the skin continuous round a bent elbow. The
    // second section radius is the breadth along the initial transverse axis.
    void sweep(const Section* path,int count,int around,int detail,V axis,Mat m,float wrinkle=0){
        int length=(count-1)*detail;
        std::vector<Section> row(length+1);
        std::vector<V> east(length+1),north(length+1);
        for(int i=0;i<=length;i++)row[i]=sample(path,count,float(i)/detail);
        for(int i=0;i<=length;i++){
            V dir=norm(row[std::min(length,i+1)].a-row[std::max(0,i-1)].a);
            V e=axis-dir*dot(axis,dir);
            if(dot(e,e)<.00001f)e=cross(dir,V(.43f,.1f,.77f));
            axis=norm(e);east[i]=axis;north[i]=cross(dir,axis);
        }
        mesh(around,length,true,false,m,[&](float u,float v){
            int i=std::min(length,int(v*length+.5f)); auto& h=row[i];
            V off=east[i]*(std::max(.025f,h.b)*cosf(TAU*u))+north[i]*(std::max(.025f,h.r)*sinf(TAU*u));
            V p=h.a+off;return wrinkle>0?p+norm(off)*(wrinkle*wart(p)):p;
        });
    }
    void sweep(std::initializer_list<Section> h,int around,int detail,V axis,Mat m,float wrinkle=0){
        sweep(h.begin(),int(h.size()),around,detail,axis,m,wrinkle);
    }
};
}
