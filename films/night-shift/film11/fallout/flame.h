#pragma once
#include "loaf.h"
#include "image.h"
namespace pompeii {
// The turbulent pressure field is sampled continuously in three dimensions.
struct Turbulence {
    static constexpr int dim=64;
    vector<float> field;
    Turbulence():field(dim*dim*dim){
        for(int i=0;i<int(field.size());i++)field[i]=(hash(i*0xbaae34b9u+1947)>>8)*5.96046448e-8f;
    }
    float operator()(float x,float y,float z)const{
        int i=int(floorf(x)),j=int(floorf(y)),k=int(floorf(z));
        float a=x-i,b=y-j,c=z-k;a*=a*(3-2*a);b*=b*(3-2*b);c*=c*(3-2*c);
        constexpr int mask=dim-1;
        int u=i&mask,v=(i+1)&mask,m=(j&mask)*dim,n=((j+1)&mask)*dim;
        auto slice=[&](int z){
            const float*p=field.data()+(z&mask)*(dim*dim);
            return lerp(lerp(p[m+u],p[m+v],a),lerp(p[n+u],p[n+v],a),b);
        };
        return lerp(slice(k),slice(k+1),c);
    }
    float operator()(V p)const{return (*this)(p.x,p.y,p.z);}
};
inline const Turbulence& ovenFlow(){static const Turbulence n;return n;}
struct Haze{
    int w,h;vector<V>q;
    Haze(int w,int h):w(w),h(h),q(w*h){}
    V operator()(float u,float v)const{
        float x=min(w-1.002f,max(0.f,u)),y=min(h-1.002f,max(0.f,v));
        int i=int(x),j=int(y);float a=x-i,b=y-j;
        const auto*r=q.data()+i+j*w;
        return mix(mix(r[0],r[1],a),mix(r[w],r[w+1],a),b);
    }
};
}
