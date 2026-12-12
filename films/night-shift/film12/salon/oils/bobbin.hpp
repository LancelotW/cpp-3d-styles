#pragma once
#include "gold.hpp"
namespace oils {
// Openwork reticella. The scallops are sections of the same moving edge.
// Tiny bridges, overcast wheels and needle loops sit between them.
inline void needleLace(const Pen& p,Arc edge,int n,double drop,double light,int seed,bool gossamer=true){
    Rand rnd(seed);
    double sign=drop>0?1:-1;
    auto pen=[&](int j,double alpha=1.){
        constexpr C colors[]={0x5c412c,0xb19268,0xe4ce9f,0xfbf1cc,0xfff9da};
        return (colors[j]*light).alpha(alpha);
    };
    p.stroke(edge+V(.33,1.26),pen(0,.91),4.1);
    p.stroke(edge,pen(2),3.62);
    p.stroke(edge+V(-.41,-.73),pen(4,.87),1.24);
    for(int i=0;i<n;i++){
        double a=i/double(n),b=(i+1.)/n;
        double d=drop*rnd(.85,1.1)*(i%2?.91:1.);
        V px=edge.at(a),py=edge.at(b),along=unit(py-px),normal=perp(along)*sign;
        double scale=len(py-px);
        if(scale<2)continue;
        auto at=[&](double u,double v){
            double t=lerp(a,b,u);
            return edge.at(t)+perp(edge.dir(t))*(d*v);
        };
        V left=at(.04,.19),right=at(.97,.21),end=at(.51,1.02);
        Arc A{left,at(-.129,.58),at(.27,.93),end};
        Arc B{end,at(.74,.94),at(1.18,.51),right};
        Path net;net.M(px).L(left).arc(A).arc(B).L(py).close();
        p.fill(net,pen(2,gossamer?.13:.38));
        p.stroke(net,pen(0,.72),2.);
        p.stroke(net,pen(3,rnd(.67,.96)),1.28);
        p.stroke(Arc{at(.0,.23),at(.2,.11),at(.81,.14),at(1,.23)},pen(3),1.47);
        p.stroke(Arc{px,at(.26,.11),at(.82,.06),py},pen(2,.81),.72);
        V center=at(.5,.55);
        for(int j=0;j<7;j++){
            double k=j/6.;
            p.line(at(k,.015),at(1.-k,.31),pen(1,.77),.84);
            p.line(at(k,.018),at(.5+(k-.5)*.87,.36),pen(4,.87),.74);
            auto side=j<3?A:B;
            V tip=side.at((j%3+.5)/3.);
            p.line(tip,center,pen(3,.8),.81);
        }
        int petals=6+i%2;
        for(int j=0;j<petals;j++){
            double m=tau*j/petals;
            V dir=along*(cos(m)*scale*.31)+normal*(sin(m)*abs(d)*.31);
            V flank=perp(unit(dir))*min(scale,abs(d))*.117;
            Path flower;flower.M(center).Q(center+dir*.66+flank,center+dir)
                .Q(center+dir*.71-flank,center).close();
            p.stroke(flower,pen(2,rnd(.75,.98)),1.42);
            p.dash(center+dir*.31,center+dir,1.2,pen(4,rnd(.72,1.)));
        }
        p.dot(center,1.86,pen(1));p.dot(center+V(-.3,-.37),1.37,pen(4));
        for(Arc side:{A,B})for(int j=0;j<5;j++){
            double u=(j+.6)/5.;
            V point=side.at(u),tip=unit(point-center);
            double w=rnd(.72,1.41);
            p.stroke(oval(point+tip*1.31,w,w*1.19),pen(4,.80),.64);
            p.dot(point,w*.664,pen(3));
        }
        for(int j=-1;j<=1;j++){
            V tip=end+normal*(j==0?4.2:2.3)+along*(j*2.71);
            p.dash(end,tip,1.87,pen(3,.93));p.dot(tip,1.01,pen(4));
        }
    }
}
inline void seedLine(const Pen& p,Arc a,int n,double r,double light,int seed=91){
    Rand rng(seed);
    p.stroke(a+V(1.32,1.66),C(0x392314,.64),r*1.22);
    p.stroke(a,C(0xd7ad6d,.7)*light,r*.67);
    for(int j=0;j<=n;j++){
        double k=j/double(n);
        pearl(p,a.at(k)+rng.scatter(.33,.38),r*(.88+.17*sin(pi*k))*rng(.88,1.06),
              light*rng(.89,1.06));
    }
}
inline void galloon(const Pen& p,Arc a,int n,double width,double light,int seed=456) {
    Rand r(seed);
    p.stroke(a,C(0x180f0b,.9),width*1.23);
    p.stroke(a,C(0x8c6133)*light,width);
    p.stroke(a,C(0x342817)*light,width*.76);
    for(int i=0;i<n;i++){
        double t=i/double(n),k=(i+.5)/n,z=(i+1.)/n;
        V q0=a.at(t),q1=a.at(k),q2=a.at(z);
        for(int side:{-1,1}){
            V left=a.edge(t,side*width*.38),top=a.edge(k,side*width*.45),right=a.edge(z,side*width*.42);
            Path leaf;leaf.M(q0).Q(left,top).Q(right,q2).Q(q1,top).close();
            p.stroke(leaf,C(0xd19a48)*light,max(.61,width*.104));
            p.slash({q0,top,q1,q2},width*.161,C(0xe3bc72)*light);
            p.dash(left,top,width*.088,C(0xffefb9)*light);
        }
        pearl(p,q1,width*r(.104,.21),light);
    }
}
} // namespace oils
