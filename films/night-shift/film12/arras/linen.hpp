#pragma once
#include "loom.hpp"

namespace arras {
inline float n2(unsigned k,float x,float y){
    int i=int(floor(x)),j=int(floor(y));
    float a=smooth(x-i),b=smooth(y-j);
    unsigned h=k+i+17597u*j;
    return lerp(lerp(wig(h),wig(h+1),a),lerp(wig(h+17597),wig(h+17598),a),b);
}
struct Cloth {
    // Macro geometry of a plain weave. The chart covers 384 ends, 384
    // picks. Alternating light and dark files describe the occlusions.
    static constexpr int N=1536,m=384;
    struct Yarn {float centre,r,col,light,extra;int index;};
    std::array<std::vector<float>,4> tables;
    static Yarn thread(int x,int y,unsigned k){
        float u=(x+.5f)/4,v=(y+.5f)/4;
        auto slip=[&](int a,int b){
            return wig(k+(((a+m)%m)*827u)+((b+m)%m)*13711u);
        };
        auto n=[&](int a,float b,int z){int i=int(floor(b));return lerp(slip(a,i%z),slip(a,(i+1)%z),smooth(b-i));};
        int index=int(floor(u));unsigned key=index*15123u+k;
        float shift=.082f*wig(key)+.048f*n(index,v/9.6f,40)+.052f*n(index/12,v/48,8);
        float q=(u-index-.5f)-shift;
        float r=.469f+.047f*wig(key+17)+.07f*n(index,v/4,96);
        float slub=std::pow(max(0.f,n(index,v/12,32)),10.f);
        r+=.094f*slub;float f=q/r;
        float shadow=clamp((1-abs(f))*3.1f+.15f);
        float shine=6.85f-9.7f*f*f-4.8f*f+wig(k+x*577u+y*79u)*3.6f;
        float fibre=4.7f*wig(key+220)+4.5f*n(index,v/16,24)+slub*14+3.1f*wig(x*31u+k);
        return {q,r,fibre,shine,shadow,index};
    }
    Cloth(){
        auto &raw=tables[0];raw.resize(N*N);
        for(int y=0;y<N;y++)for(int x=0;x<N;x++){
            Yarn u=thread(x,y,3913),v=thread(y,x,299);
            if((u.index+v.index)%2)std::swap(u,v);
            float a=u.light+u.col-5.f*sq(v.centre*2),b=v.light+v.col-12.f;
            float f=lerp(lerp(-47.f,b,v.extra),a,u.extra);
            raw[x+y*N]=f+wig((unsigned)(x+N*y))*3.45f;
        }
        for(int i=1;i<4;i++){
            auto &src=tables[i-1],&out=tables[i];int w=N>>i;out.resize(w*w);
            for(int j=0;j<w;j++)for(int x=0;x<w;x++){
                const float* r=src.data()+4*w*j+2*x;out[x+w*j]=(r[0]+r[1]+r[2*w]+r[2*w+1])*.25f;
            }
        }
    }
    static float sample(const float* data,int n,V p){
        float x=p.x-n*floor(p.x/n),y=p.y-n*floor(p.y/n);int i=int(x),j=int(y);
        if(i==n){i=0;x=0;}if(j==n){j=0;y=0;}
        int r=i==n-1?0:i+1,q=j==n-1?0:j+1;
        return lerp(lerp(data[j*n+i],data[j*n+r],x-i),lerp(data[q*n+i],data[q*n+r],x-i),y-j);
    }
    static C surface(float x,float y){
        float u=.36f*n2(46,x/1557,y/1819)+.43f*n2(93,x/547,y/816)+.16f*n2(155,x/172,y/391)+.05f*n2(719,x/69,y/123);
        float v=.61f*n2(291,x/113,y/132)+.26f*n2(212,x/97,y/71)+.13f*n2(718,x/31,y/32);
        float z=x+83*n2(91,x/823,y/1209)+8*n2(17,x/143,y/204);
        float folds=sin(z*.004f)*1.7f+sin(z*.017f)*1.33f;
        float crease=fract(z/1776+.275f)-.5f;
        folds+=7.3f*expf(-sq(crease/.026f))-8.7f*expf(-sq((crease+.021f)/.029f));
        float scars=std::pow(max(0.f,n2(93,x/287,y/182)),6.f)*10.f;
        float light=u*15.2f+v*5.1f+1.24f*folds-scars*1.66f;
        C c={227+light,211.5f+light*1.12f,176.8f+light*1.27f-u*12.f,0};
        c.w=n2(222,x/203,y/232)*2.1f+n2(333,x/41,y/79)*.76f;
        return c;
    }
    void ground(Frame& out,X lens)const{
        float scale=lens.scale();float lod=max(0.f,min(2.95f,-log2f(scale*.93f)));
        int mip=int(lod),n=N>>mip;float res=1.f/(1<<mip),blend=fract(lod);
        auto pix=tables[mip].data(),small=tables[mip+1].data();
        V a=lens.inverse({.5f,.5f}),dx=lens.inverse({1.5f,.5f})-a,dy=lens.inverse({.5f,1.5f})-a;
        // Resolve the inverse exactly from the orthogonal basis. At the far
        // end of the cloth the pixel difference of two inverses loses bits.
        float z=1/(scale*scale);dx={lens.u.x*z,lens.v.x*z};dy={lens.u.y*z,lens.v.y*z};
        constexpr int K=14;
        int nx=(out.W+K-1)/K+1,ny=(out.H+K-1)/K+1;std::vector<C> dyeMap(nx*ny);
        for(int i=0;i<ny;i++)for(int j=0;j<nx;j++){
            V p=a+dy*float(i*K)+dx*float(j*K);
            dyeMap[i*nx+j]=surface(p.x,p.y);
        }
        for(int y=0;y<out.H;y++){
            V origin=a+dy*y;float fy=float(y%K)/K;
            C *c=out.pix.data()+size_t(y)*out.W,*t=dyeMap.data()+y/K*nx;
            float glare=std::pow(abs((y+.5f)/out.H-.47f)*2,2.f);
            for(int xs=0;xs<out.W;xs+=K,t++){
                C d0=mix(t[0],t[nx],fy),dd=(mix(t[1],t[nx+1],fy)-d0)*(1.f/K);
                int last=min(xs+K,out.W);
                for(int x=xs;x<last;x++,d0+=dd,c++){
                    V p=origin+dx*x;
                    V q=(p+V{d0.w*.75f,d0.w})*res;
                    float u=lerp(sample(pix,n,q),sample(small,n>>1,q*.5f),blend);
                    float e=sq((x+.5f)*2/out.W-1);
                    float fall=3.6f*glare+3.2f*e+4.9f*e*glare;
                    *c=d0+(u*1.27f-fall);c->w=0;
                }
            }
        }
    }
};
} // namespace arras
