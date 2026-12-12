#pragma once
#include "../puppet.h"
#include <array>

// The lens at the surface and the moving light underneath it are made
// by the same little waves. Everything in this folder measures metres.
// All colour arithmetic here is linear, including light transported
// through the air entrained by the dive.
namespace water::pool {
using namespace stage;
constexpr float turn=6.28318530718f;
constexpr float ior=1.3332f, rior=1.f/ior;
constexpr float width=12.5f, length=25.f;
constexpr float end=12.5f, side=6.25f;
inline const V sunlight=unit(V{-.51f,.78f,-.36f});
inline const V sun=V(sunlight.x*rior,sqrtf(1.f-rior*rior*(1.f-sunlight.y*sunlight.y)),sunlight.z*rior);
inline const V plumb=sun/sun.y;
inline float sqr(float a){return a*a;}
inline float fourth(float a){return sqr(a*a);}
inline float clip(float a){return std::clamp(a,0.f,1.f);}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline float smooth01(float t){t=clip(t);return t*t*(3.f-2.f*t);}
inline float ramp(float a,float b,float t){return smooth01((t-a)/(b-a));}
inline float frac(float x){return x-floorf(x);}
inline float bell(float a){return expf(-a*a);}
inline uint32_t avalanche(uint32_t q){
    q^=q>>16;q*=0x7feb352dU;q^=q>>15;q*=0x846ca68bU;q^=q>>16;return q;
}
inline float dice(uint32_t x){return (avalanche(x)>>8)*(1.f/16777216.f);}
inline float cell(int x,int y,uint32_t salt){
    return dice(uint32_t(x)*0x27545fb3u+uint32_t(y)*0x76a18319u+salt);
}
inline float cloud(float x,float z,uint32_t salt){
    int a=int(floorf(x)),b=int(floorf(z));x=smooth01(x-a);z=smooth01(z-b);
    return lerp(lerp(cell(a,b,salt),cell(a+1,b,salt),x),
                lerp(cell(a,b+1,salt),cell(a+1,b+1,salt),x),z);
}
struct Random {
    uint32_t s;
    float operator()(){s+=0x9e3779b9u;return dice(s);}
    float operator()(float a,float b){return lerp(a,b,(*this)());}
    float normal(){return (*this)()+(*this)()+(*this)()-1.5f;}
};
// Fresnel reflection for either side of a transparent dielectric.
// ni = incident cosine, nt = transmitted cosine, eta = ni_medium/nt_medium.
inline float fresnel(float ni,float nt,float eta){
    float a=(eta*ni-nt)/(eta*ni+nt+.0000001f);
    float b=(ni-eta*nt)/(ni+eta*nt+.0000001f);
    return .5f*(a*a+b*b);
}
inline V extinction(V k,float d){return {expf(-k.x*d),expf(-k.y*d),expf(-k.z*d)};}
inline bool inside(V p){return fabsf(p.x)<=end && fabsf(p.z)<=side;}
constexpr float rampHalfSpan=.624f;
inline float depth(float x){
    if(x< -1.f-rampHalfSpan)return 5.f;
    if(x< -1.f+rampHalfSpan)return 5.f-.10f/rampHalfSpan*sqr(x+1.f+rampHalfSpan);
    if(x<8.f-rampHalfSpan)return 5.f-.40f*(x+1.f);
    if(x<8.f+rampHalfSpan)return 1.4f+.10f/rampHalfSpan*sqr(x-8.f-rampHalfSpan);
    return 1.4f;
}

// Finite, directionally spread, gravity/capillary modes. Each component
// is separable in the two distances, so we can accumulate analytic height
// derivatives without a stencil or any random walk between film frames.
template<int N> struct Waves {
    float rate;
    struct Ripple {int x,z; float a,t,omega;};
    std::vector<Ripple> modes;
    std::vector<V> field;
    std::vector<float> out;
    void make(float span,float shortWave,float longWave,float strength,
              float bearing,int count,uint32_t seed){
        rate=N/span;
        field.resize(N*N);out.resize(N*N*3);
        Random next{seed};
        float power=0;
        for(int i=0;i<count;i++) {
            float u=(i+next())/count;
            float radius=span/(shortWave*powf(longWave/shortWave,u));
            float angle=bearing+(i%4==0?next(-3.14159f,3.14159f):next.normal()*1.56f);
            int dx=int(roundf(radius*cosf(angle))),dz=int(roundf(radius*sinf(angle)));
            if(!dx&&!dz)dx=1;
            float k=turn/span*sqrtf(float(dx*dx+dz*dz));
            float mass=(.50f+.50f*sinf(u*3.14159f))*next(.55f,1.44f);
            power+=.5f*mass*mass;
            modes.push_back({dx,dz,mass/k,next()*turn,sqrtf(k*(9.80665f+.0000731f*k*k))});
        }
        for(auto& r:modes)r.a*=strength/sqrtf(power);
    }
    void at(float t){
        float *hx=out.data(),*hz=hx+N*N,*hh=hz+N*N;
        std::fill(out.begin(),out.end(),0.f);
        alignas(64) float a[N],b[N];
        for(auto& r:modes) {
            float kx=turn*r.x/N,kz=turn*r.z/N;
            float phi=r.t-r.omega*t;
            for(int i=0;i<N;i++){a[i]=r.a*cosf(i*kx);b[i]=r.a*sinf(i*kx);}
            for(int j=0;j<N;j++) {
                float u=cosf(phi+j*kz),v=sinf(phi+j*kz);
                int k=j*N;
                for(int i=0;i<N;i++) {
                    float slope=u*a[i]-v*b[i];
                    hx[k+i]+=slope*(kx*rate);hz[k+i]+=slope*(kz*rate);
                    hh[k+i]+=v*a[i]+u*b[i];
                }
            }
        }
        for(int i=0;i<N*N;i++)field[i]={hx[i],hz[i],hh[i]};
    }
    inline V uv(float u,float v)const {
        int i=int(floorf(u)),j=int(floorf(v));u-=i;v-=j;
        int l=i&(N-1),r=(i+1)&(N-1),a=(j&(N-1))*N,b=((j+1)&(N-1))*N;
        return mix(mix(field[l+a],field[r+a],u),mix(field[l+b],field[r+b],u),v);
    }
    inline V operator()(float x,float z)const {return uv(x*rate,z*rate);}
};

// The flux atlas is fixed to the incoming sunshine, not the camera.
// Project a dense quadrature of rays through the moving normal field
// onto three receiver depths. Foldovers add energy on both sides of
// the fold. A finite solar disc rounds their singular bright edges.
struct Caustic {
    static constexpr int N=512,mask=N-1;
    static constexpr float span=8.631f;
    static constexpr float fall[3]={1.40f,3.15f,5.f};
    std::vector<float> light[3],broad[3],scratch;
    std::vector<C> spectrum[3];
    template<int S,class T> static inline T tap(const std::vector<T>& a,float u,float v) {
        int i=int(floorf(u)),j=int(floorf(v));u-=i;v-=j;
        int x=i&(S-1),X=(i+1)&(S-1),y=(j&(S-1))*S,Y=((j+1)&(S-1))*S;
        T l=a[x+y]+(a[X+y]-a[x+y])*u;
        T h=a[x+Y]+(a[X+Y]-a[x+Y])*u;
        return l+(h-l)*v;
    }
    static inline void send(float* p,float x,float y,float flux){
        int i=int(floorf(x)),j=int(floorf(y));x-=i;y-=j;
        int a=i&mask,b=(i+1)&mask,c=(j&mask)*N,d=((j+1)&mask)*N;
        float u=flux*(1.f-y),v=flux*y;
        p[a+c]+=u*(1.f-x);p[b+c]+=u*x;p[a+d]+=v*(1.f-x);p[b+d]+=v*x;
    }
    // Change in the refracted ray's horizontal travel per metre down.
    static inline V bend(V g){
        float h=1.f/(1+g.x*g.x+g.y*g.y);
        float c=(sunlight.y-sunlight.x*g.x-sunlight.z*g.y)*rior*h;
        float k=sqrtf((1-rior*rior)*h+c*c)-c;
        float inv=1.f/(sunlight.y*rior+k);
        return {(k*g.x-sun.x)*inv+plumb.x,(k*g.y-sun.z)*inv+plumb.z,0};
    }
    template<int S,int R> void at(const Waves<S>& field,const Waves<R>& fineWave,bool fine) {
        constexpr int B=N/8;
        for(int m=0;m<3;m++){
            light[m].assign(N*N,0.f);
            broad[m].assign(B*B,0.f);
        }
        scratch.resize(N*N);
        int density=fine?2:1;
        float weight=1.f/(density*density);
        float dx=1.f/density;
        for(int j=0;j<N*density;j++) {
            float y=(j+.5f)*dx;
            for(int i=0;i<N*density;i++) {
                float x=(i+.5f)*dx;
                V g=field.uv(x*float(S)/N,y*float(S)/N)+fineWave.uv(x*float(R)/N,y*float(R)/N);
                V r=bend(g)*(N/span);
                float f=weight*(1.f-g.x*sunlight.x/sunlight.y-g.y*sunlight.z/sunlight.y);
                for(int m=0;m<3;m++)send(light[m].data(),x+r.x*fall[m],y+r.y*fall[m],f);
            }
        }
        for(int m=0;m<3;m++) {
            auto& a=light[m];auto& b=broad[m];
            float t=m==0?.061f:m==1?.109f:.183f;
            if(!fine)t+=.064f;
            int rounds=fine?1:2;
            for(int k=0;k<rounds;k++){
                for(int j=0;j<N;j++)for(int i=0;i<N;i++){
                    int id=j*N+i;
                    scratch[id]=a[id]*(1.f-2.f*t)+(a[j*N+((i-1)&mask)]+a[j*N+((i+1)&mask)])*t;
                }
                for(int j=0;j<N;j++)for(int i=0;i<N;i++){
                    int id=j*N+i;
                    a[id]=scratch[id]*(1.f-2.f*t)+(scratch[((j-1)&mask)*N+i]+scratch[((j+1)&mask)*N+i])*t;
                }
            }
            // At five metres the blue and red parts of the incident
            // solar disc no longer reach precisely the same tessera.
            // Reconstruct their relative offset using Snell's law.
            auto drift=[&](float index){
                float sine2=1.f-sqr(sunlight.y);
                float delta=1.f/sqrtf(index*index-sine2)-1.f/sqrtf(ior*ior-sine2);
                return sunlight*(delta*fall[m]*N/span);
            };
            V red=drift(1.3312f),blue=drift(1.3384f);
            auto& plate=spectrum[m];plate.resize(N*N);
            for(int j=0;j<N;j++)for(int i=0;i<N;i++){
                float value=a[i+N*j];
                b[(j>>3)*B+(i>>3)]+=value*(1.f/64);
                plate[i+N*j]={tap<N>(a,i+red.x,j+red.z),value,tap<N>(a,i+blue.x,j+blue.z)};
            }
        }
    }
    inline float receive(float x,float z,float d) const {
        x*=N/span;z*=N/span;
        if(d>=4.99f)return tap<N>(light[2],x,z);
        if(d<=1.41f)return lerp(1.f,tap<N>(light[0],x,z),clip(d/fall[0]));
        int i=d>fall[1];
        return lerp(tap<N>(light[i],x,z),tap<N>(light[i+1],x,z),(d-fall[i])/(fall[i+1]-fall[i]));
    }
    inline C coloured(float x,float z,float d) const {
        x*=N/span;z*=N/span;
        if(d>=4.99f)return tap<N>(spectrum[2],x,z);
        if(d<=1.41f)return mix(C{1,1,1},tap<N>(spectrum[0],x,z),clip(d/fall[0]));
        int i=d>fall[1];
        return mix(tap<N>(spectrum[i],x,z),tap<N>(spectrum[i+1],x,z),(d-fall[i])/(fall[i+1]-fall[i]));
    }
    inline float body(float x,float z,float d) const {
        x=x*(N/8/span)-.4375f;z=z*(N/8/span)-.4375f;
        if(d<fall[0])return lerp(1.f,tap<N/8>(broad[0],x,z),d/fall[0]);
        int i=d>fall[1];
        return lerp(tap<N/8>(broad[i],x,z),tap<N/8>(broad[i+1],x,z),clip((d-fall[i])/(fall[i+1]-fall[i])));
    }
};
struct Daylight {
    Waves<128> returnWave,capillary;
    Waves<256> chop;
    Waves<256> ripples;
    Caustic caustic;
    bool ready=false;
    inline void prepare(const Cue& cue){
        if(ready)return;
        if(chop.field.empty()) {
            returnWave.make(29.64f,1.011f,4.79f,.0211f,2.68f,31,74851);
            chop.make(Caustic::span,.239f,1.113f,.0407f,.37f,91,526443);
            ripples.make(Caustic::span,.147f,.349f,.0071f,-.761f,37,874021);
            capillary.make(1.72f,.045f,.213f,.0118f,-.19f,39,182742);
        }
        float t=(cue.t-10.f)*.736f;
        returnWave.at(t);chop.at(t);capillary.at(t*.86f);ripples.at(t);
        caustic.at(chop,ripples,cue.shot==DEEP||cue.shot==FOAM||cue.shot==AIR||cue.shot==TOES||cue.shot==DROP||cue.shot==PLAN||cue.shot==LIDO);
        ready=true;
    }
    // Long gravity waves also bend the light. Their slowly changing
    // offset shears the small focusing pattern with the local current.
    inline float flux(V p) const {
        V u=p-plumb*p.y;
        V a=Caustic::bend(returnWave(u.x,u.z))*p.y;
        return caustic.receive(u.x+a.x,u.z+a.y,-p.y);
    }
    inline C spectrum(V p)const{
        V u=p-plumb*p.y;
        V a=Caustic::bend(returnWave(u.x,u.z))*p.y;
        return caustic.coloured(u.x+a.x,u.z+a.y,-p.y);
    }
    inline V sample(float x,float z,float footprint)const {
        V a=returnWave(x,z);
        V b=chop(x,z);
        float resolved=ramp(.183f,.041f,footprint);
        V g=a+(b+ripples(x,z))*resolved;
        if(footprint<.055f) {
            float strength=.79f+.36f*ramp(-.005f,.005f,a.z);
            g+=capillary(x,z)*(strength*ramp(.055f,.010f,footprint));
        }
        return g;
    }
};
} // namespace water::pool
