#pragma once
#include "emulsion.h"
#include "decapod.h"
namespace gill {
struct Trace{
    V sum;float count=0;
    void mark(V p){sum+=p;count+=1;}
    V position()const{return sum/max(1.f,count);}
};
// The two additional shutter poses contain only landmark centroids. They
// never generate a colour, a normal map, or another full raster.
struct Pilot{
    struct Dummy{V f;void put(V,float,V,float){}} lamp;
    vector<Trace> mark;
    Pilot():mark(65536){}
    void cord(V a,float,V b,float,uint32_t id,float,float,bool){mark[id>>16].mark(.5f*(a+b));}
    void point(V p,float,uint32_t id,bool){mark[id>>16].mark(p);}
    void oval(V p,V,V,V,uint32_t id,int,int,bool){mark[id>>16].mark(p);}
    Vertex vertex(V p,V n,float u,float v)const{return {p,n,u,v};}
    void quad(Vertex a,Vertex,Vertex c,Vertex,uint32_t id){mark[id>>16].mark(.5f*(a.p+c.p));}
};
struct Speed{
    float x=0,y=0;
    float q()const{return x*x+y*y;}
};
struct Motion{
    const Glass& g;
    const Calcite& rock;
    float half;
    Camera open,close;
    vector<Speed> arms,ribbon,fronds;
    vector<unsigned char> registered;
    Motion(const Glass& stage,const Calcite& b):g(stage),rock(b),
        arms(g.q.shot==DRIFT?65536:0),ribbon(65536),fronds(65536),registered(65536){
        Take t0=g.q,t1=g.q;
        half=(g.q.shot==BREATHE?.00548f:g.q.shot==BLOOM?.00824f:.0058f-.00214f*bump(138.39f,138.575f,138.949f,g.q.s));
        float time=g.q.shot==BLOOM?10.f:g.q.shot==BREATHE?12.f:9.f;
        t0.s-=half;t1.s+=half;t0.t-=half/time;t1.t+=half/time;
        open=photograph(t0,rock);close=photograph(t1,rock);
        if(g.q.shot==DRIFT){
            Scuttle start(t0.s-132,rock),end(t1.s-132,rock);Pilot from,to;from.lamp.f=to.lamp.f=g.lamp.f;
            Shrimp<Pilot>(from,start).build();Shrimp<Pilot>(to,end).build();
            for(int i=0;i<65536;++i)if(from.mark[i].count&&to.mark[i].count)
                arms[i]=displace(from.mark[i].position(),to.mark[i].position());
        }
        for(const auto& p:landscape()){
            V pt=rock.floor(p.v,p.u)+Y*p.stem;
            if(!g.c.visible(pt,p.crown+2)||g.c.depth(pt)>g.c.focus+19.f)continue;
            Organism a(p,rock,t0.s),b(p,rock,t1.s);
            int code=hash(p.id+671149u)&65535u;
            ribbon[code]=displace(a.axis(.73f),b.axis(.73f));registered[code]|=1;
            code=hash(p.id+40139u)&65535u;
            ribbon[code]=displace(a.axis(.37f),b.axis(.37f));registered[code]|=1;
            for(int j=0;j<4;j++){
                Palp aa(a,j),bb(b,j);
                if(!g.c.visible(aa.at(.5f),aa.L*.61f+.97f))continue;
                int k=hash(aa.serial+27591u)&65535u;
                ribbon[k]=displace(aa.at(.563f),bb.at(.563f));
                registered[k]|=1;
                int count=aa.count();
                for(int i=0;i<count;++i){
                    float u=(i+.53f)/count;
                    V a0=aa.at(u),b0=bb.at(u);
                    if(!g.c.visible(a0,1.34f))continue;
                    bool individual=g.q.shot==BREATHE&&length(a0-g.c.look)<5.f;
                    Speed local=displace(a0,b0);
                    for(int side:{-1,1}){
                        int h=hash(unsigned(aa.serial*127+2*i+(side+1)/2))&65535u;
                        if(individual)fronds[h]=displace(aa.leaf(side,i).at(.597f),bb.leaf(side,i).at(.597f));
                        else fronds[h]=local;
                        registered[h]|=2;
                    }
                }
            }
        }
    }
    Speed displace(V p,V q)const{
        V d=close.project(q)-open.project(p);
        return {d.x,d.y};
    }
    Speed motion(int x,int y)const{
        int k=x+y*g.q.w;
        const Hit& near=g.hits[k].a;
        const Hit& a=near.z<g.bed[k].z?near:g.bed[k];
        if(a.id==0)return {};
        Skin kind=a.skin();int id=a.id>>16;
        if(!arms.empty()&&((kind>=CHITIN&&kind<=BRISTLE)||kind==VENTRAL||kind==BRANCHIA||kind==PLEOPOD||kind==GUT))return arms[id];
        if((kind==PINNA||kind==LAMELLA)&&(registered[id]&2))return fronds[id];
        if((kind==SPINE||kind==SHEATH||kind==STEM)&&(registered[id]&1))return ribbon[id];
        V p=g.c.eye+g.c.ray(x+.5f,y+.5f)*a.z;
        if(kind==DUST){
            V v=drift(p,g.q.s)*((g.q.shot==BREATHE?.561f:1.76f)*half);
            if(g.q.s>138.49f)v+=tailWake(p,g.q.s)*(3.16f*half);
            return displace(p-v,p+v);
        }
        if(kind==CILIUM||kind==EGGDUCT||kind==COLLAR)return {};
        return displace(p,p);
    }
    V sample(const vector<V>& photo,float x,float y)const{
        int w=g.q.w,h=g.q.h;
        x=clip(x,0.f,w-1.001f);y=clip(y,0.f,h-1.001f);
        int i=(int)x,j=(int)y;
        auto r=&photo[i+w*j];
        return mix(mix(r[0],r[1],x-i),mix(r[w],r[w+1],x-i),y-j);
    }
    void sweep(vector<V>& image){
        int w=g.q.w,h=g.q.h;
        if(w<2||h<2)return;
        float cap=std::max(4.f,w*.0161f);
        vector<V> copy=image;
        // A motion footprint extends on both sides of the centre-time
        // silhouette. Estimate this penumbra only where the quick tail
        // stroke or a reaching leg passes a more distant immobile surface.
        constexpr int tile=7;
        int tw=(w+tile-1)/tile,th=(h+tile-1)/tile;
        vector<Speed> fastest(tw*th);
        bool animal=g.q.shot==DRIFT;
        if(animal){
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                auto k=y*w+x;
                const Hit& a=g.hits[k].a;
                if(!a.id||a.z>g.bed[k].z)continue;
                Skin kind=a.skin();
                if((kind>=CHITIN&&kind<=BRISTLE)||kind==VENTRAL||kind==BRANCHIA||kind==PLEOPOD){
                    Speed v=arms[a.id>>16];
                    Speed& p=fastest[(y/tile)*tw+x/tile];if(v.q()>p.q())p=v;
                }
            }
            auto seed=fastest;
            for(int y=0;y<th;y++)for(int x=0;x<tw;x++){
                Speed& here=fastest[y*tw+x];
                for(int j=max(0,y-2);j<=min(y+2,th-1);j++)for(int i=max(0,x-2);i<=min(x+2,tw-1);i++){
                    Speed v=seed[j*tw+i];
                    if(v.q()<=here.q()||v.q()<.169f)continue;
                    if(v.q()>sq(tile*(max(abs(j-y),abs(i-x))-1)*1.46f))here=v;
                }
            }
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int k=y*w+x;Speed v=motion(x,y);
            if(animal){
                Speed q=fastest[(y/tile)*tw+x/tile];float r=q.q();
                if(r>.53f&&r>v.q()*1.07f){
                    float m=ss(1.01f,4.24f,r/(v.q()+.094f))*.916f;
                    v={mix(v.x,q.x,m),mix(v.y,q.y,m)};
                }
            }
            float r2=v.q();
            if(r2<.214f)continue;
            float r=sqrtf(r2);if(r>cap){v.x*=cap/r;v.y*=cap/r;r=cap;}
            int count=min(23,max(3,(int)ceilf(.94f*r)+1));
            float step=1.f/count;
            V sum;
            for(int i=0;i<count;++i){
                float s=(i+.5f)*step-.5f;
                sum+=sample(copy,x+v.x*s,y+v.y*s);
            }
            image[k]=sum*step;
        }
    }
};
} // gill
