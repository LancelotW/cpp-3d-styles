#pragma once
#include "paintbox.hpp"
namespace oils {
struct Node {
    V p;double r;
    Node(V p={},double r=0):p(p),r(r){}
    Node(double x,double y,double r):p(x,y),r(r){}
    Node operator+(const Node& a)const{return {p+a.p,r+a.r};}
    Node operator*(double k)const{return {p*k,r*k};}
};
template <typename T> inline T cubic(T a,T b,T c,T d,double t){
    double h=1-t;
    return a*(-.5*t*h*h)+b*((1+2*t)*h*h+.5*t*t*h)+
        c*((1+2*h)*t*t+.5*t*h*h)+d*(-.5*t*t*h);
}
struct Rib {
    // Cross-sections along a nonuniform painted form, from the base of
    // the fold to the broken light at its farthest point.
    struct Joint{V p,n;};
    std::vector<Node> points;
    std::vector<Joint> shape;
    Rib(std::initializer_list<Node> knots,int n=5):points(knots){
        int count=n*int(points.size()-1)+1;
        shape.reserve(count);
        for(int i=0;i<count;i++){
            double t=i/double(count-1);
            Node k=pos(t);
            shape.push_back({k.p,perp(dir(t))*max(.03,k.r)});
        }
    }
    Node pos(double t)const{
        int n=int(points.size())-1;
        double u=sat(t)*n;int j=min(n-1,int(u));
        return cubic(points[max(0,j-1)],points[j],points[j+1],points[min(n,j+2)],u-j);
    }
    V dir(double t)const{return unit(pos(t+.003).p-pos(t-.003).p);}
    V at(double t,double a)const{
        Node p=pos(t);return p.p+perp(dir(t))*(a*p.r);
    }
    Path band(double a,double b,double from=0,double to=1)const{
        Path f;
        int n=int(shape.size()-1);
        int i0=max(0,int(floor(n*from))),i1=min(n,int(ceil(n*to)));
        for(int i=i0;i<=i1;i++){
            const auto& s=shape[i];V v=s.p+s.n*a;
            if(i==i0)f.M(v);else f.L(v);
        }
        for(int i=i1;i>=i0;i--){const auto& s=shape[i];f.L(s.p+s.n*b);}
        return f.close();
    }
    Path vein(double v,double from=.01,double to=.99)const{
        Path f;f.M(at(from,v));
        for(int j=1;j<=18;j++)f.L(at(lerp(from,to,j/18.),v));
        return f;
    }
    void model(const Pen& p,Stops samples,double opacity=1.,int steps=32)const{
        auto c=samples.begin();
        p.fill(band(-1,1),c->ink.alpha(opacity));
        for(int k=0;k<=steps;k++){
            double t=(k+.5)/(steps+1);
            while(c<samples.end()-2&&t>c[1].x)c++;
            C color=mix(c[0].ink,c[1].ink,sat((t-c[0].x)/(c[1].x-c[0].x)));
            double a=-1+2.*k/(steps+1),b=min(1.,-1+2.*(k+1.64)/(steps+1));
            p.fill(band(a,b),color.alpha(opacity));
        }
    }
};
inline void pearl(const Pen& p,V a,double r,double tint=1.,double opacity=1.){
    // Gold thread, an old nacreous body, a reflected blue and two lights.
    auto c=[&](int hex,double k=1.){return (C(hex)*tint).alpha(opacity*k);};
    p.dab(a+V(r*.22,r*.61),r*1.18,r*.84,-.42,c(0x321a11,.73));
    if(r>2.3){
        p.glaze(oval(a,r,r*.95,-.34),a-V(r*.32,r*.32),r*1.43,r*1.38,
        {{0,c(0xfff6c7)},{.38,c(0xf4deb4)},{.61,c(0xbda88b)},{.81,c(0x7a6d62)},{.94,c(0xd49956)},{1,c(0x593726)}});
        p.dab(a+V(r*.26,r*.57),r*.44,r*.14,-.31,c(0xffce8a,.64));
    }else p.dot(a,r,c(0xd3b484));
    p.dab(a-V(r*.31,r*.45),r*.36,r*.245,-.42,c(0xffffe5));
    if(r>=3.2)p.dot(a+V(r*.37,-r*.49),r*.122,c(0xffecb0));
}
inline void jewel(const Pen& p,V a,double rx,double ry,double angle,double light=1.){
    p.push();p.move(a);p.turn(angle);p.scale(rx,ry);
    p.dab({.1,.12},1.14,1.13,0,C(0x361907,.85));
    p.wash(oval({},1.07,1.12),{-.73,-.92},{.65,.77},{{0,C(0xffedb6)*light},{.22,C(0x97602d)*light},
      {.35,C(0xf3bf58)*light},{.42,C(0x744223)*light},{.78,C(0x57361f)*light},{1,C(0xe9b462)*light}});
    p.fill(oval({},.81,.83),C(0x271c14)*light);
    p.glaze(oval({},.675,.709),{.26,.55},1,1.32,{{0,C(0x65bfa0)*light},{.48,C(0x176955)*light},{.86,C(0x0a322a)*light},{1,C(0x572d16)*light}});
    p.dab({-.26,-.42},.29,.115,-.66,C(0xdeecda)*light);
    p.pop();
}
} // namespace oils
