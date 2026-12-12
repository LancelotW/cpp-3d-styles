#pragma once
#include "../api.h"

namespace littoral {
// A torch can subtend less than a texel in the reflected plate. Keep an
// angular footprint for visible wicks and windows as well. Their energy
// and extinction come from the same fixtures as the town's lighting.
struct Lamps {
    struct Candle{V p,c;};
    static constexpr int columns=25;
    vector<vector<Candle>> bins;
    Lamps(const Stage&g,const Frame&f){
        if((g.shot!=SURGE&&g.shot!=RUN)||g.lights.empty())return;
        int count=(g.w+columns-1)/columns;
        bins.resize(count);
        float F=g.cam.F;
        for(const auto&lamp:g.lights){
            if(lamp.p.y>38.f||lamp.p.y<.12f)continue;
            V q=g.cam.project(lamp.p);
            if(q.z<.52f||q.z>371)continue;
            if(q.x<-6||q.y<-6||q.x>g.w+6||q.y>g.h+6)continue;
            bool torch=lamp.radius>.01f;
            float score=0;
            int i=int(q.x),j=int(q.y);
            for(int k=-2;k<=2;k++)for(int l=-2;l<=2;l++){
                V sample=f.color.at(i+k,j+l);float d=f.z.at(i+k,j+l);
                if(d<q.z-2.15f)continue;
                score=max(score,(sample.x-sample.z)*ss(16.f,2.f,abs(d-q.z)));
            }
            float see=ss(.004f,.068f,score);
            if(see<.0001f)continue;
            float fall=ss(327.f,107.f,q.z);
            V c=lamp.c*(see*fall*(torch?.055f:.0151f));
            if(peak(c)<.002f)continue;
            float spread=F*(torch?.031f:.022f);
            int a=max(0,int((q.x-spread)/columns)),b=min(count-1,int((q.x+spread)/columns));
            for(int k=a;k<=b;k++)bins[k].push_back({lamp.p,c});
        }
    }
    inline V light(int x,V pos,V normal,V ray,float footprint)const{
        if(bins.empty())return 0;
        V glow;
        float variance=.000524f+.00039f*sat(footprint*4.f);
        float scale=.5f/variance;
        for(const Candle&l:bins[x/columns]){
            V v=l.p-pos;
            V dir=un(v);if(dir.y<0||dir.y>.81f)continue;
            V h=un(dir-ray);
            float t=len2(h-normal)*scale;
            if(t>7.f)continue;
            float filt=2.57f/(2.57f+max(0.f,t-.5f));
            glow+=l.c*(expf(-t)*filt);
        }
        return glow;
    }
};

// A finite shutter resolves a short piece of the travelling highlight.
// Integrate inside the water mask only, so the lower edge of a hull or
// the silhouette of a wet boulder always remains a hard boundary.
template<class Raster>inline void integrate(Frame&f,const Raster&r,int shot){
    if(r.top>=f.h)return;
    int w=f.w;
    vector<V> last(w),now(w);
    float x=shot==COAST?.154f:shot==SURGE?.158f:.142f;
    float y=shot==COAST?.081f:.075f;
    for(int j=r.top;j<f.h;j++){
        const auto*row=&r.pool(0,j-r.top);
        const V*src=&f.color(0,j);
        std::copy(src,src+w,now.data());
        for(int i=1;i<w-1;i++){
            if(row[i].z>=FAR-.1f||f.z(i,j)!=row[i].z)continue;
            V c=now[i];
            V a=row[i-1].z>=FAR-.1f?c:now[i-1];
            V b=row[i+1].z>=FAR-.1f?c:now[i+1];
            V d=j==r.top||row[i-w].z>=FAR-.1f?c:last[i];
            V e=j+1>=f.h||row[i+w].z>=FAR-.1f?c:src[i+w];
            f.color(i,j)=c*(1-2*(x+y))+(a+b)*x+(d+e)*y;
        }
        last.swap(now);
    }
}
}
