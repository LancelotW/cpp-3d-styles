#pragma once
#include "sun.hpp"

namespace wire::gull {

// All the small drawings within the drawing are expressed in millimetres,
// in a moving anatomical frame. The renderer remains in survey metres.
inline V mm(const Basis&b,double x,double y,double z){return b(.001*x,.001*y,.001*z);}
inline V mm(const Basis&b,V v){return b(.001*v);}
inline double hash(int seed){
    uint32_t k=uint32_t(seed)*2654435761u+31288253u;k^=k>>16;
    k*=0x7feb352du;k^=k>>15;k*=0x846ca68bu;k^=k>>16;
    return double(k)*(1./4294967296.);
}
inline double dice(int seed){return hash(seed)*2-1;}
inline double curve(double a,double b,double c,double d,double u){
    double v=1-u;return v*v*v*a+3*v*v*u*b+3*v*u*u*c+u*u*u*d;
}
inline V curve(V a,V b,V c,V d,double u){
    double v=1-u;return v*v*v*a+3*v*v*u*b+3*v*u*u*c+u*u*u*d;
}
inline double length2d(double a,double b){return std::sqrt(a*a+b*b);}
inline double clamp11(double a){return std::clamp(a,-1.,1.);}
inline C shade(C c,double amount){return C(c.r+amount,c.g+amount,c.b+amount,c.a);}
inline C add(C c,double r,double g,double b){return C(c.r+r,c.g+g,c.b+b,c.a);}
inline C fix(C c){return {std::clamp(c.r,0.f,255.f),std::clamp(c.g,0.f,255.f),std::clamp(c.b,0.f,255.f),c.a};}

// A cardinal spline with a gentler tangent at tight sculptural corners.
struct Band {double x,a,b,c;};
template<size_t N> inline V loft(const Band (&v)[N],double x) {
    int i=std::clamp(int(std::upper_bound(v,v+N,x,[](double x,const Band&b){return x<b.x;})-v)-1,0,int(N)-2);
    auto p=[](const Band&q){return V{q.a,q.b,q.c};};
    const auto &a=v[std::max(0,i-1)],&b=v[i],&c=v[i+1],&d=v[std::min(i+2,int(N)-1)];
    double f=c.x-b.x,u=sat((x-b.x)/f),r=1-u;
    V B=p(b),C=p(c),A=(C-p(a))*(f/(c.x-a.x)),D=(p(d)-B)*(f/(d.x-b.x));
    return B*(r*r*(1+2*u))+C*(u*u*(3-2*u))+A*(r*r*u)-D*(r*u*u);
}

struct Point { V p; C c; };
struct Brush {
    Canvas& c;
    const Frame& f;
    const Actor& a;
    V eye,sun;
    const Sun* stencil=nullptr;
    double k,t,fine,film,close,power;
    Brush(Canvas& C,const Frame& F,const Actor& A):
      c(C),f(F),a(A),eye(f.cam.eye),sun(f.sun),k(c.project(a.spine.p).k),t(f.t),
      fine(smooth(28,205,k)),film(smooth(150,570,k)),close(smooth(400,920,k)),
      power(std::clamp(std::sqrt(k/930.),.16,1.6)){}
    V facing(V p)const{return norm(eye-p);}
    void tile(Point a,Point b,Point d,Point e,double bias=0)const{
        c.quad(a.p,b.p,d.p,e.p,a.c,b.c,d.c,e.c,bias);
    }
    // Local value of the wash. Light on the white plumage is reserved
    // paper. The back catches a much cooler blue even in the direct sun.
    C down(V n,double grey=0,double contact=0,double bounced=0)const{
        double l=dot(n,sun),sky=n.y;
        double v=sat(.05+.67*smooth(-.34,.66,l)+.38*smooth(-.99,.89,sky));
        double m=sat(.07+.58*smooth(-.38,.78,l)+.37*smooth(-.67,.9,sky));
        C white=mix(C(0x8D9EAD),C(0xFFFAE8),v);
        white=mix(white,C(0xFFFCEF),.3*smooth(.2,.98,l));
        white=mix(white,C(0xF5CFAB),(.12+bounced)*smooth(-.37,-1,sky));
        C back=mix(C(0x415D72),C(0xB9C9D0),m);
        back=mix(back,C(0xF0CDA2),.34*smooth(.39,.91,l));
        C q=mix(white,back,sat(grey));
        return mix(q,C(0x374E62),sat(contact));
    }
    C cast(C c,V p,V normal,double strength=1.)const{
        if(!stencil)return c;
        double lit=smooth(-.04,.76,dot(normal,sun));
        double dark=stencil->shade(p)*film*strength*(.29+.71*lit);
        return {mix(c.r,4.+.67*c.r,dark),mix(c.g,6.+.762*c.g,dark),
                mix(c.b,11.+.812*c.b,dark),c.a};
    }
    // One or two cuts of a steel nib. Absolute pressure follows distance
    // more slowly than geometry, as it does in an engraved illustration.
    void nib(V p,V q,double wa,double wb,C col,double bias=.29)const{
        if(col.a<.005)return;
        c.nib(p,q,wa*power,wb*power,col,bias);
    }
    template<class F>void pen(F fn,int count,double size,C col,double bias=.29,double start=.1,double end=.05)const{
        if(col.a<.005)return;
        V p=fn(0.);
        double w=size*start;
        for(int j=1;j<=count;++j){
            double u=j/double(count);V q=fn(u);
            double nw=size*mix(mix(start,end,u),1.,std::pow(sat(4*u*(1-u)),.68));
            nib(p,q,w,nw,col,bias);p=q;w=nw;
        }
    }
    void sweep(V p,V q,V r,V s,double w,C col,double bias=.29,int segs=6,double start=.02,double end=.01)const{
        pen([&](double u){return curve(p,q,r,s,u);},segs,w,col,bias,start,end);
    }
};

inline constexpr unsigned lineDark=0x24303D,lineWarm=0x52413A,paper=0xFFF9E6,
    ivory=0xFFFDEC, lineBlue=0x324E63, shadow=0x657C90;
}
