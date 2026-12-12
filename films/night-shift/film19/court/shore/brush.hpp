#pragma once
#include "../api.hpp"

namespace shore {
using namespace ford;
inline double ease(double x){return x*(2-x);}
inline double inc(double a,double b,double x){return sat((x-a)/(b-a));}
inline double fadeDetail(double size,double a,double b){return step(a,b,screen(size));}
inline double dist(P a,P b){return length(a-b);}
inline P el(double a,double r,double l=1.){return {r*cos(a),r*sin(a)*l};}
inline C col3(C a,C m,C b,double x,double mid=.5){
    return x<mid?tint(a,m,sat(x/mid)):tint(m,b,sat((x-mid)/(1.-mid)));
}
inline C nonmetal(C c){return c&0xffffff;}
inline P topPoint(P p,double y){return {p.x,p.y-y};}
inline C glaze(C c,C n,double q){return tint(c,n,sat(q));}
// n points along one curved edge of a lanceolate stroke.
inline P bezder(P a,P b,P c,P d,double u){return quad(b-a,c-b,d-c,u)*3.;}
inline Stroke offset(const Stroke& m,P d) {auto h=m;for(auto& p:h.p)p+=d;return h;}
inline Stroke reversed(const Stroke& p){Stroke q=p;std::reverse(q.p.begin(),q.p.end());return q;}
inline Stroke join(Stroke p,const Stroke& q){p.p.insert(p.p.end(),q.p.begin(),q.p.end());return p;}
inline double sun(double t){return step(178.,202.,t);}
inline double summer(double t){return step(104.9,108.,t)*step(141.,138.,t);}
// Widths here are fractions of a centimetre in the drawing's own ink scale.
inline void ridge(Stroke a,C line,C sheen,double w,P lean){
    pen(a,line,w);for(auto& p:a.p)p+=lean;pen(a,sheen,w*.32);
}
inline void nib(P p,P q,double w,C c){
    P g=(q-p).perp().unit()*.47*w;paint({p-g,p+g,q},c);
}
inline void tiny(P a,P b,C c,double w) {line(a,b,c,w);}
inline void filigree(P a,P b,P q,C c,double w){taper(Stroke(a).Q(b,q),c,w,.001);}
inline void glister(P p,double r,C color){
   paint({p+P{0,-r},p+P{.13,-.14}*r,p+P{r*.88,0},p+P{.15,.14}*r,
          p+P{0,r},p+P{-.13,.15}*r,p+P{-.88*r,0},p+P{-.13,-.14}*r},color);
}
}
namespace shore {
// A loaded brush, washed smoothly between three dabs. The path clip is the
// same one as the flat pigment brush. Used on a few illuminated forms.
struct Dab {
    double x,y;
    float r,g,b,mask;
    Dab(P p,C c):x(br(p).x),y(br(p).y),r(red(c)),g(green(c)),b(blue(c)),mask(ford::mask(c)){}
};
inline void wash(Dab a,Dab b,Dab c){
    if(a.y>b.y)std::swap(a,b);if(b.y>c.y)std::swap(b,c);if(a.y>b.y)std::swap(a,b);
    if(c.y-a.y<1.e-6||max({a.x,b.x,c.x})<=0||min({a.x,b.x,c.x})>=page.w)return;
    int start=max(page.top,int(ceil(a.y-.5))),end=min(page.bot,int(ceil(c.y-.5)));
    double inv=1./(c.y-a.y);
    double dx=c.x-a.x;
    double dd=dx*(b.y-a.y)-(b.x-a.x)*(c.y-a.y);
    if(abs(dd)<1.e-6)return;
    float dR=float(((c.r-a.r)*(b.y-a.y)-(b.r-a.r)*(c.y-a.y))/dd);
    float dG=float(((c.g-a.g)*(b.y-a.y)-(b.g-a.g)*(c.y-a.y))/dd);
    float dB=float(((c.b-a.b)*(b.y-a.y)-(b.b-a.b)*(c.y-a.y))/dd);
    float dM=float(((c.mask-a.mask)*(b.y-a.y)-(b.mask-a.mask)*(c.y-a.y))/dd);
    for(int j=start;j<end;j++){
        double y=j+.5,u=(y-a.y)*inv;
        double l=a.x+dx*u;
        double r=y<b.y?a.x+(b.x-a.x)*((y-a.y)/(b.y-a.y)):b.x+(c.x-b.x)*((y-b.y)/(c.y-b.y));
        int lo=max(page.left[j],int(ceil(min(l,r)-.5))),hi=min(page.right[j],int(ceil(max(l,r)-.5)));
        if(lo>=hi)continue;
        C *row=page.raster.data()+j*page.w;
        auto band=[&](int left,int right){
            float offset=float(left+.5-l);
            float R=float(a.r+(c.r-a.r)*u)+dR*offset+.5f;
            float G=float(a.g+(c.g-a.g)*u)+dG*offset+.5f;
            float B=float(a.b+(c.b-a.b)*u)+dB*offset+.5f;
            float M=float(a.mask+(c.mask-a.mask)*u)+dM*offset+.5f;
            if(page.alpha>=256){
                for(int i=left;i<right;i++){
                    row[i]=rgb(int(R),int(G),int(B),int(M));R+=dR;G+=dG;B+=dB;M+=dM;
                }
            }else for(int i=left;i<right;i++){
                row[i]=over(row[i],rgb(int(R),int(G),int(B),int(M)),page.alpha);R+=dR;G+=dG;B+=dB;M+=dM;
            }
        };
        if(page.extra[j].empty())band(lo,hi);
        else for(auto [a,b]:page.extra[j])if(min(hi,b)>max(lo,a))band(max(lo,a),min(hi,b));
    }
}
inline void swatch(P a,P b,P c,P d,C aa,C bb,C cc,C dd){
    Dab A(a,aa),B(b,bb),D(d,dd),F(c,cc);
    wash(A,B,F);wash(A,D,F);
}
}
