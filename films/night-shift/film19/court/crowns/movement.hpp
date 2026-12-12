#pragma once
namespace crowns::mime {
using namespace ford;
constexpr double release=163.38,water=169.72;
inline double phrase(double s,double a,double b,double c,double d){return step(a,b,s)*step(d,c,s);}
inline double lobe(double s,double a,double c,double d){return phrase(s,a,c,c,d);}
inline P pin(){return {7.33,-15.2};}
inline P eye(bool r){return {r?6.61:6.38,r?-2.03:-1.94};}
inline P nose(bool r){return r?P{12.56,1.38}:P{11.41,1.25};}
inline P cheek(bool r){return {r?5.57:5.24,r?.42:.83};}
inline P top(bool r){return {r?-3.05:-1.36,r?-21.47:-19.57};}
}
#include "acting.hpp"
namespace crowns::mime {
// A feather whose spine is a true cubic. The damselfly lights on the
// last few mm of bare quill before the first little tufts of down.
// The water painter follows one particular strand of the wet fringe.
// Its motion is otherwise independent of the balance of the earring.
struct Fringe {
    P a,b,c,d;
    double drift;
    explicit Fringe(const Act& p){
        double wet=p.wet;
        double energy=(.73*p.fabric+1.476*sin(p.t*1.629))*(1.-.79*wet)+.342*p.skew;
        double height=p.red?20.44:13.42;
        a={-10.037,-10.291};
        b={-17.638-2.596*wet,-10.71+.436*energy};
        c={-15.612+1.452*energy,-4.647+.51*height};
        d={-18.496+1.259*energy+1.832*wet,-7.161+height+1.217*p.fabric*(1.-.78*wet)+2.756*wet};
        drift=.508*p.fabric;
    }
    P root(int i)const{
        return d+bez({-.021,-1.244},{2.123,-.734},{2.767,.069},{4.661,.596},(i+.156)/11.)+P{0,1.13};
    }
    P end(int i)const{
        return root(i)+P{drift+.193*sin(i*2.),1.424+.433*sin(i*1.713)};
    }
};
// Contact ink belongs on the terminal pearl, after three independent pendulums.
inline P pendant(const Act& p){
    auto lower=[](P a,P b,double r,double extra){
        return b+spin({0,2.142*r},atan2((b-a).y,(b-a).x)-pi*.5+extra);
    };
    P end=p.red ?
        P{-.286,4.163}+spin(lower({0,1.131},{.064,1.52},.637,0),-.67*p.string) :
        P{-.303,1.711}+spin(lower({-.121,4.031},{-.121+.306*sin(3.3*p.t)*p.string,5.105},.426,.514*p.string),.247*p.string);
    return P{.437,2.369}+spin(end,-p.pitch-p.roll-.76*p.string);
}
inline Feather spine(P root,double angle,double bend,double scale,double ribbon,double wet){
    Feather f;f.root=root;
    auto q=[&](P p){return root+spin({scale*p.x,scale*p.y*ribbon},angle);};
    f.lo=q({14.3,0});f.hi=q({34.6,-1.25+bend});f.tip=q({43.8,-13.2+2.9*bend});
    f.perch=f.at(.128);P d=f.tangent(.128);f.angle=atan2(d.y,d.x);f.wet=wet;f.breadth=scale;f.roll=ribbon;
    return f;
}
inline Feather onHead(const giants::Pose& g,const Act& p){
    return spine(g.royal(p.face(pin())),g.angle+p.pitch+p.quill,p.barb,g.scale,1.,0.);
}
inline Feather stream(double t){
    double u=t-water;
    double travel=1.-exp(-u*.33);
    P root={-176.+1.337*u+travel*(6.3+1.56*sin(.65*u)+.97*cos(1.041*u)),115.+1.591*u+travel*(.57*sin(u*1.66)+.36*sin(2.39*u))};
    // The small additional displacement from the damselfly's first foot is
    // a millimetre against the current, then a shorter, slower recovery.
    double life=spring(t-204.67,14.69,5.16);
    root.y+=.096*life;root.x-=.031*life;
    double angle=-.47-.0041*life+.534*step(.0,.82,u)+travel*(.079*sin(.438*u)+.026*sin(1.46*u))-.055*lobe(u,.82,.99,1.32);
    return spine(root,angle,.1+.13*sin(u*1.59)*travel,1.,.43+.57*step(1.,.02,u),step(0.,.72,u));
}
}
namespace crowns {
inline Feather feather(double t){
    using namespace mime;
    if(t>=water)return stream(t);
    auto g=giants::pose(ford::min(t,release),ford::RED);
    auto a=onHead(g,play(g));if(t<=release)return a;
    double u=ford::step(release,water,t),v=(t-release)/(water-release);
    auto b=stream(water);
    double q=atan2((a.lo-a.root).y,(a.lo-a.root).x);
    double angle=ford::mix(q,-.47+ford::tau*2,u)+.55*sin(5*ford::pi*v)*sin(ford::pi*v);
    P middle=ford::bez(a.at(.46),a.at(.46)+P{-76,-271},b.at(.46)+P{39,-279},b.at(.46),v);
    // It rolls in the crosswind as it falls, then offers its broad vane to
    // the water. A slow tumble can narrow the feather, never turn it rigid.
    double turn=sin(ford::pi*v);
    double roll=1.-turn*(.245+.217*sin(23.764*v-.463));
    auto f=spine({},angle,ford::mix(play(g).barb,.10,u)+turn*2.15*sin(27.*v),1.,roll,0.);
    P d=middle-f.at(.46);f.root+=d;f.tip+=d;f.lo+=d;f.hi+=d;f.perch+=d;
    return f;
}
inline Marks marks(const giants::Pose& g){
    using namespace mime;
    Act p=play(g);bool r=p.red;
    auto face=[&](P a){return g.royal(p.face(a));};
    Marks m;
    m.eye=face(mime::eye(r));m.nose=face(mime::nose(r));m.cheek=face(mime::cheek(r));
    m.pin=face(pin());m.moustache=face(p.moustache);auto cloth=[&](P a){return face(pin()+spin(a-pin(),p.tilt));};
    m.crown=cloth(mime::top(r));
    m.band=cloth(r?P{9.81,-7.242}:P{9.86,-7.06});
    m.earring=face(pendant(p));
    m.ribbon=face(Fringe(p).end(9));
    double jaw=p.lord.open+.161*p.lord.smile;
    m.ear=face({0,0});m.chin=face(r?P{7.763,8.982+.722*jaw}:quad({8.103,8.996+.492*jaw},{5.184,11.776+.136*jaw},{.003,7.657},.40));m.driverEye=g.neck(p.mask({6.37,-2.2}));
    m.driverPalm=g.neck(p.driverPalm);m.finger=g.royal(p.pad);m.wrist=g.royal(p.hand);
    P fore=(p.hand-p.elbow).unit();P side=fore.perp();
    P down={sin(g.angle),cos(g.angle)};
    double w=fore.x*down.x+fore.y*down.y;
    m.cuff=g.royal(p.hand+fore*(-1.791+.898*tanh(6*w))+side*((r?3.12:3.371)*tanh(18*(side.x*down.x+side.y*down.y))));
    m.sleeve=g.royal(p.elbow+down*(r?4.548:4.953));
    m.shoe=g.royal(p.shoe);m.toe=g.royal(p.toe);
    m.plume=r?(p.t<release?onHead(g,p).tip:feather(p.t).tip):m.crown;
    return m;
}
}
