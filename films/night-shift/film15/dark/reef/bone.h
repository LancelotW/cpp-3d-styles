#pragma once
#include "anchors.h"

namespace reef {
// Geometric surfaces and material roles. The low bits select an independent
// patch of the surface process. No two bones share the same borings.
enum Tissue:int {
    shaft=1, broken, joint, centrum, plate, jawplate, arch, palate, collar,
    sediment, rind, mat, paleTube, slime, operculum, mussel, snail, limpet,
    gillstem, plume, branchlet, sponge, pit, stain, bristle, fibre, lip, nacre
};
constexpr int stride=1<<17;
inline int code(Tissue t,int salt){return int(t)*stride+int(mixhash(U(salt))&U(stride-1));}
inline int kind(int id){return id/stride;}
inline int seedOf(int id){return id&(stride-1);}
inline V calcium(int id){
    float a=h(id,67);
    V ivory=mix(rgb(180,158,131),rgb(219,212,196),.143f+.841f*a);
    return ivory*(.883f+.159f*h(id,86));
}
inline Mat bone(int id,Tissue type=shaft,float brightness=1.f){
    return Mat(calcium(id)*brightness,.137f,code(type,id),.58f);
}
inline V axial(V d,V along){
    V q=d-along*dot(d,along);
    return len2(q)>1e-11f?un(q):ortho(along);
}
inline V revolve(V a,V b,float angle){return a*cosf(angle)+b*sinf(angle);}
inline bool near(const Scene&s,V p,float span,float margin=.42f){
    return s.visible(p,span+margin);
}
struct Ring{
    V p,l,n;
    float a,b;
    float rough=1;
};
struct Knot{
    V p;float a,b;
};
inline Knot interpolate(Knot a,Knot b,Knot c,Knot d,float t){
    float e=.5f*t*sq(1.f-t),f=.5f*t*t*(1.f-t);
    auto at=[&](auto x,auto y,auto z,auto k){return mix(y,z,sm(t))+(z-x)*e-(k-y)*f;};
    return {at(a.p,b.p,c.p,d.p),max(.00014f,at(a.a,b.a,c.a,d.a)),max(.00014f,at(a.b,b.b,c.b,d.b))};
}
inline void smoothPatch(Scene&s,dark::Vertex a,dark::Vertex b,dark::Vertex c,dark::Vertex d,Mat m){
    s.triangle(a,b,c,m);s.triangle(a,c,d,m);
}
// A loft of twisted elliptical sections. Ranks and angular samples are
// locked to a given shot, even as the eye drives into the arch. Normals
// are calculated on the final warped surface, including flared ends.
inline void loft(Scene&s,const vector<Ring>&rings,int sides,Mat m,int id,float eroded=.062f,
                 bool sealA=true,bool sealB=true,bool split=false){
    int n=int(rings.size());if(n<2||sides<3)return;
    struct Point{V p,n,uv;};
    vector<Point>grid(size_t(n)*sides);
    auto P=[&](int i,int j)->Point&{return grid[i*sides+(j+sides)%sides];};
    float phase=h(id,522)*TAU,phase2=h(id,914)*TAU,dist=0;
    for(int i=0;i<n;i++){
        const auto&R=rings[i];
        if(i)dist+=len(R.p-rings[i-1].p);
        float u=float(i)/(n-1);
        for(int j=0;j<sides;j++){
            float a=TAU*j/sides;
            float x=cosf(a),y=sinf(a);
            float damage=eroded*R.rough;
            float r=1.f+damage*(.711f*sinf(3.0f*a+phase+4.12f*u)+
                .433f*sinf(2.f*a+phase2-7.21f*u)+.274f*cosf(5*a-2.78f*u+phase)
                +.437f*(h(i,j,id)-.5f));
            float dx=x*R.a*r,dy=y*R.b*r;
            auto&q=P(i,j);
            q.p=R.p+R.l*dx+R.n*dy;
            if(split&&(i==0||i==n-1)){
                V end=un(R.p-rings[i?i-1:i+1].p);
                q.p+=end*(min(R.a,R.b)*(.74f*(h(id,j,310)-.5f)+.411f*sinf(4.0f*a+phase)));
            }
            q.uv={dist,dx,dy};
        }
    }
    for(int i=0;i<n;i++)for(int j=0;j<sides;j++){
        auto&q=P(i,j);
        V radial=q.p-rings[i].p;
        V tangent=P(i,j+1).p-P(i,j-1).p;
        V longAxis=P(min(n-1,i+1),j).p-P(max(0,i-1),j).p;
        V normal=un(cross(tangent,longAxis));
        if(len2(normal)<.8f)normal=un(radial);
        q.n=dot(normal,radial)<0?-normal:normal;
    }
    auto get=[&](int i,int j){auto q=P(i,j);return dark::Vertex{q.p,q.n,q.uv};};
    for(int i=0;i<n-1;i++)for(int j=0;j<sides;j++){
        smoothPatch(s,get(i,j),get(i,j+1),get(i+1,j+1),get(i+1,j),m);
    }
    for(int i:{0,n-1}){
        if((i&&!sealB)||(!i&&!sealA))continue;
        auto&R=rings[i];
        V dir=un(R.p-rings[i?i-1:i+1].p);
        V N=un(cross(R.l,R.n));if(dot(N,dir)<0)N=-N;
        float radius=min(R.a,R.b);
        V centre=R.p+N*(radius*(split?-.303f:.028f));
        Mat cap=m;
        if(kind(m.tag)<=collar){
            cap.tag=code(split?broken:joint,id+120832);
            cap.base*=split?.744f:.901f;
        }
        for(int j=0;j<sides;j++){
            V a=P(i,j).p,b=P(i,j+1).p;
            if(split){
                V ae=mix(centre,a,.799f+.085f*h(j,id,741))+N*(.153f*radius);
                V be=mix(centre,b,.799f+.085f*h((j+1)%sides,id,741))+N*(.153f*radius);
                s.quad(a,b,be,ae,N,N,N,N,m);
                s.tri(ae,be,centre,N,N,N,cap);
            }else s.tri(a,b,centre,N,N,N,cap);
        }
    }
}
inline void loftCurve(Scene&s,V normal,const vector<Knot>&input,int sections,int sides,
                      Mat m,int id,float rub=.067f,bool split=false){
    const int k=int(input.size());
    vector<Knot>path;path.reserve((k-1)*sections+1);
    for(int j=0;j+1<k;j++)for(int i=0;i<sections;i++)
        path.push_back(interpolate(input[max(0,j-1)],input[j],input[j+1],input[min(k-1,j+2)],i/float(sections)));
    path.push_back(input.back());int n=int(path.size());
    vector<Ring>mesh;mesh.reserve(n);
    V l=normal;
    for(int i=0;i<n;i++){
        V along=un(path[min(n-1,i+1)].p-path[max(0,i-1)].p);
        l=axial(l,along);V v=un(cross(along,l));
        mesh.push_back({path[i].p,l,v,path[i].a,path[i].b});
    }
    loft(s,mesh,sides,m,id,rub,true,true,split);
}
inline void heft(Scene&s,V centre,V a,V b,V c,Mat m,int id,int sides=10,int steps=7,float aspect=.80f){
    vector<Ring>mesh;mesh.reserve(steps+1);V A=un(a),B=un(b);
    for(int j=0;j<=steps;j++){
        float angle=mix(-1.477f,1.477f,float(j)/steps);
        float t=sinf(angle),r=powf(max(.01f,cosf(angle)),aspect);
        V p=centre+c*copysignf(powf(abs(t),aspect),t);
        mesh.push_back({p,A,B,r*len(a),r*len(b)});
    }
    loft(s,mesh,sides,m,id,.076f);
}
// Slight asymmetry of the condyles survives even in the tiny phalanges.
inline void limb(Scene&s,V a,V b,V crosswise,float radius,float thick,int id,int sides=10,
                 float swell=1.f,Tissue role=shaft,float brow=1.f){
    V t=un(b-a),u=axial(crosswise,t),v=un(cross(t,u));
    float tilt=(h(id,425)-.5f)*.32f;
    float lenA=len(b-a);
    vector<Ring>mesh;
    int n=sides>=14?16:sides>=9?12:8;
    for(int i=0;i<=n;i++){
        float f=.5f-.5f*cosf(PI*i/n);
        float e=ss(.022f,.152f,f)*ss(.984f,.789f,f);
        float w=1-.23f*e*swell+.123f*gaussian((f-.105f)*8.16f)+.103f*gaussian((f-.892f)*6.2f);
        float flare=1+.088f*cosf(4.47f*f+1.27f*id)+.178f*gaussian((f-.529f)*2.79f)*(1-swell);
        float tip=mix(.661f,1.f,ss(0,.073f,min(f,1-f)));
        float bend=sin(PI*f)*min(radius,.24f*lenA);
        V p=mix(a,b,f)+u*((.403f*(h(id,201)-.5f))*bend)+v*(.27f*bend);
        float angle=(f-.33f)*tilt;
        V l=revolve(u,v,angle),n=revolve(v,-u,angle);
        mesh.push_back({p,l,n,w*radius*tip,thick*flare*(.964f-.148f*e)*tip});
    }
    loft(s,mesh,sides,bone(id,role,brow),id,.053f);
}
}
