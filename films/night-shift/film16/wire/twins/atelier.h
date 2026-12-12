#pragma once
#include "../api.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <vector>

namespace wire::twins {
using std::abs;
using std::min;
using std::max;
using std::clamp;
constexpr C ink=0x302f39,black=0x242834,slate=0x4a5867,blue=0x708595,pewter=0xa6a9a8;
constexpr C nickel=0xd6c8ae,bronze=0xaf7952,cream=0xffedbd,white=0xfff2d6;
constexpr double hside=side*.5,frontLength=side-2*cornerCut,hface=frontLength*.5;
constexpr double inch=.0254,bay=40*inch,towerRadius=hside*1.414213562373095;
constexpr double cut=.70710678118654752*cornerCut;
constexpr V origin{span*.5,plaza,0};
inline double sq(double x){return x*x;}
inline double frac(double x){return x-std::floor(x);}
inline double centred(double x){return x-std::floor(x+.5);}
inline double bump(double q){q=max(0.,1-q*q);return q*q;}
inline double band(double x,double l,double r,double a){return sat(.5+(x-l)/a)*sat(.5+(r-x)/a);}
inline double stroke(double x,double half,double px){
    double a=max(1.e-6,px);return min(1.,(min(half,x+a*.5)-max(-half,x-a*.5))/a>0?
      (min(half,x+a*.5)-max(-half,x-a*.5))/a:0.);
}
inline uint32_t scramble(uint32_t x){
    x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;
}
inline double hash(int i,int j=0,int k=0){
    return scramble(uint32_t(i)*0x1e35a7bdu+uint32_t(j)*0xbc6ef373u+uint32_t(k)*0x2c1b3c6du+0xcc6746e9u)*2.3283064365386963e-10;
}
struct R {
    uint32_t state;
    R(int i=0,int j=0):state(scramble(0xf385193cu+uint32_t(i)*0x2a02fd95u+uint32_t(j)*0x9e3779b9u)){}
    double operator()(){return scramble(state+=0x9e3779b9u)*2.3283064365386963e-10;}
    double operator()(double a,double b){return mix(a,b,(*this)());}
    double sign(){return (*this)()>.5?1.:-1.;}
};
inline double cubic(double x){return x*x*(3.-2*x);}
inline double noise(double x,int k){
    int i=int(std::floor(x));
    return mix(hash(i,k),hash(i+1,k),cubic(x-i))-.5;
}
inline double noise(double x,double y,int k){
    int i=int(std::floor(x)),j=int(std::floor(y));
    double u=cubic(x-i),v=cubic(y-j);
    return mix(mix(hash(i,j,k),hash(i+1,j,k),u),mix(hash(i,j+1,k),hash(i+1,j+1,k),u),v)-.5;
}
inline C add(C k,double q){return {k.r+q,k.g+q,k.b+q};}
inline C bleach(C k,double amount){return mix(k,white,sat(amount));}
inline C dark(C k,double amount){return mix(k,ink,sat(amount));}
inline V perp(V n){return {n.z,0,-n.x};}
inline V hori(V d){return {d.x,0,d.z};}
inline V rotate(V p,V axis,double a){
    double s=std::sin(a),c=std::cos(a);return p*c+cross(axis,p)*s+axis*(dot(axis,p)*(1.-c));
}
inline V G(double u,double v,double y=0){return origin+gridE*u+gridN*v+Y*y;}
struct Basis{
    V o,u=X,v=Y,w=Z;
    V p(double x=0,double y=0,double z=0)const{return o+u*x+v*y+w*z;}
    V d(double x,double y,double z)const{return u*x+v*y+w*z;}
    V inverted(V q)const{q-=o;return {dot(q,u),dot(q,v),dot(q,w)};}
    V from(V q)const{return {dot(q,u),dot(q,v),dot(q,w)};}
    Basis off(double x,double y,double z)const{return {p(x,y,z),u,v,w};}
    Basis spun(double a)const{
        double c=cos(a),s=sin(a);return {o,u*c+w*s,v,w*c-u*s};
    }
    Basis lean(double a)const{
        double c=cos(a),s=sin(a);return {o,u*c+v*s,v*c-u*s,w};
    }
};
struct Tower{
    bool northward;
    V o;
    int seed;
    Tower(bool n):northward(n),o(n?north:south),seed(n?3481:707){}
    double dir()const{return northward?-1.:1.;}
    V remote()const{return northward?south:north;}
    V corner()const{return o+X*(dir()*diagonal);}
    Basis ledge()const{return {corner(),X*(-dir()),Y,Z};} // +x walks inward
    Basis grid()const{return {o,gridE,Y,gridN};}
    bool isLaunch(V n)const{return n.x*dir()>.99;}
    V shadow(V p,V sun)const{return p-sun*((p.y-o.y)/sun.y);}
};
inline bool within(V p,V o,double extra=0){
    V d=p-o;
    return abs(dot(d,gridE))<=hside+extra&&abs(dot(d,gridN))<=hside+extra&&
        max(abs(d.x),abs(d.z))<=diagonal+extra;
}
inline double px(const Frame& f,V p){return f.cam.focal/max(.028,f.cam.depth(p));}
inline bool window(const Frame& f,V a,V u,V v,V w,double pad=10){
    int mask=31;
    double r=f.cam.focal;
    for(int i:{-1,1})for(int j:{-1,1})for(int k:{-1,1}){
        V d=(a-f.cam.eye)+u*i+v*j+w*k;
        double z=dot(d,f.cam.forward),x=dot(d,f.cam.right)*r,y=dot(d,f.cam.up)*r;
        int here=z<.028;
        if(x<-(f.cam.cx+pad)*z)here|=2;
        if(x>(designW-f.cam.cx+pad)*z)here|=4;
        if(y>(f.cam.cy+pad)*z)here|=8;
        if(y<-(designH-f.cam.cy+pad)*z)here|=16;
        mask&=here;if(!mask)return true;
    }
    return false;
}
// Small masonry and equipment blocks have a different warm rim on each face.
struct Relief;
struct Studio{
    Relief* relief=nullptr;
    bool collecting=false;
    Canvas& c;
    const Frame& f;
    V sun,eye;
    Studio(Canvas& c,const Frame& f):c(c),f(f),sun(f.sun),eye(f.cam.eye){}
    double scale(V a)const{return px(f,a);}
    bool seen(V a,double r)const{return c.visible(a,r);}
    C shade(C k,V n,double scale=.87)const{
        double light=dot(n,sun),sky=.5+.5*n.y;
        C shadow=mix(dark(k,.32),C(0x626e83),.139);
        C base=mix(shadow,k,sat(.68*sky+.39*max(light,0.)));
        return mix(k,mix(base,cream,sat(light)*.31),scale);
    }
    void rect(const Basis& b,double left,double y,double right,double top,double z,C k,double bias=0)const{
        c.quad(b.p(left,y,z),b.p(right,y,z),b.p(right,top,z),b.p(left,top,z),k,bias);
    }
    void slab(const Basis& b,double x0,double x1,double z0,double z1,double y,C k,double bias=0)const{
        c.quad(b.p(x0,y,z0),b.p(x1,y,z0),b.p(x1,y,z1),b.p(x0,y,z1),k,bias);
    }
    void block(const Basis& b,V centre,V size,C k,double tint=.88,double rim=0)const{
        V m=b.p(centre.x,centre.y,centre.z);
        V d=eye-m;
        V x=b.u*(size.x*.5),y=b.v*(size.y*.5),z=b.w*(size.z*.5);
        auto panel=[&](V h,V a,V q,V n,double half){
            double g=dot(d,n),s=g>=0?1.:-1.;
            if(abs(g)<half)return;
            auto t=m+h*s;
            C coat=shade(k,n*s,tint);
            c.quad(t+a+q,t-a+q,t-a-q,t+a-q,coat);
            if(rim>0){
                c.pen(t+a+q,t-a+q,rim,(dot(n*s,sun)>.32?cream:ink).alpha(.57),.13);
                c.pen(t+a+q,t+a-q,rim,ink.alpha(.43),.16);
            }
        };
        panel(x,z,y,b.u,size.x*.5);panel(y,x,z,b.v,size.y*.5);panel(z,x,y,b.w,size.z*.5);
    }
    void arc(const Basis& b,double x,double y,double z,double rx,double ry,double start,double stop,double thick,C k,int n=24)const{
        auto at=[&](double q){return b.p(x+rx*cos(q),y+ry*sin(q),z);};
        V a=at(start);
        for(int i=1;i<=n;i++){V d=at(mix(start,stop,i/double(n)));c.line(a,d,thick,k);a=d;}
    }
    void plate(V centre,V a,V b,C k,int n=28,double bias=0)const{
        V p=centre+a;
        for(int i=1;i<=n;i++){
            double t=i*tau/n;
            V q=centre+a*cos(t)+b*sin(t);
            c.tri(centre,p,q,k,bias);p=q;
        }
    }
    void tube(V a,V b,double r,C k,int sides=10,bool caps=true,double bias=0)const{
        V d=norm(b-a),u=norm(cross(d,abs(d.y)>.89?X:Y)),v=cross(d,u);
        V prev=u*r;
        for(int i=1;i<=sides;i++){
            double t=i*tau/sides;
            V z=(u*cos(t)+v*sin(t))*r;
            V n=norm(prev+z);
            if(dot(n,eye-a)>0)c.quad(a+prev,b+prev,b+z,a+z,shade(k,n),bias);
            if(caps){
                if(dot(eye-b,d)>0)c.tri(b,b+prev,b+z,shade(k,d),bias);
                if(dot(eye-a,d)<0)c.tri(a,a+prev,a+z,shade(k,-d),bias);
            }
            prev=z;
        }
    }
};
} // namespace wire::twins
