#include "block.h"
#include "hermit.h"
#include "spiralBody.h"
#include "spiralBlue.h"
#include <algorithm>
#include <set>
#include <cstdlib>
using namespace queuework;
// The closest approach of the blue cap and the deliberately hollow
// prize is measured separately against the internal nacre in blockBore.
static const vector<V>& dense(int id){
    static vector<V> v[6];if(!v[id].empty())return v[id];
    if(id){
        const auto& mesh=shellwork::surface(id,4);
        for(const auto& row:mesh.local)for(auto p:row)v[id].push_back(p.p);
    }else{
        Stage g(Camera(448,192,{0,.6f,-2},{0,0,0},1.1f));
        ShellPose s;s.id=0;s.D=s.scale=1;
        shellwork::cap(g,shellwork::Mount(s),3,0);
        for(const auto& t:g.faces)if(t.m.k==PLASTIC){
            v[id].push_back(s.to(t.a.p));v[id].push_back(s.to(t.b.p));v[id].push_back(s.to(t.c.p));
        }
    }
    return v[id];
}
// First find a candidate separating plane on the coarse support mesh.
// Then evaluate that plane against the complete detailed surface.

static const vector<V>& samples(int id){
    static vector<V> s[6];if(!s[id].empty())return s[id];
    vector<V> verts;
    if(!id){
        for(int i=0;i<42;i++){
            float co=cosf(i*TAU/42),si=sinf(i*TAU/42);
            verts.push_back({.503f*co,.503f*si,-.006f});
            verts.push_back({.471f*co,.471f*si,-.394f});
        }
    }else verts=shellwork::footprint(id);
    std::set<int> indices;
    for(int i=0;i<240;i++){
        float y=(i+.5f)/120-1,r=sqrtf(1-y*y),a=2.399963f*i;
        V n(r*cosf(a),y,r*sinf(a));float best=-100;int k=0;
        for(int j=0;j<verts.size();j++)if(float v=dot(n,verts[j]);v>best){best=v;k=j;}
        indices.insert(k);
    }
    for(int i:indices)s[id].push_back(verts[i]);
    return s[id];
}
struct Hull{
    V c;
    vector<V> p;
    const ShellPose& sh;
    Hull(const ShellPose&s):c(shellCenter(s)),sh(s){
        for(V a:samples(s.id))p.push_back(s.at(a*s.D));
    }
    float full(V n)const{
        V d(dot(n,sh.r()),dot(n,sh.u()),dot(n,sh.f()));float mx=-1.e5f;
        for(V v:dense(sh.id))mx=max(mx,dot(v,d));
        return dot(n,sh.p)+sh.D*mx;
    }
    float support(V n)const{
        float mx=-1.e5f;for(V v:p)mx=max(mx,dot(v,n));return mx;
    }
};
float space(const Hull&a,const Hull&b){
    V u=un(b.c-a.c),r=ortho(u),s=cross(u,r);
    auto gap=[&](V n){return -a.support(n)-b.support(-n);};
    V dir=u;float score=gap(dir);
    for(float rad:{.57f,.31f,.18f,.095f,.045f,.023f}){
        V d=dir;for(int i=0;i<8;i++){
            float angle=i*TAU/8;
            V n=un(d+(r*cosf(angle)+s*sinf(angle))*rad);
            if(float k=gap(n);k>score){dir=n;score=k;}
        }
    }
    if(score>.46f)return score;
    auto exact=[&](V n){return -a.full(n)-b.full(-n);};
    score=exact(dir);
    if(score<.095f)for(float rad:{.092f,.048f,.025f,.013f,.007f}){
        V d=dir;for(int i=0;i<8;i++){
            float angle=i*TAU/8;
            V n=un(d+(r*cosf(angle)+s*sinf(angle))*rad);
            if(float k=exact(n);k>score){dir=n;score=k;}
        }
    }
    return score;
}
struct Extreme{
    float mx=-1.e4f,t=0,wt=0;
    void put(float v,float s,float w){if(v>mx){mx=v;t=s;wt=w;}}
};
int main(int argc,char**argv){
    float a=argc>1?atof(argv[1]):0,b=argc>2?atof(argv[2]):88;
    Extreme collision[6][6],big[5],small[5],hb[5],hs[5],xb[5],xs[5],vel[5],av[5],svel[6],srot[6],phases[5];
    bool verbose=getenv("VERBOSE");
    Blocking previous;
    for(int k=int(a*24);k<int(b*24);k++){
        float t=k/24.f;auto all=block(t);
        for(auto&cr:all.crabs)if(cr.visible){
            int i=cr.id;
            if(k>int(a*24)&&previous.crabs[i].visible){
                auto&before=previous.crabs[i];
                vel[i].put(len(cr.p-before.p)*24/cr.D,t,cr.walk);
                phases[i].put((cr.phase-before.phase)*24,t,cr.walk);
                av[i].put(abs(yawDelta(cr.yaw,before.yaw))*24,t,cr.walk);
            }
            if(cr.bigWeight>.001f||cr.smallWeight>.001f){
                Stage g(Camera(320,144,{0,1,-4},{0,1,0},3),t);coenobita::Animal q(g,cr);
                V A=q.to(cr.tipBig),B=q.to(cr.tipSmall);
                float d0=len(A-q.face(.091,-.043,-.024)),d1=len(B-q.face(-.091,-.043,-.024));
                if(verbose&&k%3==0)printf("t %6.3f C%d B %4.2f {%5.2f %5.2f %5.2f} d %.3f    S %4.2f {%5.2f %5.2f %5.2f} d %.3f  yaw %.2f\n",t,i,cr.bigWeight,A.x,A.y,A.z,d0,cr.smallWeight,B.x,B.y,B.z,d1,cr.yaw);
                if(cr.bigWeight>.40f){big[i].put(d0,t,cr.bigWeight);hb[i].put(-A.z,t,cr.bigWeight);xb[i].put(-A.x,t,cr.bigWeight);}
                if(cr.smallWeight>.40f){small[i].put(d1,t,cr.smallWeight);hs[i].put(-B.z,t,cr.smallWeight);xs[i].put(B.x,t,cr.smallWeight);}
            }
        }
        for(auto&s:all.shells)if(s.visible){
            int i=s.id;V p=shellCenter(s);
            if(k>int(a*24)&&previous.shells[i].visible){
                auto&u=previous.shells[i];
                svel[i].put(len(p-shellCenter(u))*24/s.D,t,s.owner);
                srot[i].put(max({abs(yawDelta(s.yaw,u.yaw)),abs(s.pitch-u.pitch),abs(s.roll-u.roll)})*24,t,s.owner);
            }
            for(int j=0;j<i;j++){
                auto&u=all.shells[j];if(!u.visible||i==5&&j==0&&t>22&&t<27)continue;
                if(len2(p-shellCenter(u))>sq((u.D+s.D)*.659f))continue;
                auto d=space(Hull(u),Hull(s));
                collision[i][j].put(-d,t,0);
                if(verbose&&d<.05f&&k%3==0)printf("  collision %d,%d t%.3f d%.3f\n",j,i,t,d);
            }
        }
        previous=all;
    }
    for(int i=0;i<6;i++)for(int j=0;j<i;j++){
        auto&e=collision[i][j];if(e.mx>-.77f)printf("shell %d,%d closest clearance % .3f cm at %.3f\n",j,i,-e.mx,e.t);
    }
    for(int i=0;i<5;i++){
        printf("char%d shoulder radius B %.3f@%.3f S %.3f@%.3f   min forward B %.3f@%.3f S %.3f@%.3f    B min x %.3f S max x %.3f\n",i,big[i].mx,big[i].t,small[i].mx,small[i].t,-hb[i].mx,hb[i].t,-hs[i].mx,hs[i].t,-xb[i].mx,xs[i].mx);
        printf("char%d fastest %.2fD/s@%.3f  yaw%.2f@%.3f  phase%.2f@%.3f\n",i,vel[i].mx,vel[i].t,av[i].mx,av[i].t,phases[i].mx,phases[i].t);
    }
    for(int i=0;i<6;i++)printf("shell%d fastest %.2fD/s at %.3f    angular %.2f at %.3f\n",i,svel[i].mx,svel[i].t,srot[i].mx,srot[i].t);
}
