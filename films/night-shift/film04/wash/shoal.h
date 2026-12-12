#pragma once
#include "location.h"
#include "front.h"
namespace littoral {
// Look straight up through the collapsing run. The outline to displace
// water round is the footprint of the wetted spiral, including the two
// little separated islands of contact either side of its open throat.
struct Shoal {
    static constexpr int side=224;
    static constexpr float pitch=.051f;
    static constexpr float scale=1.f/pitch;
    float x0,z0;
    bool active=false;
    Mask dist{side,side},head{side,side},churn{side,side}, low{side,side}, spread{side,side};
    V centre,linear,spin;
    float sec=0;
    inline V coord(V p)const{return {(p.x-x0)*scale,0,(p.z-z0)*scale};}
    inline V local(int i,int j)const{return {x0+i*pitch,0,z0+j*pitch};}
    inline float distance(V p)const{
        if(!active)return 24;
        V q=coord(p);if(q.x<2||q.z<2||q.x>side-3||q.z>side-3)return 24;
        return dist.sample(q.x,q.z);
    }
    // Hemispherical sky lost beneath this part of the bowl. Estimate the
    // radii of its near umbra and the wider penumbra separately for every
    // exposure, relative to the local wave, not the zero of the world.
    inline float sky(V p)const{
        if(!active)return 1;
        V q=coord(p);
        if(q.x<2||q.z<2||q.x>side-3||q.z>side-3)return 1;
        float a=low.sample(q.x,q.z),b=spread.sample(q.x,q.z);
        return max(.041f,1.f-a*.574f-b*.396f);
    }
    inline V contact(V p)const{
        if(!active)return V(0);
        V q=coord(p);
        if(q.x<2||q.z<2||q.x>side-3||q.z>side-3)return V(0);
        return {head.sample(q.x,q.z),churn.sample(q.x,q.z),dist.sample(q.x,q.z)};
    }
    void transform(Mask&d){
        for(int j=1;j<side-1;j++)for(int i=1;i<side-1;i++){
            int k=i+j*side;
            d[k]=min(d[k],min(min(d[k-1],d[k-side])+pitch,min(d[k-side-1],d[k-side+1])+pitch*1.4142136f));
        }
        for(int j=side-2;j>0;j--)for(int i=side-2;i>0;i--){
            int k=i+j*side;
            d[k]=min(d[k],min(min(d[k+1],d[k+side])+pitch,min(d[k+side+1],d[k+side-1])+pitch*1.4142136f));
        }
    }
    void setup(const Stage&g,int start){
        sec=g.s;
        active=sec>15.26f&&sec<19.92f&&start<g.faces.size();
        if(!active)return;
        auto state=honey::ride().drop(sec);
        centre=state.p;linear=state.v;spin=state.w;
        Stage vessel(g.cam,g.s);
        for(int i=start;i<g.faces.size();i++){
            auto &t=g.faces[i];
            if(t.m.k==SHELL||t.m.k==NACRE)vessel.faces.push_back(t);
        }
        SunMap keel;
        keel.init(centre,-Y,pitch*side,side,vessel);
        x0=keel.origin.x-(side*.5f-.5f)*pitch;
        z0=keel.origin.z-(side*.5f-.5f)*pitch;
        Mask outside(side,side),inside(side,side);
        for(int j=0;j<side;j++)for(int i=0;i<side;i++){
            V p=local(i,j);
            float under=keel.origin.y-keel.z(j,side-1-i);
            float h=water(p.x,p.z).h+front.roller(p.x,p.z).h;
            float gap=under-ground(p.x,p.z)-h;
            bool solid=gap<.012f;
            int k=i+j*side;
            low[k]=ss(.267f,-.008f,gap);
            spread[k]=ss(1.36f,.047f,gap);
            outside[k]=solid?0.f:8.f;
            inside[k]=solid?8.f:0.f;
        }
        Footing diffuse;
        diffuse.diffuse(low,2);
        diffuse.diffuse(spread,5);
        diffuse.diffuse(spread,4);
        transform(inside);transform(outside);
        for(int k=0;k<side*side;k++)dist[k]=outside[k]-inside[k];
        // Smooth the chamfer metric before taking its gradient. A small
        // capillary rim hugs the shell even where the relative speed is zero.
        for(int n=0;n<3;n++){
            for(int j=1;j<side-1;j++)for(int i=1;i<side-1;i++){
                int k=i+j*side;
                outside[k]=(dist[k]*2+dist[k+1]+dist[k-1]+dist[k-side]+dist[k+side])*(1.f/6);
            }
            for(int j=1;j<side-1;j++)for(int i=1;i<side-1;i++)dist(i,j)=outside(i,j);
        }
        float slam=gaussian((sec-16.451f)/.143f)+.64f*gaussian((sec-18.161f)/.129f);
        for(int j=2;j<side-2;j++)for(int i=2;i<side-2;i++){
            int k=i+j*side;float d=dist[k];head[k]=churn[k]=0;
            if(abs(d)>2.f)continue;
            V n=un(V(dist[k+2]-dist[k-2],0,dist[k+2*side]-dist[k-2*side]));
            V p=local(i,j);Film q=water(p.x,p.z);p.y=q.h+front.roller(p.x,p.z).h;
            V rel=linear+cross(spin,p-centre)-V(q.u,0,q.v);
            float speed=max(0.f,dot(rel,n)),shear=abs(dot(cross(n,Y),rel));
            float bow=ss(.33f,31.f,speed),bubbles=ss(3.f,31.f,shear);
            float squeeze=.87f*ss(.73f,36.f,-rel.y)+.45f*slam;
            float damp=ss(.002f,.091f,q.h),mass=ss(.018f,.71f,q.h);
            float scale=.46f+.73f*mass;
            float ruffle=fb(.976f*p.x,.975f*p.z,877);
            float cap=.064f*gaussian(d/.197f);
            float swell=sq(bow)*.69f+.38f*squeeze+.112f*bubbles;
            float curl=swell*gaussian((d-.175f*bow)/(.331f+.27f*bow))*(.59f+.73f*ruffle);
            float trunk=.172f*swell*gaussian((d-.91f)/.52f);
            head[k]=damp*(cap+scale*(curl+trunk));
            churn[k]=damp*ss(1.43f,.09f,abs(d-.09f))*(.22f+.45f*bow+.35f*squeeze+.13f*bubbles);
        }
    }
};
inline Shoal shoal;
}
