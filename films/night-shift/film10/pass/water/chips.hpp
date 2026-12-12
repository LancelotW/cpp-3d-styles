#pragma once
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <vector>

namespace water {
// Periodic four-channel material. The crushed-stone layer is a slightly
// deformed power diagram. The narrower gaps are filled with a second grade
// of chips and bitumen. Height and both derivatives survive the downsample.
inline float one(float x) { return std::min(1.f,std::max(0.f,x)); }
inline float ramp(float a,float b,float x) { float u=one((x-a)/(b-a)); return u*u*(3.f-2.f*u); }
inline float lerp1(float a,float b,float f) { return a+(b-a)*f; }
inline float frac(float x) {return x-std::floor(x);}
inline uint32_t scramble(uint32_t a){
    a=(a^(a>>16))*0x7feb352du;
    a=(a^(a>>15))*0x846ca68bu;
    return a^(a>>16);
}
inline uint32_t cell(int x,int y,uint32_t salt=0){
    return scramble(uint32_t(x)*0x09e3779bu+uint32_t(y)*0x5bd1e995u+salt);
}
inline float unorm(uint32_t h) { return float(h>>8)*0x1p-24f; }
inline float roll(uint32_t h) { return unorm(scramble(h)); }
inline float noise(float x,float z,uint32_t salt=0,int mask=-1){
    int i=int(std::floor(x)), j=int(std::floor(z));
    float u=x-i,v=z-j;
    u=u*u*(3-2*u); v=v*v*(3-2*v);
    float a=unorm(cell(i&mask,j&mask,salt)),b=unorm(cell((i+1)&mask,j&mask,salt));
    float c=unorm(cell(i&mask,(j+1)&mask,salt)),d=unorm(cell((i+1)&mask,(j+1)&mask,salt));
    return lerp1(lerp1(a,b,u),lerp1(c,d,u),v);
}
struct Grit {
    float h,a,du,dv;
    Grit operator+(const Grit &b)const{return {h+b.h,a+b.a,du+b.du,dv+b.dv};}
    Grit operator*(float f)const{return {h*f,a*f,du*f,dv*f};}
};
template<int N> struct Clasts {
    struct Site {float x,z,k,m; uint32_t id;};
    std::vector<Site> pt;
    Clasts(uint32_t salt):pt((N+4)*(N+4)){
        for(int j=-2;j<N+2;j++)for(int i=-2;i<N+2;i++){
            uint32_t h=cell((i+N)%N,(j+N)%N,salt);
            pt[(j+2)*(N+4)+(i+2)]={i+.08f+.84f*roll(h),j+.08f+.84f*roll(h+11),.02f+.21f*roll(h+882),roll(h+210),h};
        }
    }
    struct Closest {float rim,dist,x,z,grade;uint32_t id;};
    Closest at(float x,float z)const{
        x*=N; z*=N;
        int i=int(std::floor(x)),j=int(std::floor(z));
        float first=1e7f,second=1e7f;
        const Site *c=nullptr;
        for(int v=j-1;v<=j+1;v++){
            const Site *p=&pt[(v+2)*(N+4)+i+1];
            for(int k=0;k<3;k++,p++){
                float dx=x-p->x,dz=z-p->z,d=dx*dx+dz*dz-p->k;
                if(d<first){second=first;first=d;c=p;}
                else second=std::min(second,d);
            }
        }
        return {(second-first)*.57f,first+c->k,x-c->x,z-c->z,c->m,c->id};
    }
};
struct Bed {
    static constexpr int L=10, N=1<<L;
    static constexpr float span=.576f;
    std::vector<Grit> map[L+1];
    Bed(){
        Clasts<71> ballast(291); Clasts<188> sand(88211);
        map[0].resize(N*N);
        for(int j=0;j<N;j++) for(int i=0;i<N;i++){
            float u=(i+.5f)/N,v=(j+.5f)/N;
            float cut=noise(u*128,v*128,71,127)-.5f;
            float scratch=noise(u*256,v*256,77,255)-.5f;
            float c=noise(u*32,v*32,18,31)-.5f;
            uint32_t seed=cell(i,j,265);
            float q=(unorm(seed)-.5f),q2=roll(seed);
            float U=u+(c*2.f+cut*.57f+q*.074f)*.0019f;
            float W=v+((noise(u*64,v*64,77,63)-.5f)*1.6f+scratch*.4f+q2*.078f)*.0019f;
            auto stone=ballast.at(U,W); auto fine=sand.at(U,W);
            float chip=one((fine.rim-.007f)*8.f)*(.47f+.53f*fine.grade);
            float breakage=roll(stone.id+25);
            float gap=stone.rim-.016f-.255f*breakage*breakage-.161f*stone.dist+.071f*scratch+.043f*q+.057f*cut;
            float lip=ramp(-.032f,.073f,gap);
            float crown=ramp(.011f,.142f,gap);
            float bound=one(.44f+stone.grade*.75f-.45f*ramp(.73f,.99f,breakage));
            float tilt=(roll(stone.id+33)-.5f)*stone.x+(roll(stone.id+65)-.5f)*stone.z;
            float h1=.17f+.32f*chip+.093f*scratch+.092f*cut;
            float h2=.279f+stone.grade*.28f+.164f*crown+.177f*tilt-.174f*stone.dist+.087f*cut+.071f*scratch+.082f*chip;
            float h=lerp1(h1,h2,lip*bound)+q*.087f+.054f*c;
            float fleck=roll(stone.id+1235);
            float mineral=(.37f+1.28f*fleck*fleck+.085f*crown+.17f*tilt+.35f*scratch+.14f*cut);
            float a=lerp1(.295f+.91f*chip+.18f*cut,mineral,lip*bound);
            // Pale quartz grains, tiny pits, and the dark occlusion at a joint.
            a=(a+.41f*q+.084f*c)*(.64f+.65f*one(h*1.51f));
            if(q2>.982f) a+=.68f+.61f*chip;
            map[0][i+j*N]={h,std::max(.055f,a),0,0};
        }
        float slope=.00135f*N/(2.f*span);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto &s=map[0][i+j*N];
            s.du=(map[0][((i-1)&(N-1))+j*N].h-map[0][((i+1)&(N-1))+j*N].h)*slope;
            s.dv=(map[0][i+((j-1)&(N-1))*N].h-map[0][i+((j+1)&(N-1))*N].h)*slope;
        }
        for(int l=1;l<=L;l++){
            int n=N>>l;
            map[l].resize(n*n);
            for(int j=0;j<n;j++)for(int i=0;i<n;i++){
                const Grit *p=&map[l-1][i*2+j*4*n];
                map[l][i+j*n]=(p[0]+p[1]+p[2*n]+p[2*n+1])*.25f;
            }
        }
    }
    Grit bilerp(float u,float v,int level)const{
        int n=N>>level;
        float x=u*n-.5f,z=v*n-.5f;
        int i=int(std::floor(x)),j=int(std::floor(z));
        float a=x-i,b=z-j;
        int i0=i&(n-1),i1=(i+1)&(n-1);
        auto p=&map[level][(j&(n-1))*n],q=&map[level][((j+1)&(n-1))*n];
        return (p[i0]*(1-a)+p[i1]*a)*(1-b)+(q[i0]*(1-a)+q[i1]*a)*b;
    }
    Grit get(float x,float z,float stretch)const{
        // Smooth the LOD transition without a log in the hot loop.
        float s=std::max(1.f,stretch*(N/span));
        int l=std::min(L-1,int((std::bit_cast<uint32_t>(s)>>23)&255u)-127);
        float f=one(s/(1<<l)-1);
        float u=x/span,v=z/span;
        auto a=bilerp(u,v,l);
        return f>.015f?a*(1-f)+bilerp(u,v,l+1)*f:a;
    }
    Grit relief(float x,float z,float dx,float dz,float footprint)const{
        // Intersect an oblique eye ray with the top millimetre of chip seal.
        // The first crossing hides chip faces on the far side of a little ridge.
        float u=x/span,v=z/span,du=dx/span,dv=dz/span;
        float level=one(footprint*(N/span)-1);
        auto at=[&](float y){
            float X=u+(y-.438f)*du,Y=v+(y-.438f)*dv;
            Grit a=bilerp(X,Y,0);
            return level<.025f?a:a*(1-level)+bilerp(X,Y,1)*level;
        };
        float old=.9f;
        Grit before=at(old);
        float above=old-before.h;
        if(above<=0)return before;
        for(int k=1;k<=8;k++){
            float y=old-.103f;
            Grit sample=at(y);
            float below=sample.h-y;
            if(below>=0){
                float t=above/(above+below+.000001f);
                return before*(1-t)+sample*t;
            }
            old=y;before=sample;above=-below;
        }
        return before;
    }
};
inline const Bed &bed(){static const Bed b;return b;}
}
