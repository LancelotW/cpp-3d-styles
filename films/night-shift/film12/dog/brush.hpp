#pragma once
#include "motion.hpp"
// Paint is laid down back-to-front in closed shapes. All axes are bound
// to the actor. Plate grain follows the mark through any camera transform.
namespace dog::atelier {
using action::pi; using action::tau; using action::clamp; using action::ease; using action::mix;
using action::angle; using action::unit; using action::cubic; using action::dot;
using Ink=unsigned;
inline Ink tint(Ink a,Ink b,double f) {
    f=clamp(f); Ink out=0;
    for(unsigned s=0;s<=16;s+=8)out|=unsigned(.5+mix((a>>s)&255,(b>>s)&255,f))<<s;
    return out;
}
inline double hash(unsigned n) {
    n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;n^=n>>16;return double(n&0xffffff)/16777216.;
}
struct Colour {
    Ink deep,far,coal,warm,blue,silk,light,rim;
    Ink flax,ash,white,bone;
    Ink bronze,gold,sun;
    Ink gum,rose,pink,iris;
};
inline Colour paintbox(Style s){
    switch(s){
    case Style::Wool:return {
        0x111a23,0x222d37,0x172533,0x453d3b,0x344758,0x526673,0x8d927f,0xba995b,
        0xc6b388,0x968569,0xf3e6bf,0xffefcc,0x8f4720,0xdf9c2e,0xffdc71,0x5d2927,0xbd5249,0xf99a79,0xc98b3b};
    case Style::Miniature:return {
        0x120e20,0x302639,0x191c2b,0x453441,0x293449,0x435874,0x9c9982,0xd8b875,
        0xd6c7a0,0x8c9287,0xf7efd6,0xfff6e4,0x944620,0xe6af40,0xffeeb2,0x651f30,0xd3444c,0xff997e,0xe5ae46};
    case Style::Graphic:return {
        0x131410,0x393832,0x181815,0x29261e,0x1b2030,0x33436a,0x777b76,0xf3cb71,
        0xefe2be,0x9e977f,0xfff5d7,0xfff9de,0xa85e14,0xffb418,0xffdc51,0x6d2115,0xe44c3c,0xff7564,0xffcf51};
    case Style::Block:return {
        0x0c1121,0x1d2e42,0x101c2b,0x383138,0x21394f,0x355771,0x83a6af,0xceb486,
        0xc7d0c1,0x779296,0xfbf1d6,0xfffae5,0x98461b,0xe1a331,0xffdf88,0x742634,0xcf5050,0xf09883,0xedab46};
    default:return {
        0x100f13,0x1a1a20,0x201d22,0x382d2b,0x292b35,0x404352,0x727480,0xb68b5d,
        0xc7b69a,0x817264,0xf0ddbb,0xfff2d4,0x77401a,0xd99a35,0xffe296,0x552424,0xaf4a49,0xf6887b,0x9c5a27};
    }
}
inline Colour wetbox(Style style,double wet){
    Colour k=paintbox(style);
    if((style!=Style::Block&&style!=Style::Oil)||wet<=0)return k;
    k.deep=tint(k.deep,0x080c17,wet*.67);
    k.coal=tint(k.coal,0x111421,wet*.63);
    k.blue=tint(k.blue,0x20334a,wet*.56);
    k.silk=tint(k.silk,0x52657b,wet*.56);
    k.light=tint(k.light,0x9eb8bc,wet*.79);
    k.rim=tint(k.rim,0xbaccbd,wet*.71);
    k.ash=tint(k.ash,0x5b6868,wet*.31);
    k.flax=tint(k.flax,0xc5c6b8,wet*.46);
    return k;
}
struct Plane {
    P o,a,n;
    Plane(P origin,P dir):o(origin),a(dir.unit()),n(a.perp()){}
    Plane(P origin,double r):o(origin),a(unit(r)),n(a.perp()){}
    P operator()(double x=0,double y=0)const{return o+a*x+n*y;}
};
struct Bone {
    P o,b,a,n;double l;
    Bone(P root,P end):o(root),b(end),a((end-root).unit()),n(a.perp()),l((end-root).len()){}
    P operator()(double f=0,double r=0)const{return mix(o,b,f)+n*r;}
    P end(double d=0,double r=0)const{return b+a*d+n*r;}
    P start(double d=0,double r=0)const{return o+a*d+n*r;}
};
struct Path {
    std::vector<P> v;
    double cuts=1;
    explicit Path(P x,double smooth=1):cuts(smooth){v.reserve(48);v.push_back(x);}
    Path& L(P z){v.push_back(z);return *this;}
    Path& Q(P b,P d,int n=5){
        P a=v.back();n=std::max(1,int(n*cuts+.5));
        for(int i=1;i<=n;++i){double f=i/double(n),j=1-f;v.push_back(a*(j*j)+b*(2*j*f)+d*(f*f));}
        return *this;
    }
    Path& C(P b,P c,P d,int n=8){
        P a=v.back();n=std::max(1,int(n*cuts+.5));
        for(int i=1;i<=n;++i)v.push_back(cubic(a,b,c,d,i/double(n)));
        return *this;
    }
};
struct Brush {
    const Pose& pose;const action::Rig &m;
    const Style style;
    const bool oil,wool,mini,graphic,block,shadow;
    const Colour k;
    double cuts;
    std::vector<Plate> stack;
    int serial=0;
    Brush(const Pose&q,Style s):pose(q),m(q.rig),style(s),oil(s==Style::Oil),wool(s==Style::Wool),
        mini(s==Style::Miniature),graphic(s==Style::Graphic),block(s==Style::Block),shadow(s==Style::Shadow),k(wetbox(s,q.rig.wet)){
        cuts=graphic?.48:wool?.659:oil?1.25:1;
        stack.reserve(oil?768:mini?360:block?240:102);
    }
    Path from(P x)const{return Path(x,cuts);}
    void group(int id){serial=10000*id;}
    void lay(std::vector<P>&& v,Ink ink,Part part=Part::Detail,P dir=P{1,0},double alpha=1.,bool minor=false){
        ++serial;
        if(alpha<.002||v.size()<3||(shadow&&(minor||part==Part::Detail)))return;
        P axis=rotate({dir.x*pose.c.face*pose.c.sx,dir.y*pose.c.sy},pose.c.angle);
        double grain=angle(axis);
        for(auto& z:v)z=pose.at(z);
        stack.push_back({std::move(v),ink,clamp(alpha),grain,part,serial,minor||part==Part::Detail});
    }
    void put(Path& z,Ink col,Part part=Part::Detail,P dir=P{1,0},double alpha=1.,bool minor=false){
        lay(std::move(z.v),col,part,dir,alpha,minor);
    }
    void put(Path&& z,Ink col,Part part=Part::Detail,P dir=P{1,0},double alpha=1.,bool minor=false){
        put(z,col,part,dir,alpha,minor);
    }
    void plane(std::initializer_list<P> pts,Ink col,Part part=Part::Detail,double a=1.){
        auto dir=pts.size()>1?pts.begin()[1]-pts.begin()[0]:P{1.,0.};
        lay(std::vector<P>(pts),col,part,dir,a);
    }
    void oval(P z,double w,double h,double r,Ink col,Part part=Part::Detail,double a=1.,bool minor=true){
        if(shadow&&minor)return;
        Plane d(z,r);constexpr double e=.552284749831;
        put(from(d(w)).C(d(w,e*h),d(e*w,h),d(0,h),4).C(d(-e*w,h),d(-w,e*h),d(-w),4)
            .C(d(-w,-e*h),d(-e*w,-h),d(0,-h),4).C(d(e*w,-h),d(w,-e*h),d(w),4),col,part,d.a,a,minor);
    }
    // Tapered brush, explicit tangents at the root and tip.
    void stroke(P a,P b,P c,P d,double w,Ink col,double alpha=1.,Part part=Part::Detail,double pressure=.82){
        if(shadow||alpha<.002||w<1e-7)return;
        P n=(b-a).unit().perp()*(.61*w),q=(d-c).unit().perp()*(.61*w*pressure);
        int nStep=w>.029?10:w>.012?7:5;
        put(from(a).C(b+n,c+q,d,nStep).C(c-q,b-n,a,nStep),col,part,d-a,alpha,true);
    }
    void tick(P a,P b,double width,Ink col,double alpha=1.,double bend=0,Part part=Part::Detail){
        if(shadow||alpha<.002||width<1.e-7)return;
        P n=(b-a).unit().perp(),t=mix(a,b,.438)+n*bend;
        put(from(a).Q(t+n*width,b,3).Q(t-n*width,a,3),col,part,b-a,alpha,true);
    }
    void trace(P a,P b,P c,P d,double width,Ink col,double alpha=1.,Part part=Part::Detail){
        if(shadow||alpha<.002||width<1.e-7)return;
        P n=(b-a).unit().perp()*(width*.5),q=(d-c).unit().perp()*(width*.5);
        put(from(a+n).C(b+n,c+q,d+q).L(d-q).C(c-q,b-n,a-n),col,part,d-a,alpha,true);
    }
    // A small fan of independent filaments following one longer stroke.
    void fan(P a,P b,P c,P d,double scatter,double width,int count,unsigned seed,Ink col,double a0=1.);
    void tail();
    void leg(int i);
    void foot(int i);
    void torso();
    void collar();
    void ear(int i);
    void head();
    void eye();
    void tongue();
    void muzzle();
    void chin();
    void lips();
    void turningFace();
    void frontChest();
};
inline void Brush::fan(P a,P b,P c,P d,double scatter,double width,int count,unsigned seed,Ink col,double a0){
    if(shadow||graphic||wool||a0<.004)return;
    for(int j=0;j<count;++j){
        auto rn=[&](){return hash(++seed);};
        double start=rn()*.69,finish=std::min(1.,start+.088+rn()*.56);
        double f=(rn()-.5)*scatter;
        P u=(d-a).unit().perp(),q=(c-a).unit().perp();
        auto at=[&](double t){return cubic(a,b,c,d,t)+mix(q,u,t)*(f+(rn()-.5)*width*1.21);};
        double w=width*(.39+.86*rn()),den=a0*(.38+rn()*.62);
        P from=at(start),n1=at(mix(start,finish,.31)),n2=at(mix(start,finish,.64)),end=at(finish);
        stroke(from,n1,n2,end,w,col,den);
    }
}
}
