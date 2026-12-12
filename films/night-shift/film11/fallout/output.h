#pragma once
#include "image.h"
namespace pompeii {
inline void focus(Image&b,const Camera&c,const Lens&l){
    int w=b.w,h=b.h;float aperture=c.aperture*l.f;
    vector<float>r(w*h);vector<V>out(w*h);float maxR=min(78.f,.042f*w);
    for(int i=0;i<w*h;i++)r[i]=min(maxR,abs(b.z[i]-1.f/c.focus)*aperture);
    struct Add {V s;float k;void add(V u,float v){s+=u;k+=v;}};
    vector<Add>a(max(w,h)+3);
    for(int pass=0;pass<3;pass++){
        int dx=pass==2?-1:1,dy=pass==0?0:1,step=dx+dy*w;
        auto sweep=[&](int x,int y){
            int length=min(dx>0?w-x:x+1,dy>0?h-y:w);
            if(length<=0)return;
            std::fill(a.begin(),a.begin()+length+1,Add{{},0});
            int start=x+y*w;
            for(int j=0,i=start;j<length;j++,i+=step){
                float f=r[i]*(pass?.451f:.512f);
                int k=int(f);float sub=f-k;
                int left=max(0,j-k),right=min(length,j+k+1);
                float wt=1.f/(1+2*f);V v=b.l[i]*wt;
                a[left].add(v,wt);a[right].add(-v,-wt);
                if(left>0){a[left-1].add(v*sub,wt*sub);a[left].add(-v*sub,-wt*sub);}
                if(right<length){a[right].add(v*sub,wt*sub);a[right+1].add(-v*sub,-wt*sub);}
            }
            Add sum{};
            for(int j=0,i=start;j<length;j++,i+=step){sum.add(a[j].s,a[j].k);out[i]=sum.s/max(sum.k,1e-6f);}
        };
        if(pass){for(int x=0;x<w;x++)sweep(x,0);for(int y=1;y<h;y++)sweep(dx>0?0:w-1,y);}
        else for(int y=0;y<h;y++)sweep(0,y);
        out.swap(b.l);
    }
}
struct Curve{
    static constexpr int n=65536;
    float c[n];
    Curve(){for(int i=0;i<n;i++){float v=i*(12.f/n);c[i]=2.8f+267.f*powf(v/(.725f+v),.586f);}}
    unsigned char operator()(float v)const{
        float x=max(0.f,min(n-1.004f,v*(n/12.f)));int i=int(x);
        return static_cast<unsigned char>(max(0.f,min(255.f,.5f+lerp(c[i],c[i+1],x-i))));
    }
};
inline const Curve curve;
inline void output(const Image&img,int w,int h){
    vector<unsigned char> line(w*3);float kx=float(img.w)/w,ky=float(img.h)/h;
    for(int y=0;y<h;y++){
        for(int x=0;x<w;x++){
            float u=kx*(x+.5f)-.5f,v=ky*(y+.5f)-.5f;
            float d=sq((u-img.w*.5f)/img.w)+sq((v-img.h*.5f)/img.w);
            V p=.404f*img.sample(u,v);
            p+=.149f*(img.sample(u-kx*.373f,v+ky*.193f)+img.sample(u+kx*.373f,v-ky*.193f)+
                       img.sample(u-kx*.193f,v-ky*.373f)+img.sample(u+kx*.193f,v+ky*.373f));
            p*=1-.512f*d;
            line[3*x]=curve(p.x);line[3*x+1]=curve(p.y);line[3*x+2]=curve(p.z);
        }
        if(fwrite(line.data(),1,line.size(),stdout)!=line.size())std::exit(9);
    }
}
}
