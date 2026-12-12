#pragma once
#include "dance.h"

namespace tenants {
// The crust carries a history of the outer whorl, lip, broken screw band,
// and the mounds squeezed out alongside them. It is a world-space height
// field. A cut can be re-rendered from any frame without a preceding pass.
struct Sediment {
    static constexpr int W=1040,H=474;
    static constexpr float scale=28,ox=18.5f,oz=10.625f;
    static constexpr int rate=24;
    Mask base,furrow,pressed,scratch,low,wide,height;
    int tick=0;
    bool ready=false;
    void init(){
        base=Mask(W,H);furrow=Mask(W,H);pressed=Mask(W,H);scratch=Mask(W,H);
        low=Mask(W,H);wide=Mask(W,H);height=Mask(W,H);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            float x=i/scale-ox,z=j/scale-oz;
            furrow(i,j)=honey::dent(x,z);
            base(i,j)=ground(x,z)+furrow(i,j);
        }
    }
    inline float at(float x,float z)const{
        float u=(x+ox)*scale,v=(z+oz)*scale;
        if(ready&&u>2&&v>2&&u<W-2&&v<H-2)return height.sample(u,v);
        return shelf(x,z);
    }
    void strike(Mask& out,const ShellPose&s,float weight)const{
        if(!s.visible||s.p.x<-20||s.p.x>21||s.p.z<-13.4f||s.p.z>9.2f||weight<.001f)return;
        V r=s.r()*s.D,u=s.u()*s.D,f=s.f()*s.D,y(r.y,u.y,f.y);
        float footprint=s.id?.083f+.009f*s.D:.076f;
        float inv=1.f/sq(footprint*scale);
        for(auto pt:skin(s.id)){
            float h=s.p.y+dot(pt,y);
            if(h>.075f)continue;
            V p=s.p+r*pt.x+u*pt.y+f*pt.z;
            float x=(p.x+ox)*scale,z=(p.z+oz)*scale;
            if(x<4||z<4||x>W-5||z>H-5)continue;
            float crush=(base.sample(x,z)-h)*weight;
            if(crush<=.0013f)continue;
            int ix=int(x+.5f),iz=int(z+.5f);
            crush=min(.138f,crush);
            for(int j=iz-3;j<=iz+3;j++)for(int i=ix-3;i<=ix+3;i++){
                float r2=(sq(i-x)+sq(j-z))*inv;
                if(r2>=1)continue;
                out(i,j)=max(out(i,j),crush*(1-r2));
            }
        }
    }
    void record(Mask& out,const Blocking&b,float s)const{
        for(auto&a:b.shells){
            if(a.id==5&&s<=41.47f)continue; // baked into the arriving furrow
            if(a.id==0&&s>23.915f&&s<26.01f)continue;
            float amount=a.id==5?ss(41.47f,41.811f,s):1.f;
            strike(out,a,amount);
        }
    }
    inline void box(const Mask&in,Mask&out,int radius){
        float inv=1.f/(radius*2+1);
        for(int j=0;j<H;++j){
            float sum=0;
            for(int i=0;i<radius;++i)sum+=in(i,j);
            for(int i=0;i<W;++i){
                if(i+radius<W)sum+=in(i+radius,j);
                if(i>radius)sum-=in(i-radius-1,j);
                scratch(i,j)=sum*inv;
            }
        }
        for(int j=0;j<H;++j){
            int h0=max(0,j-radius),h1=min(H-1,j+radius);
            for(int i=0;i<W;i++){
                float sum=0;
                for(int h=h0;h<=h1;h++)sum+=scratch(i,h);
                out(i,j)=sum*inv;
            }
        }
    }
    void prepare(const Blocking& b,float t){
        if(!base.w)init();
        int n=max(0,int(floorf((t-20)*rate+.00029f)));
        if(n<tick){tick=0;std::fill(pressed.a.begin(),pressed.a.end(),0);}
        while(tick<n){
            float s=20.f+(++tick)/float(rate);
            record(pressed,raw(s,false),s);
        }
        // The immediate mould contains both buried and still-seating points.
        // Repeated compression never excavates the surface anew.
        low=pressed;record(low,b,t);
        box(low,low,1);
        box(low,wide,5);
        for(int j=0;j<H;++j)for(int i=0;i<W;++i){
            int k=i+j*W;
            float pit=low[k],mound=max(0.f,wide[k]-pit*.82f);
            float lip=mound*(1.06f+.61f*(h(i,j,925)-.5f));
            height[k]=base[k]-.815f*pit+lip;
        }
        ready=true;
    }
    template<class Pressure> void print(Pressure& press)const{
        // The footing and the map of grains share one world sampling rate.
        constexpr int dx=int((Pressure::Ox-ox)*scale+.5f);
        constexpr int dz=int((Pressure::Oz-oz)*scale+.5f);
        for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
            int k=i+j*W;
            if(wide[k]<.00018f&&low[k]<.00018f&&abs(furrow[k])<.0001f)continue;
            V& v=press.imprint(i+dx,j+dz);
            auto q=[&](int a){return height[a]-base[a]+furrow[a];};
            float nx=(q(k-1)-q(k+1))*scale*.5f;
            float nz=(q(k-W)-q(k+W))*scale*.5f;
            v.x+=nx*.99f;v.y+=nz*.99f;
            v.z=clip(v.z+low[k]*2.61f-max(.0f,q(k))*.957f-3.8f*furrow[k],-.31f,.869f);
        }
    }
};
inline Sediment soil;
}
inline float beachHeight(float x,float z){return tenants::soil.at(x,z);}
