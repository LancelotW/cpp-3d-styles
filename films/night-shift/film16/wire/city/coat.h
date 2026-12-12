#pragma once
#include "river.h"
namespace wire::town {
inline bool club(int id){return id==74||id==76||id==79;}
inline bool deco(int id){return id==3||id==4||club(id);}
inline bool monument(int family){
    return (family>=3&&family<=5)||(family>=72&&family<=79);
}
// Dark glass across Liberty Street. Intersect the reflected sight line
// against the two silver shafts and retain the very small slivers of sky.
inline C acrossLiberty(const Brush& s,V q,P n,C body,double softness){
    V face=axis(n);
    V v=q-s.f.cam.eye;
    V reflected=v-face*(2.*dot(v,face));
    P a=G(q),d={dot(reflected,gridE),dot(reflected,gridN)};
    double elevation=reflected.y;
    double best=1.e4,along=0.,h=0.;
    for(P c:{P{45.413,-45.413},P{-45.413,45.413}}){
        if(std::abs(d.x)<1.e-5||std::abs(d.y)<1.e-5)continue;
        double ax=(c.x-a.x)/d.x,bx=31.6/std::abs(d.x);
        double az=(c.y-a.y)/d.y,bz=31.6/std::abs(d.y);
        double t=max(ax-bx,az-bz),hi=min(ax+bx,az+bz);
        if(t>.0001&&t<best&&hi>t){
            double rise=q.y+elevation*t-concourse;
            if(rise<.0||rise>416.)continue;
            P xy=a+d*t-c;
            along=(ax-bx>az-bz?xy.y:xy.x)+31.6;
            h=rise;best=t;
        }
    }
    if(best>=1.e4)return body;
    double glint=trig(along/1.027);
    C k=mix(C(0x607888),C(0xe6d8b5),.239+.43*glint);
    if(std::abs(h-25.)<3.6||std::abs(h-155.)<4.8||std::abs(h-279.)<4.8||h>404.3)k=mix(k,ink,.45);
    return mix(body,k,.57-.17*sat(softness));
}
// Fixed areas of hot pitch, patching felt, chalk and dark wet edges on a
// roof. The last layer uses a fractional filter width at distance.
struct TarPaper {
    const Brush& s;
    const Current& field;
    const Rect& lot;
    C base,flat;
    double h,blend;
    U seed;
    static C pigment(V point,double pixel,const void* info){
        auto& t=*static_cast<const TarPaper*>(info);
        P p=G(point),d=p-t.lot.p;
        double x=dot2(d,t.lot.u),y=dot2(d,t.lot.v());
        float sx=x+.096f*float(t.seed&2055),sy=y+.841f*float((t.seed>>11)&761);
        auto& n=t.field;
        float wet=n.at(.848f*sx+.351f*sy,1.94f*sy+.131f*sx);
        float pan=n.at(2.7f*sx,7.65f*sy+3.72f*wet);
        float grit=n.at(14.1f*sx,16.87f*sy);
        double edge=min(.5*t.lot.w-std::abs(x),.5*t.lot.h-std::abs(y));
        double seam=trig((y+.031*wet+.051*sx)/1.601);
        double groove=(1.-smooth(.01,.24,seam))*(1.-smooth(.34,1.02,pixel));
        double bay=(1.-smooth(.01,.71,edge))*.34;
        double stain=smooth(.227,.58,wet+.457*pan);
        double pencil=trig(.716*x-.94*y+.175*wet);
        double hatch=sat(1.-pixel*1.88)*(1.-smooth(.057,.213,pencil));
        auto c=tint(t.base,-14.*groove+16.51*wet+8.24*pan+6.312*grit-7.86*hatch);
        c=mix(c,C(0x494a55),sat(.292*stain+bay));
        c=darken(c,t.s.light.query(p,t.h)*.89);
        return mix(t.flat,c,t.blend);
    }
};
} // namespace wire::town
