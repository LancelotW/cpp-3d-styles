#pragma once
#include "abyss.h"
#include "mud.h"
#include "drift.h"

namespace dark::bottom {
// The plain is a survey in fixed world coordinates. Closer triangles are
// permanent so the observer never sees the bottom change under a light.
struct Patch{
    int N=0;
    V centre;float extent;
    vector<Vertex> a;
};
inline Patch square(float ox,float oz,float width,int N){
    Patch g;g.N=N;g.centre=ground(ox+.5f*width,oz+.5f*width);g.extent=.72f*width+.028f;
    float spacing=width/N;
    int stride=N+3;
    vector<float> y(stride*stride);
    for(int j=0;j<stride;j++)for(int i=0;i<stride;i++)
        y[j*stride+i]=bed(ox+spacing*(i-1),oz+spacing*(j-1));
    g.a.reserve((N+1)*(N+1));
    for(int j=0;j<=N;j++)for(int i=0;i<=N;i++){
        int k=i+1+stride*(j+1);
        float x=ox+spacing*i,z=oz+spacing*j;
        V p(x,y[k],z);
        V n=un(V(y[k-1]-y[k+1],2*spacing,y[k-stride]-y[k+stride]));
        float pock=clip((4*y[k]-y[k-1]-y[k+1]-y[k+stride]-y[k-stride])/(2*spacing),-.41f,.35f);
        float base=fb(x*.566f,z*.622f,294)+.573f*fb(x*2.749f,z*3.331f,278);
        float stain=fb(-.76f*x-.12f*z,.21f*x-.98f*z,23);
        g.a.push_back({p,n,V(base,stain,pock)});
    }
    return g;
}
inline void shelf(Scene&s,Patch& g,bool only=false){
    int N=g.N;
    Mat m=Mat(rgb(131,125,112),.103f,1,.81f);
    if(!only){
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto a=&g.a[i+j*(N+1)];
            if((i+j)&1){
                s.triangle(a[0],a[N+1],a[1],m);
                s.triangle(a[1],a[N+1],a[N+2],m);
            }else{
                s.triangle(a[0],a[N+1],a[N+2],m);
                s.triangle(a[0],a[N+2],a[1],m);
            }
        }
    }
}
// Carry the actual mesh beyond the last optically useful radiance in
// every shot. A lit edge of a distant tile would read as a horizon.
inline float transect(int shot){
    constexpr float chart[]={36.5f,22.f,27.f,9.f,22.f,18.f,16.f,26.4f};
    return chart[shot];
}
struct Plain{
    int shot=-1;
    std::map<pair<int,int>,Patch> squares;
    int detail(int i,int j) const {
        int n=6;
        if(abs(i)<10&&j<=6&&j>=-10)n=12;
        if(abs(i)<8&&j<=3&&j>=-7)n=24;
        if((shot==VAULT||shot==PARISH||shot==PULSE)&&i>=-4&&i<=3&&j>=-5&&j<=1)n=48;
        return n;
    }
    void weld(Patch& patch,int i,int j){
        int n=patch.N,step=n+1;
        auto align=[&](int first,int stride,int level){
            if(level>=n)return;
            int period=n/level;
            for(int k=0;k<n;k+=period){
                Vertex a=patch.a[first+k*stride],b=patch.a[first+(k+period)*stride];
                for(int t=1;t<period;t++){
                    auto& v=patch.a[first+(k+t)*stride];float u=t/float(period);
                    v.p=mix(a.p,b.p,u);v.n=mix(a.n,b.n,u);v.uv=mix(a.uv,b.uv,u);
                }
            }
        };
        align(0,step,detail(i-1,j));align(n,step,detail(i+1,j));
        align(0,1,detail(i,j-1));align(step*n,1,detail(i,j+1));
    }
    void draw(Scene& s){
        if(shot!=s.shot){squares.clear();shot=s.shot;}
        float radius=transect(s.shot);
        V e=s.cam.p;
        for(int j=int(floorf(e.z-radius));j<=int(ceilf(e.z+radius));j++)
        for(int i=int(floorf(e.x-radius));i<=int(ceilf(e.x+radius));i++){
            float d2=sq(e.x-i-.5f)+sq(e.z-j-.5f);
            if(d2>radius*radius)continue;
            V p(i+.5f,.022f*(i+.5f)+.055f*(j+.5f),j+.5f);
            if(!s.visible(p,.865f))continue;
            auto& g=squares[{i,j}];
            if(!g.N){
                g=square(i,j,1,detail(i,j));weld(g,i,j);
            }
            shelf(s,g);
        }
    }
};
inline void build(Scene&s){
    static Plain floor;
    // Smooth absorption in the sediment is supplemented by the distinct
    // cast shadows of every clast, twig and living body resting on it.
    s.object=FLOOR;s.shadow=false;floor.draw(s);s.shadow=true;clusters(s);talus(s);
}
inline void surface(const Scene&s,const Hit& h,Mat& m,V& n){
    if(m.tag==1)grain(s,h,m,n);else fragment(h,m,n);
}
}
