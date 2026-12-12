#pragma once
#include "board.h"
#include "../negative.h"
namespace quay {
inline void pairOnSet(Stage& g,const Pair& p,float t){
    food(g,t,p);
    Wardrobe(g,p.adult).dress();Wardrobe(g,p.little).dress();
}
// The camera on the boat chases two running bodies. A depth-only shutter
// would blur their legs as if they were attached to the planks. Expose the
// actual changing geometry over exactly the bay camera's open interval.
// At each instant we use a small off-axis window of the same gate.
struct Transfer{
    V rgb=0,back=0;
    float alpha=0,z=FAR,shore=FAR;
};
struct Catch{
    int left=0,top=0,width=0,height=0;
    vector<Transfer> film;
    bool empty()const{return !width;}
    Catch(const Stage& g,const Pair& p){
        if(g.s>62.65f)return;
        float x0=g.w,y0=g.h,x1=0,y1=0;
        auto add=[&](V point,float r){
            V q=g.cam.project(point);
            float k=(r+.169f)*g.cam.F/max(.2f,q.z-r)+2.4f;
            x0=min(x0,q.x-k);x1=max(x1,q.x+k);y0=min(y0,q.y-k);y1=max(y1,q.y+k);
        };
        for(auto*actor:{&p.adult,&p.little}){
            add(actor->head.p,.34f);add(actor->hip.p,.692f);
            for(int j=0;j<2;j++){
                add(actor->shoe[j].toe,.29f);add(actor->hand[j],.27f);add(actor->elbow[j],.218f);
            }
        }
        add(hamper(g.s-57,p).frame.p,.53f);
        if(g.s>58){add(at(.632f,.061f,2.63f),.328f);add(at(.74f,.061f,3.63f),.298f);}
        left=max(0,int(floorf(x0)));top=max(0,int(floorf(y0)));
        int right=min(g.w,int(ceilf(x1))),bottom=min(g.h,int(ceilf(y1)));
        if(right<=left||bottom<=top)return;
        width=right-left;height=bottom-top;
        film.resize(width*height);
    }
    template<class F> void each(Frame&f,F fn){
        if(empty())return;
        for(int y=0;y<height;y++)for(int x=0;x<width;x++){
            Transfer& p=film[x+width*y];
            if(p.alpha<=0.f)continue;
            int k=x+left+f.w*(y+top);fn(k,p,x+left,y+top);
        }
    }
    void expose(Frame& f,const Stage& g,const Weather& sky,int aa){
        if(empty())return;
        int count=aa>1?7:3;
        float weight=1.f/count;
        for(int i=0;i<count;i++){
            float k=.378f*((i+.5f)*weight-.5f);
            float dt=k/24.f,s=g.s+dt,n=g.t+k/191.f;
            Camera c=camera(RUN,g.w,g.h,s,n);
            c.w=width;c.h=height;c.cx-=left;c.cy-=top;
            // A stratum of each pixel across the shutter. Sample pairs
            // straddle the optical centre so footfalls retain their time.
            c.cx+=((i*4)%count+.5f)/count-.5f;
            c.cy+=((i*2)%count+.5f)/count-.5f;
            Stage players(c,s,RUN,n,43000);
            auto cast=family(s-57.f);
            pairOnSet(players,cast,s-57.f);
            Raster sample(c);sample.draw(players);
            baylight::Surface shade(players,sky,sample);
            for(int y=0;y<height;y++)for(int x=0;x<width;x++){
                auto hit=sample.image(x,y);if(!hit.id)continue;
                float z=1.f/hit.iz;
                V r=c.ray(x+.5f,y+.5f);
                V p=c.p+r*z;
                V c0=g.cam.project(p);
                float ztest=f.z.at(int(c0.x),int(c0.y));
                if(c0.z>ztest+.006f)continue;
                V colour=shade.surface(players.faces[hit.id-1],p,hit.u*z,hit.v*z,-un(r),z,z/c.F,x,y);
                auto& sum=film[x+y*width];
                sum.rgb+=colour*weight;sum.alpha+=weight;
                sum.z=min(sum.z,c0.z);
            }
        }
        // The water reflection sees the same people who cast the shadows.
        each(f,[&](int k,Transfer&p,int,int){
            p.back=f.color[k];p.shore=f.z[k];
            f.color[k]=p.rgb+p.back*(1-p.alpha);f.z[k]=p.z;
        });
    }
    void afterSea(Frame& f){
        each(f,[&](int k,Transfer&p,int,int){
            if(f.z[k]<p.z-.0002f){p.alpha=0;return;}
            f.color[k]=p.back;f.z[k]=p.shore;
        });
    }
    void print(widescreen::Plate& p){
        if(empty()){p.write();return;}
        Timer timer;
        auto& f=p.f;auto& g=p.g;auto& w=p.w;
        p.shutter();
        each(f,[&](int i,Transfer& ink,int x,int y){
            V ray=g.cam.ray(x+.5f,y+.5f);
            float distance=len(ray)*ink.z;
            V light=w.path(ink.rgb/ink.alpha,distance,un(ray));
            // Shadows and aerial perspective are resolved above.
            // The ash ceiling is kilometres beyond the pair on the pier.
            f.color[i]=mix(f.color[i],light,ink.alpha);
            if(ink.alpha>.287f)f.z[i]=ink.z;
        });
        if(!getenv("BAY_SHARP"))glasshouse::focus(f,g.cam);
        timer.mark("lens");
        glow(f.color,.038f);
        vector<unsigned char> data(size_t(g.w)*g.h*3);
        for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
            int k=x+g.w*y;
            float dx=(x+.5f-g.w*.5f)/g.w,dy=(y+.5f-g.h*.5f)/g.w;
            V c=f.color[k]*(1-.399f*(dx*dx+dy*dy));
            V hue=(c-V(luma(c)))*.064f;c+=hue;
            float a=(h(x,y,1091)-.5f)*.871f;
            data[3*k]=p.print(c.x,a);data[3*k+1]=p.print(c.y,a);data[3*k+2]=p.print(c.z,a);
        }
        timer.mark("copy");
        if(fwrite(data.data(),1,data.size(),stdout)!=data.size())std::exit(1);
    }
};
}
