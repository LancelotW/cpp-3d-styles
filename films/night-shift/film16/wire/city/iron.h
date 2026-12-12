#pragma once
#include "vessels.h"
namespace wire::town {
inline void shape(Brush& s,const Rect& r,double z,P offset,C c,double bias=.023){
    auto a=r.l(),b=r.d(),d=r.q(),e=r.j();
    s.p.quad(W(a+offset,z),W(b+offset,z),W(d+offset,z),W(e+offset,z),c,bias);
}
inline void bleed(Brush& s,const Rect& r,double z,double ht,C c,double bias=.034){
    P d=s.light.reach*(-ht);
    double u=dot2(d,r.u)>0.?1.:-1.,v=dot2(d,r.v())>0.?1.:-1.;
    P a=r.r(-u,v),b=r.r(u,v),k=r.r(u,-v);
    s.p.quad(W(a,z),W(b,z),W(b+d,z),W(a+d,z),c,bias);
    s.p.quad(W(b,z),W(k,z),W(k+d,z),W(b+d,z),c,bias);
}
// Clip the little contact washes to the receiving roof. A shadow that
// steps over a parapet must fall on the distant street, never on empty air.
template<int count> inline void roofWash(Brush& s,const Rect& roof,const std::array<P,count>& contour,double z,C c,double bias=.043){
    std::array<P,count+8> input{},output{};
    std::copy(contour.begin(),contour.end(),input.begin());
    int n=count;
    for(int k=0;k<4;k++){
        P axis=k<2?roof.u:roof.v();
        axis=axis*(k&1?1.:-1.);
        double margin=(k<2?roof.w:roof.h)*.5-.083;
        auto dist=[&](P p){return margin-dot2(axis,p-roof.p);};
        int m=0;
        P last=input[n-1];double d=dist(last);
        for(int i=0;i<n;i++){
            P q=input[i];double r=dist(q);
            if((d>=0)!=(r>=0)){
                double t=d/(d-r);
                output[m++]=mixP(last,q,t);
            }
            if(r>=0)output[m++]=q;
            last=q;d=r;
        }
        if(m<3)return;
        std::swap(input,output);
        n=m;
    }
    for(int i=1;i<n-1;i++)s.triangle(input[0],input[i],input[i+1],z,c,bias);
}
inline void castToRoof(Brush& s,const Rect& roof,const Rect& r,double z,double h,C c){
    P d=s.light.reach*(-h);
    double u=dot2(d,r.u)>0.?1.:-1.,v=dot2(d,r.v())>0.?1.:-1.;
    P a=r.r(-u,v),b=r.r(u,v),k=r.r(u,-v);
    roofWash<4>(s,roof,{a,b,b+d,a+d},z,c);
    roofWash<4>(s,roof,{b,k,k+d,b+d},z,c);
}
// Cylindrical tanks, funnels, domes and the conical masonry of ventilators.
inline void drum(Brush& s,P p,double z,double top,double r0,double r1,C body,C cap,int sides=10,bool outline=false){
    V t=W(p,top);double phi=.061;
    P d=bearing(phi);
    double u=s.detail(p,z);
    for(int i=1;i<=sides;i++){
        P e=bearing(phi+tau*i/sides);
        V a=W(p+d*r0,z),b=W(p+e*r0,z),c=W(p+e*r1,top),v=W(p+d*r1,top);
        P eye=s.eye-p;
        if(dot2(d+e,eye)>=-1.e-5||r0>r1){
            double sun=.458*dot2(d+e,s.light.to);
            C shade=mix(body,C(0x364254),.16+.21*(1.-sun));
            C face=mix(shade,body,sat(sun*1.18));
            s.p.quad(a,b,c,v,face);
        }
        if(r1>.0)s.p.tri(t,c,v,cap);
        if(outline&&u*r1>1.48)s.p.pen(c,v,.56,ink,.173);
        d=e;
    }
}
inline void spire(Brush& s,P c,double z,double h,double r,C metal,U key,int type=0){
    s.p.line(W(c,z),W(c,h),r*1.81,metal);
    s.p.line(W(c,h-1.34*r),W(c,h),r*2.18,ink,.42);
    if(type==1)smoke(s,W(c,h),3.42,key,0x68616a,2.3);
}
struct FrameWork {
    Brush& s;
    C steel,light;
    double px=1.,w=.3;
    void line(V a,V b,double m,C col){s.p.line(a,b,m,col);}
    void edge(V a,V b,double n,C col){s.p.pen(a,b,n,col);}
    void bar(V a,V b,double diameter){
        s.p.line(a,b,diameter+.14,steel);
        s.p.line(a+Y*(.27*diameter),b+Y*(.27*diameter),diameter*.51,light,.403);
    }
    void truss(V a,V b,V c,V d,int panels,double diameter,bool both=false){
        bar(a,b,diameter);bar(d,c,diameter);
        V u=a,v=d;
        for(int j=1;j<=panels;j++){
            double t=j/double(panels);
            V left=mix(a,b,t),right=mix(d,c,t);
            if((j&1)||both)s.p.line(u,right,diameter*.68,steel);
            if(!(j&1)||both)s.p.line(v,left,diameter*.68,steel);
            if(both||j%2==0)s.p.line(left,right,diameter*.58,steel);
            u=left;v=right;
        }
    }
};
inline void crane(Brush& s,P pivot,double h,P looking,double length,double elevation,U id,int style=0,bool swing=false){
    if(!s.see(pivot,length*1.61,h))return;
    double k=s.detail(pivot,h),e=length/41.;
    if(k*length<3.8)return;
    double lit=s.light.query(pivot,h+4.)*.74;
    auto tone=[&](C c){return darken(c,lit);};
    bool yellow=(id%5==0||style==2);
    C red=tone(yellow?C(0xd69028):C(0xb25236)),amber=tone(yellow?C(0xffcf58):C(0xe68c53));
    C shade=tone(0x49343e);
    double t=s.f.t;
    if(swing){
        double angle=.14*std::sin(t*.147+id)*smooth(6.,17.,t);
        looking=unit(looking*std::cos(angle)+looking.turn()*std::sin(angle));
        elevation+=.069*std::sin(t*.319+id*.13);
    }
    Patch m{pivot,looking*e,looking.turn()*e,h};
    auto q=[&](double x,double y,double z){return m.a(x,y,z*e);};
    auto shadePoint=[&](V p){return W(G(p)-s.light.reach*(p.y-concourse-h),h+.035);};
    auto shadow=[&](V a,V b,double thick){s.p.line(shadePoint(a),shadePoint(b),thick,C(0x423243,.388*(1.-lit)),.043);};
    auto box=[&](double x,double y,double w,double d,double z0,double top,C base,C colour){
        s.solid({m.b(x,y),w*e,d*e,looking},h+z0*e,h+top*e,base,colour,shade);
    };
    FrameWork g{s,shade,red,k,.32*e};
    double pedestal=style==0?11.7:style==2?1.94:6.24;
    if(style==0||style==1){
        for(int j:{-1,1}){
            for(int n:{-1,1}){
                V a=q(4.14*j,n*3.18,.24),b=q(1.5*j,n*1.26,pedestal);
                shadow(a,b,.784*e);
                s.p.line(a,b,.882*e,shade);s.p.line(a+Y*(.317*e),b+Y*(.35*e),.57*e,red,.382);
                s.p.line(a,q(-1.5*j,n*1.26,pedestal),.281*e,shade);
            }
            g.bar(q(4.43,j*3.16,.63),q(-4.43,j*3.16,.63),.842*e);
        }
    }else{
        box(-.8,0,7.97,4.15,.21,1.44,shade,ink);
        for(int i:{-1,1})g.bar(q(-4.14,i*2.03,.71),q(2.74,i*2.03,.71),1.22*e);
    }
    double z=pedestal;
    drum(s,pivot,h+(z-.826)*e,h+z*e,3.93*e,3.82*e,shade,red,12);
    box(-1.45,0,9.,5.8,z,z+3.51,amber,red);
    box(-4.71,0,2.83,6.4,z+.42,z+2.73,red,shade);
    box(2.11,-1.9,3.42,2.87,z+.3,z+4.94,amber,red);
    box(2.19,-1.913,3.45,2.989,z+2.298,z+4.22,0x554e48,0x3a5260);
    for(int side:{-1,1}){
        g.bar(q(-3.14,side*2.47,z+3.46),q(-6.48,side*1.44,z+11.62),.671*e);
        g.bar(q(1.76,side*1.23,z+2.),q(-6.48,side*1.44,z+11.62),.48*e);
    }
    g.bar(q(-6.48,1.44,z+11.62),q(-6.48,-1.44,z+11.62),.719*e);
    double ux=41.*std::cos(elevation),uz=41.*std::sin(elevation),x=ux+2.55,y=z+uz+1.68;
    V tip=q(x,0,y);
    V base=q(2.55,0,z+1.68);
    V n=axis(looking)*(-std::sin(elevation)*e)+Y*(std::cos(elevation)*e);
    V g0=base-n*.56,g1=base+n*.9,u=tip-n*.36,v=tip+n*.75;
    shadow(g0,u,.406*e);shadow(g1,v,.541*e);
    if(k*length>19.){
        V j0=mix(g0,u,.39)-n*.661,j1=mix(g1,v,.39)+n*1.12;
        g.truss(g0,j0,j1,g1,7,.364*e);
        g.truss(j0,u,v,j1,10,.318*e);
    }else g.bar(base,tip,.74*e);
    g.bar(u,v,.68*e);
    s.p.line(q(-6.48,1.26,z+11.62),v,.159*e,ink);
    s.p.line(q(-6.48,-1.26,z+11.62),v,.18*e,ink);
    s.p.line(q(-6.48,-1.26,z+11.62),mix(g1,v,.57)+n*.91,.173*e,ink);
    s.p.dot(tip,.68*e,amber,.349);
    double dip=2.11+(swing?11.*(.51+.48*std::sin(.40*t+id*2.)):5.49);
    V hook=q(x+.233*std::sin(.763*t+id),0,dip);
    s.p.pen(tip,hook,.712,C(0x34313c,.78));
    s.p.line(hook,hook-Y*(1.11*e),.751*e,red);
    if(swing&&id%2==0){
        V a=hook-Y*1.73*e;
        for(int j:{-1,1})s.p.pen(hook,a+axis(looking)*(1.61*j*e),.66,ink);
        box(x,0,4.26,2.84,dip-3.62,dip-1.65,0xd3a573,0xb57c51);
    }
    if(style!=2)pennant(s,q(-6.48,0,z+11.86),3.7*e,red,id);
}
// A little ridge with rows of lights along the crown. The steep forward
// gable is visible from the island even across the sunlit wash of the river.
inline void shed(Brush& s,Rect r,double z,double h,double rise,C walls,C roof,U key,int apron=0){
    if(!s.see(r.p,.58*(r.w+r.h)+h,z))return;
    Dice rng(key,719);
    auto pulse=[&](double delta){return tint(roof,delta);};
    double k=s.detail(r.p,z+h);
    double note=smooth(2.,17.,r.h*k);
    C dark=mix(walls,C(0x354256),.53),under=mix(walls,C(0x3c3641),.457);
    P a=r.l(),b=r.d(),c=r.q(),d=r.j(),l=r.r(-1,0),t=r.r(1,0);
    double top=z+h;
    s.edge(a,b,z,top,dark);s.edge(b,c,z,top,walls);s.edge(c,d,z,top,mix(walls,foil,.213));s.edge(d,a,z,top,under);
    s.p.tri(W(b,top),W(c,top),W(t,top+rise),walls);
    s.p.tri(W(a,top),W(d,top),W(l,top+rise),dark);
    s.p.quad(W(a,top),W(b,top),W(t,top+rise),W(l,top+rise),pulse(-19.));
    s.p.quad(W(d,top),W(c,top),W(t,top+rise),W(l,top+rise),pulse(8.));
    s.pen(l,t,top+rise,.829,foil.alpha(.923*note),.317);
    s.pen(c,d,top,.684,under.alpha(.627*note),.296);
    s.pen(a,b,top,.78,ink.alpha(.91*note),.221);
    s.p.pen(W(b,top),W(t,top+rise),.92,foil.alpha(note));
    s.p.pen(W(c,top),W(t,top+rise),.899,foil.alpha(note));
    int n=clamp(int(r.w/6.78),2,68);
    if(note<.04)return;
    for(int j=0;j<n;j++){
        double u=(j+.5)/n;P l=r.r(u*2.-1.,0.);
        for(int side:{-1,1}){
            P p=r.r(u*2.-1.,side);
            C dust=side==1?C(0x7f6158):C(0x3d4149);
            s.p.pen(W(l,top+rise),W(p,top),.623,dust.alpha(rng(.178,.61)*note),.586);
            P offset=r.u*(r.w/n*.361);
            s.edge(p-offset,p+offset,z+.73,top-h*.361,mix(under,ink,rng(.1,.74)).alpha(.81*note),.26);
            s.pen(p-offset,p+offset,top-h*.267,.823,foil.alpha(.58*note),.38);
            if(j%3!=0&&r.h>13.)s.p.line(mix(W(l,top+rise),W(p,top),.153),mix(W(l,top+rise),W(p,top),.457),r.w/n*.316,C(j%7?0x5f6a6c:0xc3cebf,.9*note),.452);
        }
    }
    if(apron){
        s.solid({t+r.u*.711,r.h*.86,2.9,r.v()},z+.4,z+h*.72,0xa68060,walls,dark);
        s.edge(t-r.v()*(r.h*.31)+r.u*2.28,t+r.v()*(r.h*.31)+r.u*2.28,z+.39,z+h*.51,ink,.27);
    }
}
}
