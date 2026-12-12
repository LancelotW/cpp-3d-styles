#pragma once
#include "stage.h"
#include "spiralPose.h"
namespace shellwork {
struct Mount {
    V p,x,y,z;float d;
    explicit Mount(const ShellPose& a):p(a.p),x(a.r()),y(a.u()),z(a.f()),d(a.D){}
    V spin(V q)const{return x*q.x+y*q.y+z*q.z;}
    V at(V q)const{return p+spin(q)*d;}
    PN world(const PN& a)const{return {at(a.p),spin(a.n),a.u,a.v};}
};
using Row=vector<PN>;
inline void connect(Stage& g,const Row& a,const Row& b,const M&m){
    int na=int(a.size())-1,nb=int(b.size())-1,i=0,j=0;
    while(i<na||j<nb){
        int A=(i+1)*nb,B=(j+1)*na;
        if(A<=B&&i<na){g.facet(a[i],b[j],a[i+1],m);++i;}
        if(B<=A&&j<nb){g.facet(a[i],b[j],b[j+1],m);++j;}
    }
}
inline float wall(int id,float v,float t){
    float w=ss(.05f,.95f,-cosf(v));
    return .0165f+.003f*w+(.022f+.015f*w+.003f*sinf(4*v+id))*expf(-5*t);
}
struct RowSpec{
    float t,lip;int n;
    float u()const{return lip<=0?t:-(lip*.094f+t);}
    V point(const Ring&ring,float v)const{
        float w=wall(ring.id,v,t);
        return ring.point(v,.5f*w*(1-cosf(PI*lip)),(.51f*w+.003f)*sinf(PI*lip));
    }
};
struct Surface {
    vector<Row> local;
    vector<float> zone;
    explicit Surface(int id,int level){
        vector<RowSpec> spec;
        static const int facets[]={24,40,64,92,124};
        const int n=facets[level];
        const int order[]={5,7,11,15,19};
        const int prog=order[level];
        vector<RowSpec> outer;
        // Dense at the flared peristome, reducing as each successive turn shrinks.
        for(int turn=0;turn<7;++turn){
            int steps=max(18,int((turn==0?10.f:turn==1?6.8f:turn==2?4.6f:turn==3?3.1f:1.8f)*prog));
            int nv=max(12,turn==0?n:turn==1?3*n/4:turn==2?n/2:turn==3?n/3:n/5);
            for(int j=0;j<steps;++j){
                float r=j/float(steps);
                if(!turn)r=r*(.54f+.46f*r);
                outer.push_back({TAU*(turn+r),0,nv});
            }
        }
        std::reverse(outer.begin(),outer.end());
        spec=std::move(outer);
        int roundN=level>2?10:level>0?6:4;
        for(int j=1;j<=roundN;++j)spec.push_back({0,j/float(roundN),n});
        int throat=prog*5;
        for(int j=1;j<=throat;++j){
            float q=j/float(throat);
            spec.push_back({4.65f*q*(.325f+.675f*q),1,q<.47f?n:q<.8f?3*n/4:n/2});
        }
        local.reserve(spec.size());
        for(auto r:spec){
            const int K=r.n;
            Row row(K+1);
            const Ring ring(id,r.t);
            for(int j=0;j<K;++j){
                float v=TAU*j/float(K);
                row[j]={r.point(ring,v),0,r.u(),v};
            }
            row[K]=row[0];row[K].v=TAU;
            local.push_back(std::move(row));
            zone.push_back(r.u());
        }
        for(int i=0;i<int(local.size());++i){
            Row &r=local[i];int n=r.size()-1;
            auto fetch=[&](int h,int j){
                auto &q=local[h];int m=q.size()-1;
                if(m==n)return q[j].p;
                float d=m*j/float(n);int k=min(m-1,int(d));
                return mix(q[k].p,q[k+1].p,d-k);
            };
            for(int j=0;j<n;++j){
                V p=r[j].p;
                V Vt=r[(j+1)%n].p-r[(j+n-1)%n].p;
                V dt=0;
                if(i>0)dt+=un(p-fetch(i-1,j));
                if(i+1<int(local.size()))dt+=un(fetch(i+1,j)-p);
                r[j].n=un(cross(dt,Vt));
            }
            r[n].n=r[0].n;
        }
    }
};
inline const Surface& surface(int id,int level){
    static std::map<int,Surface> cached;
    return cached.try_emplace(id*8+level,id,level).first->second;
}
inline void gastropod(Stage&g,const Mount&mount,int id,int level,const M& outside,const M& inside){
    const Surface &mesh=surface(id,level);
    Row last,now;
    for(int i=0;i<int(mesh.local.size());++i){
        auto &src=mesh.local[i];
        now.resize(src.size());
        for(int k=0;k<int(src.size());++k)now[k]=mount.world(src[k]);
        if(i)connect(g,last,now,mesh.zone[i]<-.014f?inside:outside);
        else {
            // Worn tip of the protoconch, much smaller than the growing body whorl.
            V apex;int count=int(now.size())-1;
            for(int j=0;j<count;++j)apex+=now[j].p;
            apex=apex/float(count);
            M chalk(rgb(178,143,103),SHELL,id,.52f,.1f);
            for(int j=0;j<count;++j)g.tri(now[j].p,now[j+1].p,apex,chalk);
        }
        swap(now,last);
    }
    V ctr=0;int n=last.size()-1;for(int k=0;k<n;++k)ctr+=last[k].p;
    ctr=ctr/float(n);
    M depth(rgb(16,8,5),MATTE,id,.9f,0);
    for(int k=0;k<n;++k)g.tri(last[k].p,last[k+1].p,ctr,depth);
}
}
