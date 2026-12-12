#pragma once
#include "../api.h"

namespace littoral {

// Spatial periods are in metres. Carry water displacement and the two
// components of the slope in separate complex transforms. The power in
// each of four overlapping bands is normalised by its RMS slope.
struct Pair {
    float x=0, y=0;
    Pair operator+(Pair b) const {return {x+b.x,y+b.y};}
    Pair operator-(Pair b) const {return {x-b.x,y-b.y};}
    Pair operator*(float k) const {return {x*k,y*k};}
    Pair operator*(Pair b) const {return {x*b.x-y*b.y,x*b.y+y*b.x};}
    Pair&operator+=(Pair b){x+=b.x;y+=b.y;return *this;}
    Pair conjugate()const{return {x,-y};}
};

template<int N>struct Fourier {
    array<Pair,N> root;
    array<int,N> order;
    Fourier(){
        for(int i=0;i<N;i++){
            float a=TAU*i/N;
            root[i]={cosf(a),sinf(a)};
            int t=0;for(int k=1;k<N;k*=2)t=2*t+((i&k)!=0);order[i]=t;
        }
    }
    inline void line(Pair*a,int step)const{
        array<Pair,N> b;
        for(int i=0;i<N;i++)b[i]=a[step*order[i]];
        for(int span=1;span<N;span*=2){
            int m=N/(span*2);
            for(int start=0;start<N;start+=span*2)for(int j=0;j<span;j++){
                Pair lo=b[start+j],hi=b[start+j+span]*root[m*j];
                b[start+j]=lo+hi;b[start+j+span]=lo-hi;
            }
        }
        for(int i=0;i<N;i++)a[i*step]=b[i];
    }
    void spatial(vector<Pair>&arr)const{
        Pair*p=arr.data();for(int i=0;i<N;i++)line(p+i*N,1);
        for(int i=0;i<N;i++)line(p+i,N);
    }
};

template<int N>struct SeaBand {
    vector<V> wave;
    float a,b;
    inline V at(float x,float z)const{
        float p=a*x+b*z,q=a*z-b*x;
        int i=floorf(p),j=floorf(q);
        float u=p-i,v=q-j;
        const V*S=wave.data()+((j&(N-1))*N),*T=wave.data()+(((j+1)&(N-1))*N);
        int l=i&(N-1),r=(i+1)&(N-1);
        return mix(mix(S[l],S[r],u),mix(T[l],T[r],u),v);
    }
    SeaBand(float period,float angle,float sigma,float s,float bearing,int seed){
        float co=cosf(angle),si=sinf(angle);
        a=co*N/period;b=si*N/period;
        vector<Pair> height(N*N),grad(N*N);
        float var=0;
        // The directional spectrum contains both the wind sea and old
        // crossing wave trains. Modes propagate, including in a still frame
        // requested out of order, according to gravity-capillary dispersion.
        float wx=sinf(bearing),wz=cosf(bearing);
        RNG rng(seed);
        for(int j=-N/2+1;j<N/2;j++)for(int i=-N/2+1;i<N/2;i++){
            float q=sqrtf(float(i*i+j*j));if(q<2.05f||q>=N*.395f)continue;
            float kx=(co*i-si*j)*(TAU/period);
            float kz=(si*i+co*j)*(TAU/period);
            float k=TAU*q/period;
            float wind=(wx*kx+wz*kz)/k;
            float power=.044f+.90f*sq(sat(.15f+.85f*wind))+.15f*q4(-.92f*wind);
            float taper=ss(2.1f,6.2f,q)*ss(N*.394f,N*.24f,q);
            float density=sqrtf(-logf(max(1.e-7f,rng()))*power);
            float omega=sqrtf(9.81f*k+.0000725f*k*k*k);
            float phase=rng()*TAU-omega*s;
            float amp=taper*density/(k*k);
            Pair c={amp*cosf(phase),amp*sinf(phase)};
            int u=(j&(N-1))*N+(i&(N-1)),v=((-j)&(N-1))*N+((-i)&(N-1));
            height[u]+=c;height[v]+=c.conjugate();
            Pair dc=c*Pair{-kz,kx};
            grad[u]+=dc;grad[v]+=c.conjugate()*Pair{kz,-kx};
            var+=2*sq(k*amp);
        }
        static const Fourier<N> fft;
        fft.spatial(height);fft.spatial(grad);
        wave.resize(N*N);float scale=sigma/sqrtf(var);
        for(int i=0;i<N*N;i++)
            wave[i]=V(grad[i].x,height[i].x,grad[i].y)*scale;
    }
};

inline float gale(float t){return ss(49.f,65.f,t)*(.97f-.29f*ss(66.f,71.f,t))+.26f*ss(75,80,t);}
inline V largeWave(float x,float z,float t,float wind){
    // Distinct longer swells also carry the small vessels. Pass along the
    // orbital slope as well as the elevation so that hulls can pitch and roll.
    V result;
    auto train=[&](float kx,float kz,float amp,float w,float p){
        float m=x*kx+z*kz-w*t+p;
        float a=amp*cosf(m);result+=V(kx*a,amp*sinf(m),kz*a);
    };
    train(.2382f,.486f,.081f,2.304f,.22f);
    train(-.343f,.265f,.041f,2.060f,.83f);
    train(-.127f,.921f,.026f,3.020f,1.43f);
    train(.626f,-.409f,.017f+.028f*wind,2.708f,4.48f);
    return result*(1+.54f*wind);
}

struct Field{
    float t,wind;
    SeaBand<128> swell,sea,ripple,skin;
    explicit Field(float s):t(s),wind(gale(s)),
        swell(48.72f,.378f,.045f+.035f*wind,t,.19f+1.95f*wind,313407),
        sea(8.438f,-.825f,.071f+.046f*wind,t,.616f+1.87f*wind,67346),
        ripple(1.402f,1.537f,.073f+.042f*wind,t,.63f+1.47f*wind,12401),
        skin(.245f,-.499f,.056f+.036f*wind,t,.44f+1.83f*wind,100566){}
    V low(float x,float z,float fade)const{
        V w=largeWave(x,z,t,wind)+swell.at(x,z);
        return w+sea.at(x+w.x*.13f,z+w.z*.13f)*fade;
    }
};
}
