#pragma once
#include "ground.h"
#include "terraces.h"
namespace wire::twins {
inline void Forecourt::grounds(){
    Garden garden(*this);
    // Low vaulted daylight over the concourse. Thin frames catch the east
    // along one arris and leave the rest of the glass almost grey.
    auto lantern=[&](Basis a,double w){
        if(!cast&&!s.seen(a.o,w*.49+3.6))return;
        box(a,{0,.226,0},{w+.37,.454,5.324},0xc4ae8a,.861,.473);
        box(a,{0,.492,0},{w,.161,5.089},0x574a49,.736,.527);
        int n=max(1,int(round(w/1.166)));
        auto point=[&](int i,double z){return a.p((i/double(n)-.5)*w,1.948-abs(z)*.553,z);};
        for(int sign:{-1,1}){
            double z=2.497*sign;
            for(int i=0;i<n;i++){
                V a0=point(i,0.),a1=point(i,z),b0=point(i+1,0.),b1=point(i+1,z);
                if(cast){leaf(a0,a1,b1,b0);continue;}
                C glass=sign<0?C(0x527080):C(0x839596);
                C rim=add(glass,hash(i,318)*19.3);
                c.quad(a0,a1,b1,b0,glass,rim,rim,glass);
                c.line(a0,a1,.087,C(0x483f3d),.083);
                c.line(a0+.043*a.u,a1+.043*a.u,.043,C(0xf2dcae),.124);
                c.line(mix(a0,a1,.559),mix(b0,b1,.559),.063,C(0x474146),.094);
            }
            if(!cast){
                for(int i:{0,n})c.tri(point(i,0),point(i,z),point(i,-z),C(0x5c6060));
                c.line(point(n,0),point(n,z),.124,C(0x58453e));
                c.line(point(0,.0),point(n,.0),.143,C(0xd6bf96));
            }
        }
    };
    lantern(gridAxis(-27.096,-56.977),10.784);
    lantern(gridAxis(-39.816,-56.977),11.681);
    for(int i=0;i<5;i++){
        double u=-47.1+i*6.627;
        garden.seat(gridAxis(u,-64.151));
        garden.tree(gridAxis(u,-67.077),5.676+.435*hash(i,299),1.989,i+227);
    }
    for(int i=0;i<2;i++){
        garden.flowers(gridAxis(-40.979+i*13.819,-50.261),9.877,1.971,823+i);
        garden.seat(gridAxis(-40.979+i*13.819,-47.918));
    }
    auto news=[&](Basis a,int seed){
        C green=seed%2?C(0x45645a):C(0x584c44);
        box(a,{0,.508,0},{3.971,1.077,2.283},green,.83,.569);
        box(a,{0,1.666,-.513},{3.789,1.63,1.192},0x493f38,.79,.321);
        box(a,{0,2.616,0},{4.156,.338,2.588},green,.734,.432);
        box(a,{0,2.828,0},{3.744,.082,2.263},0x807b64,.849,.527);
        box(a,{0,1.087,1.213},{4.227,.146,.642},0xb6976c,.871,.427);
        for(int side:{-1,1})line(a.p(1.806*side,.912,.93),a.p(1.806*side,2.5,.93),.13,0x604330);
        R r(seed,65);
        auto point=[&](double x,double z){return a.p(x,2.881-.311*z,1.104+z);};
        for(int j=0;j<10;j++){
            double x=-2.094+j*.419;
            C dye=j%2?C(0xe0bc83):seed%2?C(0x9f482e):C(0x646b51);
            V q=point(x,0.),b=point(x+.418,0.),m=point(x+.418,1.28),n=point(x,1.28);
            if(cast){leaf(q,b,m,n);continue;}
            c.quad(q,b,m,n,dye);
            c.quad(n,m,m-Y*.184,n-Y*.184,dark(dye,.17));
            box(a,{x+.2,1.207,1.335},{.367,r(.08,.191),.367},mix(C(0xbea684),C(0xe4dabb),r()),.741,.229);
        }
        for(int j=0;j<2;j++)box(a,{2.69,.519,-.496+j*.911},{.626,1.051,.754},
                                  j?C(0x9e4a2f):C(0x436b76),.861,.447);
        if(cast)floorPlan.reserve(a.p(0,0.,1.46),a.u,4.311,2.246);
    };
    news(gridAxis(-77.921,-6.514,0.,-pi*.5),715);
    news(gridAxis(-7.629,48.936,0.,-pi*.5),627);
    news(gridAxis(84.846,23.919,0.,-pi*.5),1018);
    news(gridAxis(47.203,-3.337,0.,.0),21);
    // A small constellation of kerbside boxes in the service entrance and
    // the cup-sized globes above the revolving doors.
    for(int i=0;i<5;i++){
        garden.lamp(gridAxis(-80.587,19.172+i*13.082),4.638);
        garden.lamp(gridAxis(-83.482,-63.24+i*5.391),3.602);
    }
    for(int i=0;i<3;i++){
        garden.flowers(gridAxis(-82.3,25.173+i*20.627,0.,pi*.5),7.913,2.693,821+i);
        garden.tree(gridAxis(-82.323,30.953+i*20.627),6.431,2.13,i+964);
    }
    // Three flags on the windward walk. A ripple travels from the halyard
    // to the fly and the cloth opens a little between the larger gusts.
    auto flag=[&](Basis a,int which){
        double height=which==1?11.266:9.341;
        box(a,{0,.339,0},{1.147,.679,1.147},0xa8997c,.858,.459);
        box(a,{0,.817,0},{.572,.297,.571},0x82755c,.861,.434);
        line(a.p(0,.783),a.p(0,height),.171,C(0x8b7866));
        if(!cast){
            c.line(a.p(0,1.)+gridE*.064,a.p(0,height)+gridE*.064,.077,C(0xf3cf8d));
            c.dot(a.p(0,height),.149,0xd8a24f);
        }
        double t=s.f.t+.617*which;
        double bearing=-.749+.146*sin(.913*t)+.111*sin(.57*t);
        V forward=radial(bearing),side=radial(bearing+pi*.5);
        auto cloth=[&](double u,double v){
            double ripple=sin(t*3.143-u*7.41+v*.711)+.33*sin(t*6.412-u*11.4+v*1.407);
            double flutter=sin(t*4.719-u*6.192+v*1.171);
            return a.p(0,height-.332)-Y*(1.829*v+u*(.274-.126*flutter))
                   +forward*(3.528*u-.088*u*ripple*ripple)
                   +side*(.479*ripple+.667*v*flutter)*u;
        };
        for(int i=0;i<15;i++)for(int k=0;k<13;k++){
            double u=i/15.,v=k/13.;
            V p=cloth(u,v),q=cloth(u+1./15.,v),r=cloth(u+1./15.,v+1./13.),w=cloth(u,v+1./13.);
            if(cast){leaf(p,q,r,w);continue;}
            bool canton=i<6&&k<7;
            C tint=which==1?(canton?C(0x334461):k%2?C(0xffefd5):C(0xb54232)):
                which==0?C(0x364e70):C(0xd8c393);
            if(which!=1&&sq((u-.5)*2.)+sq(v-.5)<.082)tint=which==0?C(0xa6885e):C(0x536680);
            double wash=abs(dot(norm(cross(q-p,w-p)),s.sun));
            c.quad(p,q,r,w,add(tint,(wash-.57)*24.77));
        }
        if(!cast&&which==1)for(int j=0;j<9;j++)for(int i=0;i<(j%2?5:6);i++){
            c.dot(cloth((i+1.+.5*(j%2))*.4/7.,(j+1.)*.7/13.),.035,C(0xf8ebd3),.183);
        }
    };
    for(int j=0;j<3;j++)flag(gridAxis(-16.947,-64.081+j*7.271),j);
}
} // namespace wire::twins
