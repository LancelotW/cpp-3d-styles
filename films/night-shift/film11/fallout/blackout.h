#pragma once
#include "extinction.h"

namespace pompeii { namespace fallout {
// Incident irradiance on each surface after the granular front passes
// between it and its sources. The raster shadow maps already account for
// the moving meal and the thick deposits. These transmittances add only
// the air column, sampled above and below the crown of the bread.
struct Blackout {
    static constexpr int W=94,D=82,H=11,area=W*D;
    static constexpr V start{-41.97f,-1.378f,-37.271f};
    static constexpr float dx=.9037f,dy=2.11f;
    vector<V> incident;
    explicit Blackout(const Suspended&wind):incident(area*H){
        const V light=wind.cue.desk.localDir(wind.cue.kicker);
        const V sky=norm(.661f*light+.339f*Y+V(-.199f,0,.182f));
        const bool burning=wind.cue.fire>0.f;
        for(int y=0,k=0;y<H;y++)for(int z=0;z<D;z++)for(int x=0;x<W;x++,k++){
            V q=start+V(x*dx,y*dy,z*dx);
            float d0=1.f;
            if(burning){
                V to=wind.source-q;
                float r=length(to);
                int n=std::clamp(int(.648f*r),3,26);
                V ds=to*(1.f/n);
                float sum=0;V p=q+ds*.5f;
                for(int i=0;i<n;i++,p+=ds)sum+=wind.density(p);
                d0=Suspended::transmit(sum*(r/n));
            }
            auto beam=[&](V dir,float dt,int n){
                V step=dir*dt;
                float sum=0;V p=q+step*.5f;
                for(int i=0;i<n;i++,p+=step)sum+=wind.density(p);
                return Suspended::transmit(sum*dt);
            };
            float d1=beam(light,1.62f,28);
            float d2=beam(sky,2.17f,18);
            incident[k]={.193f+.807f*d0,.269f+.731f*d1,
                         .331f+.332f*d2+.179f*d1+.158f*d0};
        }
    }
    V pass(V q)const{
        q-=start;
        float x=q.x/dx,y=q.y/dy,z=q.z/dx;
        if(x<0.f||z<0.f||x>=W-1||y>=H-1||y<0.f||z>=D-1)return V(1);
        int i=int(x),j=int(y),k=int(z);
        x-=i;y-=j;z-=k;
        const auto*a=incident.data()+i+k*W+j*area;
        auto row=[&](const V*s){return mix(mix(s[0],s[1],x),mix(s[W],s[W+1],x),z);};
        return mix(row(a),row(a+area),y);
    }
};
} }
