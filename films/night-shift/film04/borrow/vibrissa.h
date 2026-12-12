#pragma once
#include "dance.h"
namespace tenants {
// The flagella are articulated at forty or fewer rings. At contact the
// distal part curls along the calcite. The scape and its socket are rigid.
// Construct the same surface that this lens sees only once per shell.
struct TouchSkin {
    struct Triangle {
        V a,b,c;
        static V edge(V p,V a,V b){
            V d=b-a;return a+d*sat(dot(p-a,d)/max(1.e-14f,len2(d)));
        }
        V closest(V p)const{
            V u=b-a,v=c-a,w=p-a;
            float aa=len2(u),ab=dot(u,v),bb=len2(v);
            float aw=dot(u,w),bw=dot(v,w);
            float den=aa*bb-ab*ab,x=aw*bb-bw*ab,y=bw*aa-aw*ab;
            if(den>1.e-16f&&x>=0&&y>=0&&x+y<=den)
                return a+(u*x+v*y)/den;
            V l=edge(p,a,b),m=edge(p,b,c),r=edge(p,c,a);
            if(len2(l-p)>len2(m-p))l=m;
            return len2(l-p)>len2(r-p)?r:l;
        }
    };
    static constexpr float density=31.37f;
    V origin;
    int nx=0,ny=0,nz=0;
    vector<Triangle> skin;
    vector<int> start,items;
    int ix(float x)const{return int(floorf((x-origin.x)*density));}
    int iy(float y)const{return int(floorf((y-origin.y)*density));}
    int iz(float z)const{return int(floorf((z-origin.z)*density));}
    template<class Visit>void tiles(V a,V b,Visit visit)const{
        int l=max(0,ix(a.x)),r=min(nx-1,ix(b.x));
        int d=max(0,iy(a.y)),u=min(ny-1,iy(b.y));
        int f=max(0,iz(a.z)),h=min(nz-1,iz(b.z));
        for(int k=f;k<=h;++k)for(int j=d;j<=u;++j){
            int offset=(k*ny+j)*nx;
            for(int i=l;i<=r;++i)visit(offset+i);
        }
    }
    static V lower(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
    static V upper(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
    void build(int id,int level){
        Stage stage(Camera(224,96,{0,.6f,-2},{0,0,0},1.1f));
        ShellPose pose;pose.id=id;pose.D=pose.scale=1;
        shellwork::Mount mount(pose);
        if(id)shellwork::gastropod(stage,mount,id,level,M(1,SHELL),M(1,NACRE));
        else shellwork::cap(stage,mount,level,0.f);
        skin.reserve(stage.faces.size());
        V last=-100.f;origin=100.f;
        for(const auto&face:stage.faces){
            Triangle f{pose.to(face.a.p),pose.to(face.b.p),pose.to(face.c.p)};
            for(V p:{f.a,f.b,f.c}){origin=lower(origin,p);last=upper(last,p);}
            skin.push_back(f);
        }
        nx=ix(last.x)+1;ny=iy(last.y)+1;nz=iz(last.z)+1;
        int count=nx*ny*nz;
        start.resize(count+1);
        for(auto& f:skin)tiles(lower(lower(f.a,f.b),f.c),upper(upper(f.a,f.b),f.c),
                             [&](int k){++start[k+1];});
        for(int i=1;i<=count;++i)start[i]+=start[i-1];
        items.resize(start[count]);auto cursor=start;
        for(int i=0;i<int(skin.size());++i){
            auto& f=skin[i];
            tiles(lower(lower(f.a,f.b),f.c),upper(upper(f.a,f.b),f.c),
                            [&](int k){items[cursor[k]++]=i;});
        }
    }
    // A closest point on a triangle defines a supporting plane. Keep
    // both ends, including the width of the annulus, on the near side
    // of every plane inside this stroke. The whole span then clears the
    // ridge even when the two endpoints lie on opposite sides of it.
    V stroke(V a,V d,float width)const{
        float l=len(d);if(l<1e-7f)return a;
        float margin=width+l+.000009f;
        struct Plane {V n;float slack;};
        Plane barrier[192];int count=0;
        tiles(a-V(margin),a+V(margin),[&](int k){
            for(int i=start[k];i<start[k+1];++i){
                auto& f=skin[items[i]];
                V normal=a-f.closest(a);
                float r2=len2(normal);
                if(r2>=margin*margin||r2<1.e-18f)continue;
                float gap=sqrtf(r2);
                normal=normal/gap;
                float slack=max(.0f,gap-width);
                bool same=false;
                for(int j=count-1;j>=max(0,count-12);--j){
                    auto&p=barrier[j];
                    if(dot(normal,p.n)>.999993f){
                        p.slack=min(p.slack,slack);
                        same=true;break;
                    }
                }
                if(!same&&count<192)barrier[count++]={normal,slack};
            }
        });
        if(!count)return a+d;
        for(int pass=0;pass<6;pass++){
            int hit=-1;float worst=.00000038f;
            for(int i=0;i<count;i++){
                float pressure=-barrier[i].slack-dot(barrier[i].n,d);
                if(pressure>worst){worst=pressure;hit=i;}
            }
            if(hit<0)return a+d;
            V n=barrier[hit].n;
            float climb=-barrier[hit].slack;
            V tangent=d-n*dot(n,d);
            float room=sqrtf(max(.0f,l*l-climb*climb));
            // Shorten only if pushed directly head-on. An oblique touch
            // steers the remaining section along the lip and then off it.
            float gain=pass>0?1.f:min(2.24f,room/max(1.e-7f,len(tangent)));
            d=tangent*gain+n*climb;
        }
        float yield=1.f;
        for(int i=0;i<count;i++){
            float approach=-dot(barrier[i].n,d);
            if(approach>barrier[i].slack)yield=min(yield,barrier[i].slack/approach);
        }
        return a+d*yield;
    }
};
inline const TouchSkin& obstacle(Stage&g,const ShellPose&s){
    static TouchSkin cache[6][5];
    int level=shellwork::resolution(g,s,s.D*g.cam.F/max(.02f,dot(shellCenter(s)-g.cam.p,g.cam.f)));
    auto& skin=cache[s.id][level];
    if(skin.skin.empty())skin.build(s.id,level);
    return skin;
}

struct Annulus {
    size_t first,last;
    V a,b;
    bool wire;
    float r;
};
inline int records(const Stage&g,size_t begin,int code,Annulus chain[]){
    int n=0;
    for(size_t i=begin;i<g.faces.size()&&n<39;){
        auto& f=g.faces[i];
        if(f.m.seed!=code+n+1||(f.m.k!=HAIR&&f.m.k!=CHITIN)){++i;continue;}
        size_t j=i+1;
        while(j<g.faces.size()&&g.faces[j].m.seed==f.m.seed&&g.faces[j].m.k==f.m.k)++j;
        bool wire=f.m.k==HAIR;
        V a=0,b=0;
        if(wire&&j==i+2){
            a=(f.a.p+g.faces[i+1].c.p)*.5f;
            b=(f.b.p+f.c.p)*.5f;
        }else if(!wire&&((j-i)&1)==0){
            // A coloured annulus consists of n quads around a common axis.
            for(size_t k=i;k<j;k+=2){a+=g.faces[k].a.p;b+=g.faces[k].c.p;}
            float gain=2.f/(j-i);a=a*gain;b=b*gain;
        }else{i=j;continue;}
        chain[n++]={i,j,a,b,wire,len(a-f.a.p)};
        i=j;
    }
    return n;
}
inline void feel(Stage&g,const CrabPose&c,int code,size_t first){
    Annulus part[40];int n=records(g,first,code,part);
    if(!n)return;
    V world[40];world[0]=part[0].a;
    for(int k=0;k<n;k++)world[k+1]=part[k].b;
    auto b=block(g.s);
    bool bent=false;
    for(auto&s:b.shells){
        if(!s.visible||s.id==c.home)continue;
        V mid=shellCenter(s);
        if(len2(mid-world[0])>sq(s.D*.789f+c.D*.573f))continue;
        bool close=false;
        for(int k=1;k<=n;++k)if(len2(mid-world[k])<sq(s.D*.704f)){close=true;break;}
        if(!close)continue;
        auto&skin=obstacle(g,s);
        V x=s.r()/s.D,y=s.u()/s.D,z=s.f()/s.D;
        auto local=[&](V p){p-=s.p;return V(dot(p,x),dot(p,y),dot(p,z));};
        V tip[40],relaxed[40];
        for(int k=0;k<=n;k++)tip[k]=local(world[k]);
        bool hit=false;
        for(int pass=0;pass<2;pass++){
            relaxed[0]=tip[0];
            float thickness=(pass==0?.00129f:.00080f)*c.D/s.D;
            for(int k=0;k<n;k++){
                float r=part[k].r/s.D+thickness;
                V a=relaxed[k],d=tip[k+1]-tip[k];
                V end=skin.stroke(a,d,r);
                if(len2((a+d)-end)>1.e-13f)hit=true;
                relaxed[k+1]=end;
            }
            if(!hit)break;
            if(!pass){
                // A load on one ring also bows the neighbouring rings.
                for(int k=1;k<n;k++)tip[k]=mix(relaxed[k],(relaxed[k-1]+relaxed[k+1])*.5f,.643f);
                tip[n]=relaxed[n];
            }
        }
        if(!hit)continue;
        bent=true;
        for(int k=1;k<=n;k++)world[k]=s.at(relaxed[k]*s.D);
    }
    if(!bent)return;
    for(int k=0;k<n;k++){
        auto& q=part[k];
        V d=un(q.b-q.a),e=un(world[k+1]-world[k]),v=cross(d,e);
        float denom=1.f/max(.1f,1.f+dot(d,e));
        auto turn=[&](V p){return p+cross(v,p)+cross(v,cross(v,p))*denom;};
        auto shift=[&](PN& p){
            bool distal=q.wire?p.u>0:p.v>0;
            p.p=world[k+int(distal)]+turn(p.p-(distal?q.b:q.a));
            p.n=turn(p.n);
        };
        for(size_t i=q.first;i<q.last;i++){
            auto& f=g.faces[i];shift(f.a);shift(f.b);shift(f.c);
        }
    }
}
}
