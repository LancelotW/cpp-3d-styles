#pragma once
#include "../camera.h"
#include "rig.h"

namespace littoral {

// The camera and foredeck move together. The free edge of the cloth can
// cross a hundred pixels during one frame. Project it at the two ends of
// a short exposure, including the roll of the vessel and the lens.
struct Hoist {
    static constexpr int step=3;
    static constexpr float shutter=.00693f;
    using Canvas=Rigging::Canvas;
    struct Position {V p,velocity;};
    struct Instant {
        Stage stage;
        Fleet fleet;
        Canvas sail;
        Instant(const Stage&g,float dt):
            stage(camera(COAST,g.w,g.h,g.s+dt,g.t+dt*24.f/191),
                  g.s+dt,COAST,g.t+dt*24.f/191,0),
            fleet(stage),sail(fleet.ships.front(),g.s+dt){}
        V project(V q)const{return stage.cam.project(sail.b.to(q));}
        V at(float u,float v)const{
            float x=sat(u),y=sat(v);
            V p=sail.at(x,y);
            if(u!=x)p+=sail.e*((u-x)*sail.W);
            if(v!=y)p-=Y*((v-y)*sail.H);
            return project(p);
        }
        V sheet(float k,int line)const{
            const auto&b=sail.b;
            float q=-.695f;
            V fast(-b.beam(q)*(.053f+.957f*sinf(1.687f)),b.gun(q),.5f*b.L*q);
            V a=sail.at(0,1);
            float taut=.153f+.11f*sail.takeup;
            if(line){a-=Y*.153f;fast+=Z*.139f;taut*=1.082f;}
            float whip=.116f*(1.f-sail.trim)*sinf(8.76f*stage.s);
            return project(mix(a,fast,k)-V(whip,taut,0)*(4*k*(1-k)));
        }
    };
    const Stage&g;
    Instant first,now,last;
    Image<V> mask;
    float weight;
    Hoist(const Stage&g):g(g),first(g,-shutter),now(g,0),last(g,shutter),
        mask((g.w+step-1)/step,(g.h+step-1)/step),
        weight(ss(7.37f,7.83f,g.s)*ss(9.52f,9.06f,g.s)){}
    Position projected(V a,V b,V d)const{
        V delta=(d-a)*.5f;
        float len2=delta.x*delta.x+delta.y*delta.y;
        float cap=g.w*.00641f;
        if(len2>cap*cap)delta*=cap/sqrtf(len2);
        return {b/float(step),V(delta.x,delta.y,b.z)};
    }
    void save(int x,int y,V target){
        V&v=mask(x,y);
        if(v.z==0.f||v.z>target.z)v=target;
    }
    void tri(Position a,Position b,Position d){
        V e=b.p-a.p,f=d.p-a.p;
        float den=e.x*f.y-f.x*e.y;
        if(abs(den)<1.e-6f||min(a.p.z,min(b.p.z,d.p.z))<.1f)return;
        int x0=max(0,int(floorf(min(a.p.x,min(b.p.x,d.p.x)))));
        int x1=min(mask.w-1,int(max(a.p.x,max(b.p.x,d.p.x))));
        int y0=max(0,int(floorf(min(a.p.y,min(b.p.y,d.p.y)))));
        int y1=min(mask.h-1,int(max(a.p.y,max(b.p.y,d.p.y))));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float dx=x+.5f-a.p.x,dy=y+.5f-a.p.y;
            float u=(dx*f.y-dy*f.x)/den,v=(dy*e.x-dx*e.y)/den;
            if(u<-.0002f||v<-.0002f||u+v>1.0002f)continue;
            save(x,y,a.velocity*(1-u-v)+b.velocity*u+d.velocity*v);
        }
    }
    void motion(){
        constexpr int n=68,m=32;
        Position prev[n+3];
        for(int j=6;j<=m+1;j++){
            Position left,corner;
            float v=j/float(m);
            for(int i=-1;i<=n+1;i++){
                float u=i/float(n);
                Position q=projected(first.at(u,v),now.at(u,v),last.at(u,v));
                if(j>6&&i>=0){
                    tri(corner,prev[i+1],q);tri(corner,q,left);
                }
                corner=prev[i+1];prev[i+1]=q;left=q;
            }
        }
        // The block and the paired running parts below it move with
        // the clew. The speed falls almost to zero at the fixed end.
        for(int k:{0,1})for(int i=0;i<=114;i++){
            float t=i/114.f;
            V a=first.sheet(t,k),q=now.sheet(t,k),d=last.sheet(t,k);
            if(min(a.z,min(q.z,d.z))<.36f)continue;
            Position p=projected(a,q,d);
            float r=(i<3?.193f:.076f)*g.cam.F/(q.z*step)+1.f;
            if(p.p.x<-r||p.p.x>mask.w+r||p.p.y<-r||p.p.y>mask.h+r)continue;
            int x0=max(0,int(p.p.x-r)),x1=min(mask.w-1,int(p.p.x+r));
            int y0=max(0,int(p.p.y-r)),y1=min(mask.h-1,int(p.p.y+r));
            for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
                if(sq(x+.5f-p.p.x)+sq(y+.5f-p.p.y)>r*r)continue;
                save(x,y,p.velocity);
            }
        }
    }
    void apply(Frame&f){
        motion();
        Pic src=f.color;
        for(int j=0;j<mask.h;j++)for(int i=0;i<mask.w;i++){
            V v=mask(i,j);
            if(v.z<=.001f)continue;
            float speed=sqrtf(v.x*v.x+v.y*v.y);
            float exposure=weight*ss(.34f,1.43f,speed);
            if(exposure<.01f)continue;
            int count=max(1,min(8,int(ceilf(speed*.787f))));
            int x1=min(g.w,step*(i+1)),y1=min(g.h,step*(j+1));
            float gain=exposure*.936f/(2*count+1);
            for(int y=j*step;y<y1;y++)for(int x=i*step;x<x1;x++){
                float z=f.z(x,y);
                if(z<v.z-.167f)continue;
                bool cloth=z<v.z+.21f;
                V center=src(x,y),delta;
                for(int k=-count;k<=count;k++)if(k){
                    float a=k/(count+.27f);
                    float p=x+v.x*a,q=y+v.y*a;
                    float d=f.z.at(int(p+.5f),int(q+.5f));
                    if(d<v.z-.196f||(!cloth&&d>v.z+.251f))continue;
                    delta+=src.sample(p,q)-center;
                }
                f.color(x,y)=center+delta*gain;
            }
        }
    }
};
inline void liftShutter(Frame&f,const Stage&g){
    if(g.shot==COAST&&g.s>7.37f&&g.s<9.52f)Hoist(g).apply(f);
}
}
