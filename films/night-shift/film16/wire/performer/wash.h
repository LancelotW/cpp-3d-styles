#pragma once
#include "body.h"
#include <vector>
#include <cstdint>

namespace wire::artist {
// This is all ordinary geometry. A drawing of the geometry in burnt sienna,
// indigo and lamp-black, the brush following the weave or the pull of a seam.
struct Seed {
 uint32_t n;
 uint32_t next(){
   n^=n<<13;n^=n>>17;n^=n<<5;return n;
 }
 double operator()(){return (next()&0xffffff)/16777216.;}
 double operator()(double a,double b){return mix(a,b,(*this)());}
 double sign(){return (*this)()>.5?1.:-1.;}
};
inline constexpr C indigo=0x1b1c26,ink=0x13121b,slate=0x5f6773,chestnut=0x743733,paper=0xffedc9,
                   ember=0xd45421,soot=0x292733,china=0xe7d3a5,carmine=0x93382a,lead=0x79828c;
inline double fourth(double x){x*=x;return x*x;}
inline double bell(double x){double u=1.+x*x;return 1./(u*u);}
inline double press(double a,double b,double x){return bell((x-a)/b);}
inline double grain(double x,double y){
 return .52*sin(x-.53*sin(1.25*y))+ .25*sin(x*2.828+1.46*y-.72)+.15*cos(5.02*y+3.33*x)
        +.08*sin(-9.94*x+8.217*y);
}
inline double ellipse(double x){return sqrt(std::max(0.,1.-x*x));}
inline double cord(double x){return 1.17*x-.17*x*x*x;}
inline double softSin(double x){double s=sin(x);return cord(s);}
inline V bez(V a,V b,V c,double t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline V bez(V a,V b,V c,V d,double t){return mix(bez(a,b,c,t),bez(b,c,d,t),t);}
inline V hermite(V a,V ta,V b,V tb,double t){
 double u=1.-t;
 return a*(u*u*(1+2*t))+b*(t*t*(1+2*u))+(ta*u-tb*t)*(u*t);
}
inline Basis tween(Basis a,Basis b,double t){
 return vertical(norm(mix(a.u,b.u,t)),norm(mix(a.d,b.d,t)));
}

struct Node { V p; C c; };
struct Brush {
 Canvas& c;
 const Actor& a;
 const Frame& f;
 const Camera& cam;
 V sun,sky;
 double t,kbody,kshoe,khead;
 std::vector<Node> sheet;
 Brush(Canvas&paint,const Actor&actor):c(paint),a(actor),f(actor.f),cam(f.cam),sun(f.sun),t(f.t){
   sky=norm(Y-.54*Z+.12*X);kbody=c.project(a.hips).k;kshoe=c.project(a.foot[1].ankle).k;khead=c.project(a.ear).k;
 }
 V eye(V p)const{return norm(cam.eye-p);}
 double scale(V p)const{return cam.project(p).k;}
 double detail(V p,double start,double end)const{return smooth(start,end,scale(p));}
 template<class At,class Dye> void cloth(int m,int n,At at,Dye dye,
                  double orient=1.,bool closed=false,double bias=0.){
   // m rows along u, n around v. Normals use a four-way difference.
   // closed surfaces have a welded ink join.
   sheet.resize((m+1)*(n+1));
   int width=n+1;
   for(int i=0;i<=m;i++){
      double u=i/double(m);Node* row=sheet.data()+width*i;
      for(int j=0;j<=n;j++)row[j].p=at(u,j/double(n));
   }
   for(int i=0;i<=m;i++){
     Node* row=sheet.data()+width*i;Node* prev=i?row-width:row;Node* next=i<m?row+width:row;
     double u=i/double(m);
     for(int j=0;j<=n;++j){
        V du=next[j].p-prev[j].p,dv=row[j==n?(closed?1:n):j+1].p-row[j==0?(closed?n-1:0):j-1].p;
        V normal=norm(cross(du,dv))*orient;
        row[j].c=dye(u,j/double(n),row[j].p,normal);
     }
     if(i>0)for(int j=0;j<n;j++){
        auto &ll=prev[j],&b=row[j],&d=prev[j+1],&e=row[j+1];
        c.quad(ll.p,b.p,e.p,d.p,ll.c,b.c,e.c,d.c,bias);
     }
   }
 }
 template<class F> void trace(F at,int n,double w,C co,double bias=.38,double taper=.18){
    if(w<=.002||co.a<.006)return;
    V l=at(0.);double lw=w*(1.-taper);
    for(int i=1;i<=n;++i){
       double u=i/double(n);
       V r=at(u);
       double rw=w*(1.-taper*fourth(2.*u-1.));
       c.nib(l,r,lw,rw,co,bias);l=r;lw=rw;
    }
 }
 template<class F> void brush(F at,int n,double w,C co,double bias=.29,double taper=.11){
    if(w<=.000001||co.a<.006)return;
    V l=at(0.);double lw=w*(1.-taper);
    for(int i=1;i<=n;++i){
       double u=i/double(n);
       V r=at(u);
       double rw=w*(1.-taper*fourth(2.*u-1.));
       c.taper(l,r,lw,rw,co,bias);l=r;lw=rw;
    }
 }
 void arte(V p,V q,V r,double w,C co,double bias=.35){
   trace([&](double u){return bez(p,q,r,u);},5,w,co,bias,.98);
 }
 C bare(V p,V n,double tint=0,double shadow=0)const{
   V toEye=eye(p);
   double s=dot(n,sun),r=dot(n,toEye),q=dot(n,sky),inked=1.-sat(r);
   double warmth=saturate( .31+.55*s+.12*q+.1*n.y );
   C wash=mix(C(0x623338),C(0xc06947),warmth);
   wash=mix(wash,C(0xeb955b),.7*smooth(-.02,.52,s));
   wash=mix(wash,C(0xffcea0),smooth(.62,1.,s)*.81);
   wash=mix(wash,C(0xfdcf95),smooth(.55,.93,n.y)*.38);
   wash=mix(wash,C(0x995146),tint);
   wash=mix(wash,C(0x62424b),sat(shadow));
   double scatter=.28*fourth(inked)*smooth(.43,.88,s);
   return mix(wash,paper,scatter);
 }
 static double saturate(double x){return sat(x);}
 C wool(V p,V n,double d=0.,double shade=1.,double deep=0.)const{
   V to=eye(p);
   double l=dot(sun,n),v=sat(dot(n,to)),orchard=sat(dot(sky,n));
   C w=mix(C(0x14141e),C(0x323644),sat(.09+.21*n.y+.45*orchard+.36*l+.14*d));
   w=mix(w,C(0x4f5660),sat(.57*smooth(.17,.85,l)+.11*d*sat(n.y+.33)));
   w=mix(w,C(0x945f43),.15*smooth(.84,.995,l));
   w=mix(w,C(0x607286),.39*orchard*orchard);
   w=mix(w,C(0x3c3540),.23*sat(-n.y));
   double light=smooth(-.25,.78,l)*sat(n.y*.74+.63);
   double rim=(.19+.72*light)*sq(1.-v);
   w=mix(w,mix(C(0x576679),C(0xffdeaa),light),rim*.71);
   w=mix(w,C(0x121219),sat(deep));
   return w*(shade*(1.+.096*d));
 }
};
}
