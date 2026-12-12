#pragma once
#include "cuts.h"

namespace crowd { namespace gallery {

// The small knot of photographers occupies the first rail only at noon.
// The cameras have three points of contact. The back is against an eye,
// the right hand trips the shutter and the other cradles the focusing ring.
inline bool pressBox(int i,int r) { return r==0&&i>=92&&i<=100; }
struct Press {
    V eye,front,side,flash;
    double radius;
    bool lens=false,kneeling=false,pole=false;
};

inline Press cameras(Seed a,int i,double t,Motion& m,Pose& p,Dress& d) {
    Press rig;
    rig.kneeling=i==93||i==95||i==97||i==100;
    rig.lens=i!=95&&i!=99;
    rig.pole=i==94||i==98;
    double pass=85.2+7.65*t-(i+.5)+1.6*(rand(a,121)-.5);
    double track=std::tanh(pass*.263);
    m.rise=rig.kneeling?.079+.035*m.nod:.96+.024*m.swing;
    m.lean=(rig.kneeling?.74:.46)+.09*m.nod;
    m.bounce=.08*m.swing;
    m.gesture=rig.lens?Camera:Book;
    m.energy=.72; m.focus=1.; m.reach=1.;
    m.turnHead=track; m.shoulder=0.;
    p=body(a,i,0,m);
    p.coat=(i==93||i==96||i==98);
    p.skirt=0.; p.longhair=false;
    p.style=(i+1)%4;
    if(i!=99) p.sex=0.;
    static constexpr Pigment jackets[]={0xf7dda5,0x8a643d,0x254184,0xf4c25f,0xd7d7a5,
                                        0x147574,0xd38a4e,0xc13b3e,0xffe3b8};
    d.cloth=jackets[i-92];
    d.seam=mix(d.cloth,night,.51);
    d.pants=i==94?0x412539:0x1b1b3e;
    d.edge=0xffde89;
    if(!rig.lens) return rig;
    double length=rig.pole?39.6:i==96?21.8:30.+4.8*rand(a,114);
    double w=rig.pole?5.49:4.72;
    rig.eye=p.skull+V{.78*track,-.45};
    rig.front=rig.eye+V{length*track,-5.23-(1.-track*track)*4.67+1.03*m.nod};
    rig.side=normal(rig.front-rig.eye);
    rig.radius=w;
    rig.flash=rig.eye+V{4.58,8.86};
    int far=track<0.?0:1;
    for(int j=0;j<2;++j) {
        auto& arm=p.arm[j];
        double s=j?1.:-1.;
        V hold=(j==far)?lerp(rig.eye,rig.front,.68)+V{.0,-3.33}:rig.eye+V{4.36*s,-1.19};
        arm.wrist=hold+V{1.51*s,-3.53};
        arm.knuckles=hold+V{-.52*s,.28};
        arm.elbow=p.collar+V{s*(13.4+1.97*std::abs(track)),-7.51+2.62*track*s};
    }
    return rig;
}
inline void harness(Ink& b,const Press& v,const Pose& p,const Dress& d,int i) {
    V neck=p.collar,hip=p.hip;
    V bag=hip+V{-7.5,5.26};
    b.taper(d.hair,neck+V{5.,1.5},bag,1.31,1.81);
    b.cut(night,bag,{{-6.8,-4.86},{-7.12,3.79},{-2.12,5.46},{6.38,3.81},{6.21,-4.74}});
    b.taper(0xad6241,bag+V{-6.48,2.74},bag+V{5.26,2.49},1.47,1.09);
    b.oval(d.edge,bag+V{.5,.88},.73,.88);
    if(v.lens) {
        b.taper(night,neck+V{-4.38,1.76},neck+V{.68,-15.71},.72,.79);
        b.taper(night,neck+V{3.14,1.2},neck+V{.68,-15.71},.61,.83);
        b.cut(d.hair,neck,{{-3.04,-13.36},{5.72,-13.64},{5.31,-18.75},{-3.09,-18.45}});
        b.oval(d.edge,neck+V{.73,-16.15},1.94,1.83);
        b.oval(d.hair,neck+V{.73,-16.15},1.48,1.23);
    }
    if(v.pole) {
        V mount=lerp(v.eye,v.front,.48);
        V shoe={mount.x+(i==94?2.44:-2.67),1.21};
        b.taper(indigo,shoe,mount,1.17,1.47);
        b.taper(0xe7c99a,shoe+V{.67,0.},mount+V{.65,0.},.31,.46);
    }
}
inline void telephoto(Ink& b,const Press& v,const Pose& p,const Dress& d,int i) {
    if(!v.lens) return;
    if(i==92||i==94||i==97)
        straw(b,p.skull+V{0.,3.96},.98,-.095,0xffe5ab,0x733031,true);
    V o=v.eye,h=v.front,n=v.side;
    b.cut(indigo,o,{{-7.22,3.36},{-3.06,3.54},{-1.47,5.53},{3.25,5.23},
                   {4.19,3.68},{7.47,3.73},{7.16,-4.83},{-6.92,-4.93}});
    b.taper(0xfeedaf,o+V{-6.77,2.96},o+V{-3.38,3.16},.75,.68);
    double r=v.radius;
    V back=lerp(o,h,.11);
    b.taper(night,o,h,4.21,r+1.16);
    b.taper(0xfffae6,back,h,4.02,r+.55);
    b.cut(0xdeaa76,{back-n*2.07,h-n*(r-.33),h-n*(r+.58),back-n*3.69});
    b.taper(0xfff9e1,back+n*2.51,h+n*(r-.43),.89,.91);
    for(double k:{.24,.82}) {
        V ring=lerp(o,h,k);
        b.taper(indigo,ring-n*(r+.26),ring+n*(r+.27),
                   k==.24?1.01:.71,k==.24?1.11:.71);
    }
    const double bore=r*(.89-std::min(.64,std::abs(h.x-o.x)*.017));
    b.oval(night,h,bore+.91,r+.76);
    b.oval(0x19616b,h,bore*.71,r*.62);
    b.oval(0xffefa1,h+V{-.46,1.25},bore*.47,r*.23);
    if(i==96) {
        b.taper(indigo,o+V{4.4,1.6},v.flash,1.24,1.15);
        b.oval(0xfff3d8,v.flash,4.21,4.36);
        b.oval(d.seam,v.flash,2.81,3.25);
        b.oval(0xfff3dc,v.flash+V{.25,-.22},1.31,1.3);
    }
}

template<class Project>
inline void railFlash(CGContextRef c,const Project& project,double t) {
    double elapsed=t-1.45;
    if(elapsed<-.008||elapsed>.113) return;
    const Seed a=key(96,0);
    Motion m=perform(Scene::Full,t,96,0,a,0,{});
    Pose p={}; Dress d={};
    auto rig=cameras(a,96,t,m,p,d);
    auto point=project(96.5,0.);
    Ink b(c,point,stature(a,96,0));
    double size=1.-ease(.009,.114,elapsed);
    V q=rig.flash;
    b.w*=size;b.h*=size;
    b.x+=q.x*point.h*stature(a,96,0)*.01;
    b.y-=q.y*point.h*stature(a,96,0)*.01;
    b.cut(0xffffed,{{-91.,6.3},{-16.,7.18},{-38.,34.},{-7.,12.},{-4.75,63.},{3.5,11.},
                  {24.,32.},{10.7,5.3},{69.,-5.9},{13.5,-7.41},{30.,-30.},{7.,-12.5},
                  {5.5,-48.},{-3.5,-12.},{-36.,-43.},{-9.5,-6.2}});
    b.taper(0xfffce9,{-14.,.04},{-134.,10.84},.94,.3);
    b.taper(0xfffce9,{10.,-.5},{89.,-8.75},1.3,.15);
    b.oval(0xfffffa,{0.,0.},15.68,15.77);
}

} } // namespace crowd::gallery
