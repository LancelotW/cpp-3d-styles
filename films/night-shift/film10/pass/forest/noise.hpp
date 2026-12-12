#pragma once
namespace forest {
constexpr V UP(0,1,0);
inline float fract(float a){return a-floorf(a);}
inline float hash(int a,int b,int c=0){return rnd(uint32_t(a)*0xc2b2ae35u+uint32_t(b)*0x27d4eb2fu+uint32_t(c)*0x91e10da5u);}
inline float n2(float x,float y,int seed=0){
    int a=int(floorf(x)),b=int(floorf(y));
    x-=a;y-=b;x*=x*(3-2*x);y*=y*(3-2*y);
    return mix(mix(hash(a,b,seed),hash(a+1,b,seed),x),mix(hash(a,b+1,seed),hash(a+1,b+1,seed),x),y);
}
inline float fb(float x,float y,int seed){
    return n2(x,y,seed)*.534f+n2(x*1.89f-y*.91f,y*1.89f+x*.91f,seed+17)*.266f+
        n2(x*2.07f+y*3.26f,y*2.07f-x*3.26f,seed+65)*.133f+
        n2(x*6.39f-y*5.98f,y*6.39f+x*5.98f,seed-12)*.067f;
}
inline float haze(float x){return 1.f/(1.f+x*x);}
inline float pulse(float x){return sq(haze(x));}
struct Random {
    uint32_t v;
    explicit Random(int s):v(s){}
    float operator()(){v+=0x9e3779b9u;return rnd(v);}
    float operator()(float a,float b){return mix(a,b,operator()());}
    int index(int n){return std::min(int(operator()()*n),n-1);}
};
inline V radial(float a){return {cosf(a),0,sinf(a)};}
inline float dist2(V a,V b){V d=a-b;return dot(d,d);}
} // namespace forest
