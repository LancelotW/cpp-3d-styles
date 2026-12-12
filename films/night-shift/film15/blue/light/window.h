#pragma once
#include "optics.h"

namespace blue {
struct Window {
    // The discontinuity at the edge of Snell's window is much smaller
    // than a pixel. Integrate a range of surface inclinations and preserve
    // the conditional mean direction of light which does get through.
    struct Fresnel {
        static constexpr int M=197,N=65;
        static constexpr float sigmaMax=.096f,extent=3.447f;
        static constexpr float critical2=1-nAir*nAir;
        const float critical=sqrtf(critical2);
        Pic table{M,N};
        static V transmit(float mu){
            float e=1-nWater*nWater*(1-mu*mu);
            if(e<=0)return 0;
            float k=sqrtf(e);
            float rs=(nWater*mu-k)/(nWater*mu+k);
            float rp=(mu-nWater*k)/(mu+nWater*k);
            return {1-.5f*(rs*rs+rp*rp),k,0};
        }
        Fresnel(){
            for(int y=0;y<N;y++)for(int x=0;x<M;x++){
                float sigma=max(.00018f,sigmaMax*y/(N-1)),s=extent*(2.f*x/(M-1)-1);
                float total=0,weight=0,direction=0;
                for(int i=-30;i<=30;i++){
                    float r=i*.116f;
                    float w=expf(-.5f*r*r);
                    V p=transmit(min(1.f,critical+sigma*(s+r)));
                    total+=w;weight+=p.x*w;direction+=p.x*p.y*w;
                }
                table(x,y)=V(weight/total,direction/max(.0001f,weight),0);
            }
        }
        V look(float mu,float width)const{
            width=clip(width,.00152f,sigmaMax);
            float off=mu-critical;
            if(off<=-extent*width)return 0;
            if(off>=extent*width)return transmit(mu);
            float u=.5f+.5f*off/(extent*width);
            V mean=table.sample(u*(M-1),width*((N-1)/sigmaMax));
            if(off>width*2.56f)mean=mix(mean,transmit(mu),ss(2.56f*width,extent*width,off));
            return mean;
        }
    };
    static const Fresnel& lens(){static const Fresnel data;return data;}
    const Camera& c;
    V step,right,forward,up;
    explicit Window(const Stage& g):c(g.cam){
        float h=.0143f*12/(frames[g.shot]-1);
        auto a=stage(g.shot,g.w,g.h,g.t-h).cam;
        auto b=stage(g.shot,g.w,g.h,g.t+h).cam;
        step=b.p-a.p;right=b.r-a.r;forward=b.f-a.f;up=b.u-a.u;
    }
    struct Split{V normal,sky,filter;float transmitted,blur;V sweep,offset;};
    Split sample(const Sea& ocean,V p,V ray,float footprint)const{
        Sample m=ocean.chart(p.x,p.z,footprint);
        V raw(-m.slope.x,1,-m.slope.y);
        float inverse=1/sqrtf(len2(raw));
        V n=raw*inverse;
        float cosine=sat(dot(n,ray));
        V eye=p-c.p;
        float d=dot(eye,ray),pixel=dot(eye,c.f)/c.F;
        V turn=right*dot(ray,c.r)+up*dot(ray,c.u)+forward*dot(ray,c.f);
        V speed=step+turn*d;
        float inv=1/max(.37f,dot(raw,ray));
        float divergence=(m.motion.z-dot(speed,raw))*inv;
        V tr=speed+ray*divergence;
        V ex=(c.r-ray*(dot(c.r,raw)*inv))*pixel;
        V ey=(c.u-ray*(dot(c.u,raw)*inv))*pixel;
        V dx=m.dx*ex.x+m.dz*ex.z,dz=m.dx*ey.x+m.dz*ey.z;
        V dt=m.motion+m.dx*tr.x+m.dz*tr.z;
        V normalMu=(ray-n*cosine)*(-inverse);
        auto project=[&](V q){return q.x*normalMu.x+q.y*normalMu.z;};
        float time=project(dt)+dot(turn,n);
        float variance=(sq(time)+sq(project(dx))+sq(project(dz)))*.08333333f;
        float width=std::sqrt(std::min(.003592f,variance)+.0000064f
                            +.000322f*ss(.0035f,.021f,footprint));
        V k=lens().look(cosine,width);
        V outside=un(nWater*ray-n*(nWater*cosine-k.y));
        // A steep surface cusp can sweep the entire solar image during
        // one exposure. Soften that glint in proportion to its angular path.
        float rms2=.083333f*(sq(dt.x)+sq(dt.y)+sq(dx.x)+sq(dx.y)+sq(dz.x)+sq(dz.y));
        float pad=.0052f+.0061f*ss(.004f,.021f,footprint);
        float blur=sqrtf(pad*pad+.126f*min(.00211f,rms2));
        V spectral=k.x;
        if(abs(cosine-lens().critical)<.183f&&k.x>0&&k.x<.999f){
            // A weak blue fringe reflected into the water and the
            // complementary warm one transmitted through the window.
            spectral.x=lens().look(min(1.f,cosine+.00181f),width).x;
            spectral.z=lens().look(cosine-.00224f,width).x;
        }
        // For rays reflected back into the sea, carry the drift of the
        // point on the wave as well as the angular velocity of its image.
        // d/dt [ray - 2 (ray . n) n], with n a normalised slope field.
        V slope(-dt.x,0,-dt.y);
        V dn=(slope-n*dot(n,slope))*inverse;
        V sweep=turn-2.f*(dn*cosine+n*time);
        float travel=.367f/sqrtf(1+24.3f*len2(sweep));
        return {n,outside,spectral,k.x,blur,sweep*travel,tr*travel};
    }
};
}
