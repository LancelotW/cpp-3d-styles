#pragma once
#include "loaf.h"
namespace pompeii {
// Split coals settle on one another. The foot is below the surrounding
// ash. A flat, buckled top and two irregular shoulders are retained even
// on the smallest near-black pieces.
inline void clinker(const Pen&p,V centre,float r,M m,Rand&g){
    constexpr int maxN=11;
    int sides=7+g.pick(4);float tilt=g(-.431f,.271f),turn=g(-pi,pi);
    auto o=p.shift(at(centre)*ry(turn)*rz(tilt));
    V ramp{g(1.02f,1.441f),g(.441f,.967f),g(.531f,1.147f)};
    V line[maxN],normal[maxN];
    float seed=g(-2.66f,1.739f),slip=g(-.3f,.317f);
    int bands=r>.58f?4:3;
    for(int j=0;j<bands;j++){
        V points[maxN],ns[maxN];
        float v=float(j)/(bands-1);
        float rad=j==0?.767f:j==1?1.f:j==bands-1?.596f:.877f;
        float h=lerp(-.55f,.692f,v);
        for(int i=0;i<sides;i++){
            float a=(i*tau/sides)+g(-.121f,.136f)+seed;
            V dir=ground(a);
            float indent=rad*(1+.106f*sinf(3*a+seed+v)+g(-.147f,.123f));
            V q=dir*indent+Y*(h+g(-.144f,.115f))+X*(slip*v);
            points[i]=q*ramp*r;
            ns[i]=norm(dir+.428f*Y*(v-.2f));
        }
        V cap=(Y*(.716f+g(-.114f,.171f))+X*slip)*r*ramp;
        for(int i=0;i<sides;i++){
            int k=(i+1)%sides;
            auto facet=[&](V a,V b,V c,V na,V nb,V nc,float dim){
                V flat=norm(cross(c-a,b-a));
                if(dot(flat,na+nb+nc)<0)flat=-flat;
                auto leaning=[&](V n){return norm(flat*.683f+n*.317f);};
                o.tri(a,b,c,leaning(na),leaning(nb),leaning(nc),m.dim(dim));
            };
            if(j){
                float brightness=g(.692f,1.187f);
                facet(line[i],line[k],points[k],normal[i],normal[k],ns[k],brightness);
                facet(line[i],points[k],points[i],normal[i],ns[k],ns[i],brightness*.893f);
            }else o.tri(points[k],points[i],-Y*.537f*r*ramp,m.dim(.373f));
            if(j==bands-1)facet(points[k],points[i],cap,Y+ns[k]*.321f,Y+ns[i]*.321f,Y,g(.71f,1.239f));
        }
        for(int i=0;i<sides;i++){line[i]=points[i];normal[i]=ns[i];}
    }
}
inline void coalField(const Pen&p){
    Rand g{811117};
    const M trace({.067f,.031f,.018f},.014,.92f,COALBED,.911f);
    // A carpet of much smaller chips underneath the handful in focus.
    // Log-white ash lies on the lee side of each little island of heat.
    auto bed=[](float x,float z){
        float rise=smooth(12.371f,19.147f,x)*smooth(17,-1,z);
        return .066f+rise*(.519f+1.271f*fbm(.219f*x,.211f*z))+.166f*noise(.923f*x,.816f*z);
    };
    for(int j=0;j<171;j++){
        float z=(-37.3f+j*.303f);
        for(int k=0;k<77;k++){
            float x=12.917f+k*.341f+.49f*noise(z*.413f,17);
            if(x*x+z*z>sq(43.441f)||x<13.71f+.087f*z)continue;
            float heat=powf(smooth(.162f,.881f,fbm(.351f*x,.258f*z)+.181f*h2(k,j)),3.74f);
            V a{x,bed(x,z),z},b{x+.342f,bed(x+.342f,z),z};
            V c{x+.342f,bed(x+.342f,z+.303f),z+.303f},d{x,bed(x,z+.303f),z+.303f};
            p.quad(a,b,c,d,trace.glow(heat*4.686f));
        }
    }
    for(int j=0;j<2163;j++){
        bool rear=j%7==0;
        V q=rear?V(g(-17,25),.124f,g(-45,-35.3f)):V(g(12.677f,39.4f),0,g(-35.76f,16.341f));
        if(dot(q,q)>sq(43.1f)||(q.x<14.22f&&q.z>3))continue;
        float r=g(.062f,.503f);
        if(j%4==1)r=g(.369f,1.121f);
        if(j%13==0)r*=1.28f;
        float s=smooth(12.9f,24.6f,q.x)*smooth(17,-1,q.z);
        q.y=(rear?.109f:bed(q.x,q.z))+.161f*r+g(-.071f,.126f+.56f*s);
        float t=fbm(.361f*q.x,.439f*q.z)+g(-.217f,.291f);
        float light=powf(sat(t+.094f),3.71f)*4.114f;
        M fuel=t>.393f?M({.097,.033,.009},.017,.864,CINDER,light):charred.dim(g(.393f,1.283f));
        if(g()<.178f)fuel=grit.finish(ASH).dim(g(.063f,.516f));
        clinker(p,q,r,fuel,g);
    }
}
}
