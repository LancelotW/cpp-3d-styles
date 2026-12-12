#pragma once
#include "podium.h"
#include "offices.h"
#include "fountain.h"
#include "terraces.h"
#include "service.h"
#include "concourse.h"
#include "audience.h"
namespace wire::twins {
inline void tridents(Studio& s,const Tower& t,Basis a,int seed){
    double floor=plaza-t.o.y,top=-104*3.66,h=top-floor;
    if(a.inverted(s.eye).z<0.||!window(s.f,a.p(0.,floor+h*.5),a.u*30.8,Y*(.54*h),a.w*1.38))return;
    double hot=smooth(-.251,.926,dot(s.sun,a.w));
    C high=mix(C(0xb4c0c1),C(0xffdf9b),hot),shadow=mix(C(0x565979),C(0x827063),hot);
    s.rect(a,-30.1,floor,30.1,top,-.51,C(0x465464));
    for(int i=-9;i<=9;i++){
        double x=i*3*bay;
        if(!s.seen(a.p(x,.5*(floor+top)),.51*h+2))continue;
        C glass=mix(C(0x34455c),C(0x988775),hash(i,seed));
        s.rect(a,x-1.51,floor+.19,x+1.51,top,-.391,glass);
        for(double b:{4.376,8.221,12.31,16.82,21.91})s.rect(a,x-1.532,floor+b,x+1.531,floor+b+.183,-.37,shadow);
        auto fork=[&](double offset){
            double l0=0.,y0=floor,w0=offset==0?.471:.391;
            for(int step=0;step<8;step++){
                double q=step/7.;
                double y1=step==0?floor+10.624:mix(floor+10.624,top,q);
                double u=offset*bay*smooth(.06,.643,q);
                double w=mix(.42,.177,smooth(.0,.467,q));
                auto pt=[&](double x,double y,double z){return a.p(x,y,z);};
                V r=pt(x+l0-w0,y0,.001),l=pt(x+l0+w0,y0,.001);
                V m=pt(x+u+w,y1,.001),n=pt(x+u-w,y1,.001);
                if(offset==0||step>0){
                    s.c.quad(r,l,m,n,high);
                    s.c.quad(l,l-a.w*.373,m-a.w*.373,m,shadow);
                    s.c.quad(r,r-a.w*.373,n-a.w*.373,n,shadow);
                    s.c.pen(l,m,.421,shadow.alpha(.8));
                }
                l0=u;w0=w;y0=y1;
            }
        };
        fork(-1.);fork(0.);fork(1.);
    }
    for(int side:{-1,1})s.rect(a,29.*bay*side-.191,floor,29.*bay*side+.191,top,0,high);
}
inline void square(Studio& s){
    if(!window(s.f,origin,gridE*122.,Y*36.,gridN*122.))return;
    Forecourt plaza(s);
    plaza.pod();
    plaza.close=true;
    plaza.sculpture();
    plaza.terraces();
    plaza.grounds();
    plaza.cast=false;
    plaza.pod();
    plaza.landings();
    plaza.hoarding();
    s.c.surface(G(siteLow,siteLow),G(siteHigh,siteLow),G(siteHigh,siteHigh),G(siteLow,siteHigh),Pavers::wash,&plaza);
    plaza.sculpture();
    plaza.terraces();
    plaza.grounds();
    plaza.publicSquare();
}
} // namespace wire::twins
