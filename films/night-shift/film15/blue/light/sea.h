#pragma once
#include "bow.h"

// Dispersion under gravity and surface tension. Three windows in k-space
// resolve the swell, its travelling catspaws, and the capillary wrinkles.
// Pack height and shutter displacement in the same complex transform.
namespace blue {
struct Pair {
    float x=0,y=0;
    Pair operator+(Pair b)const{return {x+b.x,y+b.y};}
    Pair operator-(Pair b)const{return {x-b.x,y-b.y};}
    Pair operator*(Pair b)const{return {x*b.x-y*b.y,y*b.x+x*b.y};}
    Pair operator*(float b)const{return {x*b,y*b};}
};
struct Sample {
    V slope;    // dh/dx, dh/dz, h
    V dx,dz;    // spatial slope gradients
    V motion;   // fixed-world time change over the exposure
    void mixIn(const Sample& b,float amt){
        slope+=b.slope*amt;dx+=b.dx*amt;dz+=b.dz*amt;motion+=b.motion*amt;
    }
};
struct Band {
    int N=0,m=0;
    float rate=0;
    vector<V> sea;  // surface slopes x & z, height
    vector<float> hh,moved;
    vector<V> shutter;
    struct Mode {Pair a;float omega;};
    vector<Mode> amps;
    vector<Pair> twiddle,tmp,transpose;
    vector<int> order;
    void initialise(int n,float size,float lower,float upper,float slope,float wind,int seed){
        N=n;m=n-1;rate=n/size;
        amps.resize(n*n);sea.resize(n*n);hh.resize(n*n);moved.resize(n*n);shutter.resize(n*n);
        tmp.resize(n*n);transpose.resize(n*n);order.resize(n);twiddle.resize(n/2);
        int bits=0;while(1<<bits<n)bits++;
        for(int i=0;i<n;i++){
            int j=0;for(int b=0;b<bits;b++)j=j*2+((i>>b)&1);order[i]=j;
            if(i<n/2){float f=TAU*i/n;twiddle[i]={cosf(f),sinf(f)};}
        }
        float cx=cosf(wind),cy=sinf(wind);
        for(int j=0;j<n;j++)for(int i=0;i<n;i++){
            float x=i<n/2?i:i-n,y=j<n/2?j:j-n;
            float r=sqrtf(x*x+y*y);
            if(r<.5f||r>n*.423f)continue;
            float k=TAU*r/size,lambda=size/r;
            float mask=ss(.786f*lower,1.186f*lower,lambda)*ss(1.186f*upper,.786f*upper,lambda);
            if(mask<=0)continue;
            float d=(x*cx+y*cy)/r;
            float dir=.086f+.41f*d*d+3.71f*q4(max(d,0.f))*d*d;
            float amp=slope*sqrtf(-logf(max(.000002f,h(i,j,seed)))*dir*mask)/(r*k*1.634f);
            float phi=TAU*h(i,j,seed+1);
            amps[i+j*n]={{amp*cosf(phi),amp*sinf(phi)},sqrtf(9.806f*k+.000073f*k*k*k)};
        }
    }
    void transform(Pair* a){
        for(int n=1;n<N;n*=2){
            int step=N/(n*2);
            for(int i=0;i<N;i+=2*n){
                for(int j=0;j<n;j++){
                    Pair w=a[i+j],u=a[i+j+n]*twiddle[j*step];
                    a[i+j]=w+u;a[i+j+n]=w-u;
                }
            }
        }
    }
    void update(float t){
        for(int y=0;y<N;y++){
            Pair* row=tmp.data()+y*N;
            for(int x=0;x<N;x++){
                const Mode& a=amps[x+y*N];float phi=-a.omega*t;
                Pair phase{cosf(phi),sinf(phi)};
                Pair b=amps[((-x)&m)+((-y)&m)*N].a*phase;
                b.y=-b.y;
                Pair w=a.a*phase;
                // The conjugate mode separates real height and the real
                // time derivative. The latter occupies the imaginary part.
                row[order[x]]=(w+b)*.5f+(w-b)*(a.omega*.0046904f);
            }
            transform(row);
        }
        for(int y=0;y<N;y+=8)for(int x=0;x<N;x++){
            for(int k=0;k<8;k++)transpose[x*N+order[y+k]]=tmp[(y+k)*N+x];
        }
        for(int x=0;x<N;x++)transform(transpose.data()+x*N);
        for(int j=0;j<N;j+=8)for(int i=0;i<N;i++)for(int k=0;k<8;k++){
            Pair q=transpose[i*N+j+k];
            hh[i+(j+k)*N]=q.x;moved[i+(j+k)*N]=q.y;
        }
        float factor=rate*(1.f/12);
        auto slopes=[&](const vector<float>& height,vector<V>& direction){
        for(int y=0;y<N;y++){
            auto row=[&](int j){return height.data()+((y+j)&m)*N;};
            const float *b=row(-1),*a=row(0),*c=row(1),*d=row(2),*e=row(-2);
            for(int x=0;x<N;x++){
                float u=(8*(a[(x+1)&m]-a[(x-1)&m])-a[(x+2)&m]+a[(x-2)&m])*factor;
                float v=(8*(c[x]-b[x])-d[x]+e[x])*factor;
                direction[y*N+x]=V(u,v,a[x]);
            }
        }};
        slopes(hh,sea);slopes(moved,shutter);
    }
    inline Sample sample(float u,float v)const{
        u*=rate;v*=rate;
        int x=floorf(u),y=floorf(v);u-=x;v-=y;
        int i=x&m,j=(y&m)*N,ii=(x+1)&m,jj=((y+1)&m)*N;
        V a=sea[j+i],b=sea[j+ii],c=sea[jj+i],d=sea[jj+ii];
        V n=mix(mix(a,b,u),mix(c,d,u),v);
        V dx=mix(b-a,d-c,v)*rate,dz=mix(c-a,d-b,u)*rate;
        V speed=mix(mix(shutter[j+i],shutter[j+ii],u),mix(shutter[jj+i],shutter[jj+ii],u),v);
        return {n,dx,dz,speed};
    }
    inline V get(float u,float v)const{
        u*=rate;v*=rate;
        int x=floorf(u),y=floorf(v);u-=x;v-=y;
        int x1=(x+1)&m,y1=((y+1)&m)*N;x&=m;y=(y&m)*N;
        return mix(mix(sea[y+x],sea[y+x1],u),mix(sea[y1+x],sea[y1+x1],u),v);
    }
    inline float height(float u,float v)const{
        u*=rate;v*=rate;
        int x=floorf(u),y=floorf(v);u-=x;v-=y;
        int x1=(x+1)&m,y1=((y+1)&m)*N;x&=m;y=(y&m)*N;
        return mix(mix(hh[y+x],hh[y+x1],u),mix(hh[y1+x],hh[y1+x1],u),v);
    }
};
struct Sea {
    Band swell,chop,ripple;
    Bow bow;
    bool warm=false;
    Sea(bool warm=false):warm(warm){
        int seed=warm?34397:71032;
        float wind=warm?-1.32f:.944f;
        swell.initialise(512,31.37f,.286f,27.f,warm?.047f:.063f,wind,seed);
        chop.initialise(256,3.457f,.045f,.286f,warm?.047f:.054f,wind-.3f,seed+538);
        ripple.initialise(128,.4705f,.011f,.045f,warm?.039f:.047f,wind+.39f,seed+71);
    }
    void at(float s){
        float tm=(warm?s-160.f:s)*.656f;
        swell.update(tm+3.85f);chop.update(tm+.55f);ripple.update(tm);
    }
    inline V surface(float x,float z,float footprint=0)const{
        V a=swell.get(x,z);
        if(bow.rate>0)a+=bow.sample(x,z);
        if(footprint<.096f)a+=chop.get(x,z)*ss(.096f,.014f,footprint);
        if(footprint<.026f)a+=ripple.get(x,z)*ss(.026f,.003f,footprint);
        return a;
    }
    inline Sample chart(float x,float z,float footprint)const{
        Sample p=swell.sample(x,z);
        if(bow.rate>0)p.slope+=bow.sample(x,z);
        if(footprint<.096f)p.mixIn(chop.sample(x,z),ss(.096f,.014f,footprint));
        if(footprint<.026f)p.mixIn(ripple.sample(x,z),ss(.026f,.003f,footprint));
        return p;
    }
    inline V normal(float x,float z,float footprint)const{
        V p=surface(x,z,footprint);return un(V(-p.x,1,-p.y));
    }
    inline float crossing(V eye,V d)const{
        float inv=1/max(.018f,d.y),t=-eye.y*inv;
        float k=ss(.072f,.27f,d.y);
        V p=eye+d*t;t+=swell.height(p.x,p.z)*inv*k;
        p=eye+d*t;V a=swell.get(p.x,p.z);
        if(bow.rate>0)a+=bow.sample(p.x,p.z);
        t+=((a.z+chop.height(p.x,p.z))*k-p.y)/max(.155f,d.y-a.x*d.x-a.y*d.z);
        return t;
    }
};
constexpr float nWater=1.337f,nAir=1/nWater;
inline V toSky(V w){return V(w.x*nWater,sqrtf(max(0.f,1-nWater*nWater*(1-sq(w.y)))),w.z*nWater);}
inline V toSun(V sky,V normal){
    float c=dot(normal,sky);
    return sky*nAir+normal*(sqrtf(max(0.f,1-sq(nAir)*(1-c*c)))-nAir*c);
}
}
