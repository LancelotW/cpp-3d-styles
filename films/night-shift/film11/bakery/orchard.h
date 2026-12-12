#pragma once
#include "loaf.h"
namespace pompeii {
// A split fruit. The exposed part shares the wrinkled outline of the skin.
// The pale pith gets thicker near the stem. The fringes of the inflorescence
// lean into the narrow, recessed cavity left between the folds.
struct Fig{
    float r;bool halved;
    M flesh{{.416,.046,.028},.021,.263,CUTFIG};
    M seed{{.857,.534,.218},.016,.257,SEED};
    M skin{{.069,.025,.039},.016,.469,FIG};
    float radius(float h)const{
        return r*(.019f+.977f*powf(max(0.f,sinf(pi*powf(h,.792f))),.632f)+.132f*sq(h));
    }
    V surface(float u,float h)const{
        float w=radius(h)*(1+.027f*sinf(u*11+.776f*h)+.031f*cosf(6*u-h)+.041f*sinf(3*u-.927f));
        float bloom=.03f*h*sinf(u*4.07f+.14f);
        return {w*cosf(u)+.197f*r*sq(h),r*h*2.393f,w*sinf(u)*(1+bloom)};
    }
    V normal(float u,float h)const{
        V dv=surface(u,min(1.f,h+.011f))-surface(u,max(0.f,h-.011f));
        return norm(cross(dv,surface(u+.012f,h)-surface(u-.012f,h)));
    }
    float width(float h)const{
        float q=(h-.429f)/.377f;
        return .792f*sqrtf(max(0.f,1-sq(q)*sq(q)))*(.922f+.093f*sinf(8*h+.143f)+.054f*sinf(41*h+1));
    }
    V slice(float u,float h)const{
        V p=mix(surface(pi,h),surface(tau,h),u*.5f+.5f);
        float seed=fbm(4.65f*p.x+.231f,5.181f*p.y);
        float pit=1.426f*sq(u+.017f*sinf(33*h))+.873f*sq((h-.412f)/.681f);
        float j=smooth(.769f,.488f,abs(u));
        p.z+=(1-u*u)*(.014f+.046f*sinf(5.427f*h+2.19f*u)+j*.093f*(seed-.45f));
        p.z-=.154f*fall(pit,.071f);
        p.z*=smooth(.0f,.118f,h)*smooth(.974f,.859f,h);
        return p;
    }
    void make(const Pen&p)const{
        constexpr int rows=36,sides=47;
        for(int j=0;j<rows;j++){
            float lo=float(j)/rows,hi=float(j+1)/rows;
            for(int i=0;i<sides;i++){
                float a=(halved?pi:0)+(halved?pi:tau)*i/sides,b=a+(halved?pi:tau)/sides;
                float streak=.89f+.176f*sq(sinf(a*5.51f-.182f))+.193f*smooth(.57f,1,hi);
                p.smooth(surface(a,lo),surface(b,lo),surface(b,hi),surface(a,hi),normal(a,lo),normal(b,lo),normal(b,hi),normal(a,hi),skin.dim(streak));
            }
        }
        if(halved){
            constexpr int across=69,rowsCut=76;
            V line[across+1];Rand g{8817};
            for(int j=0;j<=rowsCut;j++){
                float h=float(j)/rowsCut;
                V prev;
                for(int i=0;i<=across;i++){
                    float f=i*2.f/across-1;
                    V v=slice(f,h);
                    if(i&&j){
                        float u=f+.041f*sinf(29.13f*h)+.027f*cosf(51.11f*h+f*3.18f);
                        float rx=(h-.43f)*2.53f;float angle=atan2f(rx,u);
                        float chamber=smooth(.229f,.076f,abs(u+.017f*sinf(33*h))+.613f*sq(rx-.31f));
                        float tissue=.391f*noise(5.131f*v.x,6.197f*v.y)+.436f*sinf(angle*43.3f+f*.93f+rx)+g(-.3f,.3f);
                        float boundary=width(h)+.062f*tissue;
                        float pulp=smooth(-.03f,.07f,boundary-abs(u));
                        V veil=V(.724f,.488f,.261f)*(.84f+.195f*tissue);
                        V interior=mix(flesh.base,V(.797,.204,.079),.171f+.387f*(tissue+.15f));
                        interior=mix(interior,V(.079,.0049,.006),chamber*.843f);
                        V tint=mix(veil,interior,pulp);
                        if(abs(f)>.928f) tint=mix(tint,V(.136,.039,.048),.48f);
                        M fruit(tint,.015f,.28f+.088f*tissue,CUTFIG);
                        p.quad(line[i-1],line[i],v,prev,fruit);
                    }
                    if(i)line[i-1]=prev;
                    if(i==across)line[i]=v;
                    prev=v;
                }
            }
            for(int i=0;i<317;i++){
                float h=g(.083f,.803f),f=width(h)*g(-.957f,.96f);
                float scale=g(.017f,.046f),b=(h-.491f)*1.4f;
                if(abs(f)<.097f-.642f*b*b||width(h)<.034f)continue;
                V centre=slice(f,h);
                auto s=p.shift(at(centre)*rz(atan2f(b,-f)+g(-.961f,.781f)));
                s.bulb({.0,.001,.013},{scale*.643f,scale*1.384f,scale*.661f},seed.dim(g(.472f,1.217f)),5,3);
            }
        }
        p.rope({.196f*r,2.353f*r,0},{.159f*r,2.491f*r,-.079f},{.174f*r,2.546f*r,.01f},{.263f*r,2.693f*r,.036f},r*.119f,M({.097,.124,.028},0,.693,STEM),9,9);
        p.bulb({.248f*r,2.67f*r,.036f},{.136f*r,.063f*r,.119f*r},M({.256,.188,.086},.011,.772,STEM),11,7);
    }
};
inline void fig(const Pen&p,float r,bool split=false){Fig{r,split}.make(p);}
}
