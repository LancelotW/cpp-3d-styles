#pragma once
#include "align.h"
namespace animals {
// A surface carries material coordinates before it is bent by the spine.
// The two edge normals are shared when v goes right around the animal.
struct Point {V p,uv;};
template<class Eval> inline void net(Scene& s,int nx,int ny,const Mat& m,Eval eval,bool loop=true,bool inside=false,const V*velocity=nullptr){
    nx=max(1,nx);ny=max(2,ny);
    int pitch=ny+1;vector<Vertex> mesh((nx+1)*pitch);
    auto at=[&](int i,int j)->Vertex&{return mesh[i*pitch+j];};
    for(int i=0;i<=nx;i++)for(int j=0;j<=ny;j++){
        auto v=eval(i/float(nx),j/float(ny));at(i,j)={v.p,0,v.uv};
    }
    for(int i=0;i<=nx;i++){
        int l=max(0,i-1),r=min(nx,i+1);
        for(int j=0;j<=ny;j++){
            int t=j?j-1:(loop?ny-1:0),b=j<ny?j+1:(loop?1:ny);
            V du=at(r,j).p-at(l,j).p,dv=at(i,b).p-at(i,t).p;
            if(len2(dv)<1.e-16f){
                int u=i==0?1:i-1;dv=at(u,b).p-at(u,t).p;
            }
            V n=cross(dv,du);
            at(i,j).n=n*((inside?-1.f:1.f)/sqrtf(max(len2(n),1e-31f)));
        }
    }
    V saved=s.velocity;
    for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
        if(velocity&&j==0)s.velocity=velocity[i];
        auto& a=at(i,j);auto& b=at(i,j+1);auto& c=at(i+1,j+1);auto& d=at(i+1,j);
        if(inside){s.triangle(a,d,c,m);s.triangle(a,c,b,m);}
        else {s.triangle(a,b,c,m);s.triangle(a,c,d,m);}
    }
    s.velocity=saved;
}
inline float arc(float x,float a,float b,float c,float d){return ss(a,b,x)*ss(d,c,x);}
inline float pulse(float x){return 1.f/(1.f+x*x);}
inline V tangent(V n){return un(cross(n,abs(n.x)<.72f?X:Y));}
inline V curve(V a,V b,V c,V d,float u){
    float v=1-u;return a*(v*v*v)+b*(3.f*u*v*v)+c*(3.f*u*u*v)+d*(u*u*u);
}
inline V qcurve(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
template<size_t N>inline V spline(const V(&p)[N],float f){
    float x=sat(f)*(N-1);int i=min(int(x),int(N)-2);
    V a=p[max(0,i-1)],b=p[i],c=p[i+1],d=p[min(int(N)-1,i+2)];
    float u=x-i,v=1-u;return mix(b,c,sm(u))+.5f*u*v*((c-a)*v-(d-b)*u);
}
// Smooth radii and parallel transport for a sensory barbel, moving antenna,
// fin margin or other tapering part. It never turns inside out at a bend.
template<class Centre,class Radius> inline void thread(Scene&s,int pieces,int sides,const Mat&m,Centre f,Radius radius,V reference=Y){
    pieces=min(64,max(1,pieces));sides=min(26,max(3,sides));
    V pos[65],a[65],b[65];float rad[65];
    for(int i=0;i<=pieces;++i){float u=i/float(pieces);pos[i]=f(u);rad[i]=radius(u);}
    V n=reference;
    for(int i=0;i<=pieces;++i){
        V axis=un(pos[min(pieces,i+1)]-pos[max(0,i-1)]);
        if(abs(dot(axis,n))>.988f)n=ortho(axis);
        b[i]=un(cross(axis,n));a[i]=n=un(cross(b[i],axis));
    }
    Vertex prev[27],next[27];
    for(int i=0;i<=pieces;++i){
        for(int j=0;j<=sides;j++){
            float phi=TAU*(j%sides)/sides;
            V n=a[i]*cosf(phi)+b[i]*sinf(phi);
            next[j]={pos[i]+n*rad[i],n,V(i/float(pieces),cosf(phi),sinf(phi))};
        }
        if(i)for(int j=0;j<sides;j++){
            s.triangle(prev[j],prev[j+1],next[j+1],m);
            s.triangle(prev[j],next[j+1],next[j],m);
        }
        std::copy_n(next,sides+1,prev);
    }
}
inline void tendon(Scene& s,V a,V b,V c,V d,float r,float tip,const Mat& m,int steps=6,int sides=5){
    thread(s,steps,sides,m,[&](float u){return curve(a,b,c,d,u);},[&](float u){return mix(r,tip,u);});
}
inline float detail(const Scene&s,V p){return min(9000.f,s.projected(p));}
inline float sin01(float f){return .5f+.5f*sinf(f);}
inline float attenuation(float frequency,float footprint){return ss(1.7f,.34f,frequency*footprint);}
inline V stipple(V n,float a,float b){V t=tangent(n);return un(n+t*a+cross(n,t)*b);}
inline float ellipse(float a,float b){return gaussian(sqrtf(a*a+b*b));}
}
