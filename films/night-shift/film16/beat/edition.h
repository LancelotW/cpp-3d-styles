#pragma once
#include "gazette.h"
#include "../wire/twins/blocking.h"
#include "../wire/twins/relief.h"
#include <array>
#include <cmath>
#include <initializer_list>

// Geometry shares the tower canvas and its depth buffer. The five values
// below select the printer's solid black, two tints, blue and bare stock.
namespace gazette::beat {
using namespace wire;
using namespace wire::twins;
using std::abs; using std::min; using std::max; using std::clamp;
inline constexpr C grey(double l){return C(l,l,l);}
inline constexpr C K=grey(14),N=grey(54),B=grey(79),T=grey(119),W=grey(188);
inline double fall(double x){return std::exp(-x*x);}
inline double lake(double x,double y){return std::exp(-(x*x+y*y));}
inline double power(double x,double a){return std::copysign(std::pow(std::abs(x),a),x);}
inline V rejectOn(V a,V n){return a-n*dot(a,n);}
inline V plane(V a,V n){return norm(rejectOn(a,n));}
inline V unitOr(V v,V alt){return len2(v)>.0000001?norm(v):alt;}
inline V pole(V n){return plane(std::abs(n.y)>.83?X:Y,n);}
inline V cubicPoint(V a,V b,V c,V d,double x){double y=1.-x;return a*(y*y*y)+b*(3.*y*y*x)+c*(3.*y*x*x)+d*(x*x*x);}
inline V curve(V a,V b,V c,double x){return mix(mix(a,b,x),mix(b,c,x),x);}
inline double cubicNum(double a,double b,double c,double d,double u){
    double x=.5*(c-a),y=.5*(d-b),m=c-b;
    return b+u*(x+u*(3*m-2*x-y+u*(x+y-2*m)));
}
struct Litho {
    const Studio& s;Canvas& c;const Officer& o;const Page& pg;
    int id;bool sergeant,wireless,call;double at,t;V eye,key;
    bool far;
    Litho(const Studio& s,const Officer& o,const Page& pg,int id):
        s(s),c(s.c),o(o),pg(pg),id(id),sergeant(id==0),wireless(id==1),call(id==2),
        at(s.scale(o.face)),t(pg.time),eye(s.eye),key(s.sun),far(pg.shot==Air){}
    bool alive(V p,double r)const{return c.visible(p,r);}
    void tri(V a,V b,V d,C ink,double z=0)const{c.tri(a,b,d,ink,z);}
    void quad(V a,V b,V d,V e,C ink,double z=0)const{c.quad(a,b,d,e,ink,z);}
    void ribbon(V a,V b,double wa,double wb,C ink,double z=.38)const{
        c.taper(a,b,wa,wb,ink,z);
    }
    void rule(V a,V b,double wa,double wb,C ink,double z=.39)const{
        c.nib(a,b,wa,wb,ink,z);
    }
    void spot(V a,V b,V d,C ink,double z=0,int n=18)const{
        V p=a+b;for(int i=1;i<=n;i++){
            double r=i*tau/n;V q=a+b*cos(r)+d*sin(r);tri(a,p,q,ink,z);p=q;
        }
    }
    void wedge(V a,V b,V d,double wa,double w,double wb,C ink,double bias=.32,int n=7)const{
        V p=a;double r=wa;
        for(int i=1;i<=n;i++){double k=double(i)/n;V q=curve(a,b,d,k);
            double l=mix(wa,wb,k)+4*k*(1-k)*(w-.5*(wa+wb));
            c.taper(p,q,r,max(0.,l),ink,bias);p=q;r=max(0.,l);
        }
    }
    void hull(V a,V b,V d,V e,C ink,double z=.23)const{c.quad(a,b,d,e,ink,z);}
    // Each plotted knot is inked at its own depth, even when a stroke turns
    // around the far side or runs behind the instrument.
    struct Knot{double x,y,r;};
    template<class Surface>
    void pencil(Surface xy,std::initializer_list<Knot> knots,C ink,double gain=1.,double z=.44,int n=4)const{
        auto a=knots.begin(),last=knots.end()-1;
        V start=xy(a->x,a->y);double r=a->r;
        for(auto b=a;b!=last;++b){
            auto m=b==a?a:b-1,f=b+1,g=f==last?last:f+1;
            for(int i=1;i<=n;i++){
                double t=double(i)/n;
                double x=cubicNum(m->x,b->x,f->x,g->x,t),y=cubicNum(m->y,b->y,f->y,g->y,t);
                double w=max(0.,cubicNum(m->r,b->r,f->r,g->r,t));
                V end=xy(x,y);c.taper(start,end,r*gain*.001,w*gain*.001,ink,z);start=end;r=w;
            }
        }
    }
    template<class Surface>
    void area(Surface xy,std::initializer_list<Knot> points,C ink,double z=.27)const{
        auto it=points.begin(),end=points.end();V a=xy(it->x,it->y);++it;
        V b=xy(it->x,it->y);++it;
        for(;it!=end;++it){V q=xy(it->x,it->y);tri(a,b,q,ink,z);b=q;}
    }
    struct Daub{V p;C val;};
    // Ink a periodic net. A sliver of keyline follows the actual silhouette,
    // so tipping the peak or clasping the palm changes its printed outline.
    template<class F>
    void turn(F plot,int cols,int rows,double contour=0,bool ends=false,double z=0)const{
        Daub a[146],b[146];
        for(int i=0;i<cols;++i)a[i]=plot(0,i*tau/cols);
        a[cols]=a[0];
        for(int i=1;i<=rows;++i){
            for(int j=0;j<cols;++j)b[j]=plot(i,j*tau/cols);
            b[cols]=b[0];
            int front[146];V sumA{},sumB{};
            for(int j=0;j<cols;j++){
                auto q=a[j],r=a[j+1],u=b[j+1],v=b[j];
                c.quad(q.p,r.p,u.p,v.p,q.val,r.val,u.val,v.val,z);
                if(contour>0)front[j]=dot(cross(u.p-q.p,v.p-r.p),eye-q.p)>=0;
                if(ends&&(i==1||i==rows)){sumA+=q.p;sumB+=v.p;}
            }
            if(contour>0.)for(int j=0;j<cols;++j)if(front[j]!=front[(j+cols-1)%cols])
               c.pen(a[j].p,b[j].p,contour,K,.54+z);
            if(ends&&(i==1||i==rows))for(int j=0;j<cols;++j){
                if(i==1)tri(sumA/cols,a[j].p,a[j+1].p,a[j].val,z);
                if(i==rows)tri(sumB/cols,b[j+1].p,b[j].p,b[j].val,z);
            }
            std::copy(b,b+cols+1,a);
        }
    }
    void boss(V p,V u,V v,C dark=K,C light=W)const{
        spot(p,u,v,dark,.48,12);
        spot(p+.26*v-.13*u,u*.67,v*.55,light,.69,10);
    }
    template<class Eval>void trace(Eval curve,double a,double b,double start,double end,C ink,double z=.52,int n=22)const{
        V p=curve(a);double w=start;
        for(int i=1;i<=n;i++){
            double f=double(i)/n;V q=curve(mix(a,b,f));double v=mix(start,end,f);
            c.taper(p,q,w,v,ink,z);p=q;w=v;
        }
    }
};
}
