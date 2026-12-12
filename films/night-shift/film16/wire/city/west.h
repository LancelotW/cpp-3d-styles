#pragma once
#include "iron.h"
#include "roofs.h"
namespace wire::town {
// Cass Gilbert's light court faces inland. Copper falls in steep aprons
// from a very narrow flat, with stone gables visible against the metal.
namespace gilbert {
constexpr P o{-72.79,-174.83};
constexpr double eave=75.47,ridge=87.89;
constexpr P pattern[]={{-20.19,-27.43},{20.19,-27.43},{20.19,-12.14},{-1.71,-12.14},
    {-1.71,12.14},{20.19,12.14},{20.19,27.43},{-20.19,27.43}};
constexpr int bays[]={8,3,4,5,4,3,8,11};
constexpr int count=8;
inline P vertex(int i,double inset=.0){
    i=(i+8)%8;
    P e=unit(pattern[(i+1)%8]-pattern[i]),d=unit(pattern[i]-pattern[(i+7)%8]);
    return o+pattern[i]+(d.turn()+e.turn())*inset;
}
inline void massPlan(Map& m){
    using enum Type;
    m.structure({o,40.38,54.86},8.94,Copper,0,8591,1);
    m.structure({o+E*(-10.95),18.48,54.86},eave,Copper,0,8592,1);
    for(int n:{-1,1})m.structure({o+E*9.24+N*(n*19.785),21.9,15.29},eave,Copper,0,8593+n,1);
    m.structure({o+E*(-10.95),8.42,44.12},ridge,Copper,0,8596,1);
    for(int n:{-1,1})m.structure({o+E*7.741+N*(n*19.785),15.03,5.11},ridge,Copper,0,8598+n,1);
}
inline void corner(Brush& s,P p,double z,double scale,C terracotta,C stone){
    double r=.994*scale;
    drum(s,p,z-4.54*scale,z+3.27*scale,r*.81,r*.83,terracotta,stone,8,true);
    drum(s,p,z+2.51*scale,z+2.93*scale,r*1.03,r*1.01,stone,stone,8);
    drum(s,p,z+3.28*scale,z+3.69*scale,r*.972,r*.996,terracotta,stone,8);
    drum(s,p,z+3.74*scale,z+7.753*scale,r*1.04,r*.069,s.wash(0x5e8c86,p,z,.81),0x5f6267,8);
    s.p.line(W(p,z+7.51*scale),W(p,z+8.83*scale),.141*scale,0x644548);
    s.p.dot(W(p,z+8.45*scale),.191*scale,stone);
}
inline void dormer(Brush& s,P p,P along,P normal,double base,double scale,C clay,C stone,C glass,bool high){
    Patch a{p,along*scale,normal*scale,base};
    auto v=[&](double x,double y,double h){return a.a(x,y,h*scale);};
    V bl=v(-1.26,.0,.0),br=v(1.26,.0,.0),t=v(0.,0.,4.14),tl=v(-1.26,.0,2.46),tr=v(1.26,0.,2.46);
    V l=v(-1.26,-1.987,2.41),r=v(1.26,-1.987,2.41),u=v(.0,-2.36,4.07);
    s.p.quad(bl,br,tr,tl,clay);
    s.p.tri(tl,tr,t,clay);
    s.p.tri(bl,tl,l,0x604847);
    s.p.tri(br,tr,r,0x6d5148);
    s.p.quad(tl,t,u,l,0x416469);s.p.quad(tr,t,u,r,0x40635f);
    s.p.line(tl,t,.287*scale,stone);s.p.line(tr,t,.287*scale,stone);
    s.p.line(t,u,.117*scale,stone);
    s.p.quad(v(-.77,.104,.21),v(.77,.104,.21),v(.77,.104,2.01),v(-.77,.104,2.01),glass);
    s.p.tri(v(-.77,.104,2.01),v(.77,.104,2.01),v(.0,.104,2.71),glass);
    s.p.line(v(0,.121,.0),v(0,.121,2.39),.118*scale,stone);
    s.p.line(bl,br,.214*scale,stone);
    s.p.line(bl,tl,.244*scale,stone);
    s.p.line(br,tr,.244*scale,stone);
    if(!high){
        s.p.dot(v(0.,.14,3.21),.262*scale,0x544143);
        s.p.line(t,t+Y*.757*scale,.152*scale,stone);
        s.p.dot(t+Y*.713*scale,.156*scale,stone);
        for(int j:{-1,1}){
            V a=v(1.289*j,.172,2.42);
            s.p.line(a,a+Y*1.08*scale,.199*scale,clay);
            s.p.dot(a+Y*1.015*scale,.191*scale,stone);
        }
    }
}
inline void paint(Brush& s){
    if(!s.see(o,83.,47.))return;
    auto& p=s.p;
    C stone=s.wash(0xf6d2a2,o,86.,.73);
    C clay=s.wash(0xd49a66,o,81.,.744);
    C warm=s.wash(0xb7754b,o,77.,.71);
    C dark=s.wash(0x4a3d43,o,78.,.73);
    C glass=s.wash(0x364c60,o,71.,.69);
    C copper=s.wash(0x4e8780,o,83.1,.733);
    C bright=s.wash(0x93b0a1,o,85.,.67);
    auto court=o+E*8.37;
    s.rect({court,23.27,27.24},8.94,0x57474c);
    s.rect({court,22.97,26.93},9.36,0x5a5056);
    for(int i=0;i<7;i++){
        P p=court+N*((i-3)*3.11);
        s.solid({p,7.83,1.49},9.36,10.38,0x8b9490,0x564950,ink);
        s.pen(p-E*3.9,p+E*3.9,10.4,.71,0xc6b299);
    }
    s.edge(o+P{20.19,-12.14},o+P{20.19,12.14},-.19,8.941,0xab795e);
    s.p.pen(W(o+P{20.19,-12.14},9.13),W(o+P{20.19,12.14},9.13),.75,stone);
    for(int side=0;side<count;side++){
        P a=vertex(side),b=vertex(side+1),d=unit(b-a),v=-d.turn();
        double span=size(b-a);int n=bays[side];double each=span/n;
        bool inside=side>=2&&side<=4;
        double ground=inside?8.94:-.127;
        double k=s.detail((a+b)*.5,51.);
        int edge=side?side:8;
        P ca=vertex(side,-.258),cb=vertex(side+1,-.258);
        P tl=vertex(side,5.47),tr=vertex(side+1,5.47);
        bool view=dot2(s.eye-a,v)>-.41;
        double lit=sat(dot2(s.light.to,v));
        double sh=s.light.query((a+b)*.5,77.3);
        C bodyBase=darken(mix(C(0xb8754b),C(0xefbb85),lit),sh*.74);
        C face=mix(bodyBase,dark,inside?.44:.03);
        auto loc=[&](double x,double h,double out=.0){return W(a+d*x+v*out,h);};
        if(view){
            Mass m{{(a+b)*.5-v*.73,span,1.46,d},ground,eave,hash(edge,804),Type::Copper,inside?C(0xb38268):C(0xe8ac70),1};
            windowWall(s,m,a,b,k);
            if(!inside){
                s.edge(a+v*.163,b+v*.163,-.03,8.88,s.wash(0xdab68f,a,3.7,.722));
                for(int j=0;j<n;j++){
                    double x=(j+.5)*each;
                    double height=(side==7&&j==5)?7.28:5.84;
                    P c=a+d*x+v*.198;
                    s.edge(c-d*each*.332,c+d*each*.332,.14,height,0x443a42);
                    s.pen(c-d*each*.37,c+d*each*.37,height+.109,.71,stone);
                    p.line(loc(x,.277,.24),loc(x,height,.24),.138,clay);
                }
            }
            for(int i=0;i<=n;i++){
                double x=i*each;
                P q=a+d*x;
                auto tint=[&](C color,double h){return s.wash(color,q,h,.803);};
                double w=i==0||i==n?.74:.447;
                C raw=mix(C(0xc88552),C(0xeeb770),lit);
                p.taper(loc(x,8.12,.196),loc(x,63.29,.196),w,w*1.21,tint(raw,45.));
                p.pen(loc(x-w*.43,8.431,.261),loc(x-w*.43,65.1,.261),.627,dark,.324);
                p.line(loc(x,59.9,.383),loc(x,74.32,.383),w*1.379,face);
                p.line(loc(x,68.62,.51),loc(x,74.417,.51),w*.549,stone);
                p.line(loc(x-.241,65.11,.416),loc(x-.241,72.74,.416),.176,clay);
                p.line(loc(x+.244,65.11,.415),loc(x+.244,72.74,.415),.162,clay);
                p.line(loc(x,71.84,.473),loc(x,75.33,.473),.378,stone);
                p.dot(loc(x,73.7,.47),.443,stone);
                p.dot(loc(x,75.48,.58),.321,stone);
                if(i<n){
                    double y=x+each*.5;
                    V left=loc(x+.74,68.41,.287),right=loc(x+each-.74,68.41,.287);
                    V up=loc(y,71.14,.287);
                    p.tri(left,right,up,glass);
                    p.quad(left,right,right-Y*3.6,left-Y*3.6,glass);
                    p.line(left,up,.286,stone);
                    p.line(right,up,.286,stone);
                    p.line(left,left-Y*3.61,.226,clay);
                    p.line(right,right-Y*3.61,.226,clay);
                    p.line(loc(y,64.72,.417),loc(y,69.78,.417),.17,clay);
                    p.line(loc(y-1.0,67.623,.379),loc(y+1.,67.623,.379),.149,clay);
                    p.dot(loc(y,69.797,.386),.36,stone);
                    p.dot(loc(y,69.817,.543),.148,ink);
                    p.line(loc(x+.43,72.48,.249),loc(x+each-.41,72.48,.249),.726,warm);
                    for(int j=0;j<3;j++)p.dot(loc(x+(j+1)*each*.25,72.42,.655),.243,clay);
                }
            }
            for(double h:{8.46,11.72,58.6,62.24,64.21,71.72,73.63,74.893}){
                p.line(loc(.0,h,.336),loc(span,h,.336),.296,clay);
                p.line(loc(.0,h+.246,.376),loc(span,h+.246,.376),.185,stone);
                p.pen(loc(.0,h-.237,.389),loc(span,h-.237,.389),.619,dark);
            }
        }
        V f0=W(ca,eave),f1=W(cb,eave),u0=W(tl,ridge),u1=W(tr,ridge);
        C lead=mix(copper,bright,.094+.32*lit);
        C slope=mix(lead,dark,inside?.23:.041);
        p.quad(f0,f1,u1,u0,slope,tint(slope,-3.),tint(slope,14.),tint(slope,4.));
        p.pen(f0,f1,.91,stone,.31);
        p.pen(u0,u1,1.23,bright,.33);
        p.pen(f0,u0,1.31,dark,.338);
        int ribs=max(1,int(span/.683));
        for(int j=1;j<ribs;j++){
            double v=j/double(ribs);
            V a=mix(f0,f1,v),b=mix(u0,u1,v);
            p.pen(a,b,.569,dark.alpha(.49),.181);
            if(j%3)p.pen(a+axis(d)*.115,b+axis(d)*.115,.513,bright.alpha(.56),.239);
        }
        for(double y:{.062,.481,.713,.962})p.pen(mix(f0,u0,y),mix(f1,u1,y),.551,dark.alpha(.72),.212);
        if(!inside){
            for(int i=0;i<n;i++){
                double u=(i+.5)/n;
                P z=mixP(ca,cb,u);
                dormer(s,z+v*.136,d,v,eave+.039,(i==0||i==n-1)?1.171:1.,clay,stone,glass,false);
                if(i%2==0){
                    P upper=mixP(z,mixP(tl,tr,u),.524);
                    dormer(s,upper+v*.255,d,v,eave+6.441,.736,lead,bright,ink,true);
                }
            }
            for(int j=1;j<n;j++)if(j%3==1){
                double u=j/double(n);
                P q=mixP(ca,cb,u);corner(s,q,eave-.07,.593,clay,stone);
            }
        }
        if(side!=3&&side!=4)corner(s,ca,eave+.7,1.019,clay,stone);
    }
    C slate=s.wash(0x64706c,o,ridge,.73);
    s.rect({o-E*10.95,7.543,43.92},ridge,slate);
    for(int i:{-1,1}){
        s.rect({o+E*5.51+N*(19.785*i),18.42,4.391},ridge,slate);
        for(int j=-3;j<4;j++){
            double y=19.785*i;
            Rect vent{o+E*(j*2.31+4.69)+N*y,1.843,2.22};
            s.solid(vent,ridge,ridge+.801,s.wash(0xb9b28d,vent.p,ridge+.81),clay,dark);
            s.pen(vent.j(),vent.l(),ridge+.814,.69,ink);
        }
        P u=o+P{-10.9,17.841*i};
        s.solid({u,4.877,5.305},ridge,ridge+1.423,clay,clay,dark);
        for(int z:{-1,1})for(int q:{-1,1}){
            P p=u+P{z*1.21,q*1.276};
            drum(s,p,ridge+1.38,ridge+3.863,.571,.469,clay,ink,8);
        }
    }
    Rect lantern{o-E*11.162,5.56,21.97};
    s.solid(lantern,ridge,ridge+1.471,slate,dark,dark);
    for(int j=-8;j<=8;j++){
        P q=lantern.a(.0,j*1.18);
        s.line(q-E*2.36,q+E*2.36,ridge+1.571,.847,j%5==1?bright:glass);
        s.pen(q-E*2.49,q+E*2.49,ridge+1.736,.516,stone);
    }
    P p0=lantern.q()+P{-.581,-2.38};
    p.line(W(p0,ridge+1.49),W(p0,ridge+6.716),.127,ink);
    p.line(W(p0,ridge+5.21),W(p0-E*1.71,ridge+5.21),.104,ink);
    p.pen(W(p0,ridge+5.865),W(o-E*10.91-N*18.8,ridge+2.91),.427,C(0x2e3442,.641));
}
}
}
