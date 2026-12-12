#include "press.h"
#include <algorithm>

namespace wire {
using std::min;
using std::max;
using std::clamp;
Film::Film(const Frame &v,int samples):f(v),w(v.w*samples),h(v.h*samples),ss(samples),
    sx(w/designW),sy(h/designH),fx(v.cam.focal*sx),fy(v.cam.focal*sy),
    cx(v.cam.cx*sx),cy(v.cam.cy*sy),
    dx(v.cam.right/fx),dy(-v.cam.up/fy),zero(v.cam.forward-dx*cx-dy*cy),grain(size_t(w)*h){}
namespace {
int bound(double x,int hi){
    return int(std::clamp(std::ceil(x-.5),0.,double(hi)));
}
inline Film::H boundary(const Film::H&a,const Film::H&b){
    double q=(Film::clip-a.z)/(b.z-a.z);
    return {mix(a.x,b.x,q),mix(a.y,b.y,q),Film::clip,mix(a.c,b.c,q)};
}
inline Film::H divide(Film::H v){
    double inv=1./v.z;
    return {v.x*inv,v.y*inv,inv,v.c};
}
}
// Homogeneous rejection keeps the thousands of off-axis city marks cheap.
// Clip the actual plane at the near gate before perspective division.
template<int mode>
void Film::triangle(H a,H b,H c,double bias,Shader shader,const void*data){
    if(max({a.z,b.z,c.z})<clip||max({a.x,b.x,c.x})<0||max({a.y,b.y,c.y})<0||
        (a.x>w*a.z&&b.x>w*b.z&&c.x>w*c.z)||
        (a.y>h*a.z&&b.y>h*b.z&&c.y>h*c.z))return;
    if(min({a.z,b.z,c.z})>=clip){
        draw<mode>(divide(a),divide(b),divide(c),bias,shader,data);
        return;
    }
    H in[3]={a,b,c},out[5];
    int n=0;
    for(int i=0;i<3;++i){
        auto &u=in[i],&v=in[(i+1)%3];
        if(u.z>=clip)out[n++]=divide(u);
        if((u.z<clip)!=(v.z<clip))out[n++]=divide(boundary(u,v));
    }
    for(int i=2;i<n;++i)draw<mode>(out[0],out[i-1],out[i],bias,shader,data);
}
// Scan the two halves in shared screen space, exactly excluding lower and
// right limits. This is especially important on the continuous roof flutes.
template<int mode>
void Film::draw(H a,H b,H d,double bias,Shader shader,const void*data){
    if(b.y<a.y)std::swap(a,b);
    if(d.y<b.y)std::swap(b,d);
    if(b.y<a.y)std::swap(a,b);
    int first=bound(a.y,h),last=bound(d.y,h);
    if(first==last)return;
    double x1=b.x-a.x,y1=b.y-a.y,x2=d.x-a.x,y2=d.y-a.y;
    double det=x1*y2-x2*y1;
    if(std::abs(det)<1.e-11)return;
    double inv=1./det,ibx=y2*inv,iby=-x2*inv,icx=-y1*inv,icy=x1*inv;
    double dxz=ibx*(b.z-a.z)+icx*(d.z-a.z),dyz=iby*(b.z-a.z)+icy*(d.z-a.z);
    double push=1.+bias/f.cam.focal;
    double sl=x2/y2;
    int split=bound(b.y,h);
    bool left=det>0;
    for(int part=0;part<2;++part){
        auto& u=part==0?a:b;
        auto& v=part==0?b:d;
        int j0=part==0?first:split,j1=part==0?split:last;
        if(j0>=j1)continue;
        double sr=(v.x-u.x)/(v.y-u.y);
        double s=a.x+(j0+.5-a.y)*sl,t=u.x+(j0+.5-u.y)*sr;
        for(int j=j0;j<j1;++j,s+=sl,t+=sr){
            int lo=bound(left?s:t,w),hi=bound(left?t:s,w);
            if(lo>=hi)continue;
            double ex=lo+.5-a.x,ey=j+.5-a.y;
            double z=a.z+dxz*ex+dyz*ey;
            double q=ibx*ex+iby*ey,l=icx*ex+icy*ey;
            auto* row=grain.data()+size_t(j)*w;
            for(int i=lo;i<hi;++i,z+=dxz,q+=ibx,l+=icx){
                auto &p=row[i];
                double depth=z*push;
                if(float(depth)<p.z||z<=0.)continue;
                if constexpr(mode==0){
                    imprint(p,depth,a.c);
                }else if constexpr(mode==1){
                    double invz=1./z,kb=b.z*q*invz,kc=d.z*l*invz,ka=1.-kb-kc;
                    C c={a.c.r*ka+b.c.r*kb+d.c.r*kc,a.c.g*ka+b.c.g*kb+d.c.g*kc,
                         a.c.b*ka+b.c.b*kb+d.c.b*kc,a.c.a*ka+b.c.a*kb+d.c.a*kc};
                    imprint(p,depth,c);
                }else{
                    double z0=1./z;
                    V p0=f.cam.eye+(zero+dx*(i+.5)+dy*(j+.5))*z0;
                    C c=shader(p0,z0/f.cam.focal,data);
                    imprint(p,depth,c);
                }
            }
        }
    }
}
// Sweep the short axis of a pen stroke. A diagonal cut costs only as much
// as the inked area. Subpixel lines retain their energy and tapered ends.
void Film::stroke(V a,V b,double wa,double wb,bool pixel,C col,double bias){
    if(col.a<.0015||(wa<=0&&wb<=0))return;
    H u=project(a,col),v=project(b,col);
    if(max(u.z,v.z)<clip)return;
    if(u.z<clip){wa=mix(wa,wb,(clip-u.z)/(v.z-u.z));u=boundary(u,v);}
    if(v.z<clip){wb=mix(wb,wa,(clip-v.z)/(u.z-v.z));v=boundary(v,u);}
    u=divide(u);v=divide(v);
    double r0=.5*max(0.,wa)*(pixel?sx:fx*u.z),r1=.5*max(0.,wb)*(pixel?sx:fx*v.z);
    double pad=max(r0,r1)+1.;
    if(max(u.x,v.x)<-pad||min(u.x,v.x)>w+pad||max(u.y,v.y)<-pad||min(u.y,v.y)>h+pad)return;
    // Cull in (x,y,r) rather than inflating the entire segment to its
    // nearest endpoint radius. A facade rib can pass far behind the camera
    // at the top and still enter the very bottom of the frame.
    if(min(u.x,v.x)<0||max(u.x,v.x)>w||min(u.y,v.y)<0||max(u.y,v.y)>h){
        double first=0.,last=1.;
        auto inside=[&](double a,double b){
            if(a<0.){if(b<0.)return false;first=max(first,a/(a-b));}
            else if(b<0.)last=min(last,a/(a-b));
            return first<last;
        };
        if(!inside(u.x+r0+1,v.x+r1+1)||!inside(w-u.x+r0+1,w-v.x+r1+1)||
           !inside(u.y+r0+1,v.y+r1+1)||!inside(h-u.y+r0+1,h-v.y+r1+1))return;
        H i=u,j=v;
        u.x=mix(i.x,j.x,first);u.y=mix(i.y,j.y,first);u.z=mix(i.z,j.z,first);
        v.x=mix(i.x,j.x,last);v.y=mix(i.y,j.y,last);v.z=mix(i.z,j.z,last);
        double start=r0;r0=mix(start,r1,first);r1=mix(start,r1,last);
        pad=max(r0,r1)+1.;
    }
    bool transpose=std::abs(u.y-v.y)>std::abs(u.x-v.x);
    if(transpose){std::swap(u.x,u.y);std::swap(v.x,v.y);}
    if(u.x>v.x){std::swap(u,v);std::swap(r0,r1);}
    double ex=v.x-u.x,ey=v.y-u.y,ll=ex*ex+ey*ey;
    bool point=ll<1.e-12;
    double inv=point?0.:1./ll,slope=point?0.:ey/ex;
    double height=std::sqrt(1.+slope*slope)*(pad+.15);
    int W=transpose?h:w,H=transpose?w:h;
    int i0=bound(u.x-pad,W),i1=bound(v.x+pad,W);
    double push=1.+bias/f.cam.focal;
    for(int i=i0;i<i1;i++){
        double x=i+.5-u.x;
        double mid=u.y+clamp(x,0.,ex)*slope;
        int j0=bound(mid-height,H),j1=bound(mid+height,H);
        for(int j=j0;j<j1;j++){
            auto &p=grain[transpose?size_t(i)*w+j:size_t(j)*w+i];
            double y=j+.5-u.y;
            double q=clamp((x*ex+y*ey)*inv,0.,1.);
            double z=mix(u.z,v.z,q)*push;
            if(float(z)<p.z)continue;
            double rx=x-ex*q,ry=y-ey*q,r=mix(r0,r1,q);
            double l=rx*rx+ry*ry,R=max(.5,r);
            if(l>(R+.5)*(R+.5))continue;
            double aa=min(1.,R+.5-std::sqrt(l));
            if(r<.5)aa*=point?std::min(1.,pi*r*r):2*r;
            imprint(p,z,col,aa);
        }
    }
}
// A long, thin wire is a single mark on the paper. At a round join, a
// partly covered sample on one pen cap could hide the opaque next stroke
// just behind it. Split a continuous ruling across scan columns instead.
// The centre, width and reciprocal depth all meet at the same coordinate.
void Canvas::ruling(V a,V b,double pa,double pb,C colour,double bias){
    if(colour.a<.0015||(pa<=0&&pb<=0))return;
    auto u=film->project(a,colour),v=film->project(b,colour);
    if(max(u.z,v.z)<Film::clip)return;
    if(u.z<Film::clip){pa=mix(pa,pb,(Film::clip-u.z)/(v.z-u.z));u=boundary(u,v);}
    if(v.z<Film::clip){pb=mix(pb,pa,(Film::clip-v.z)/(u.z-v.z));v=boundary(v,u);}
    u=divide(u);v=divide(v);
    bool steep=std::abs(u.y-v.y)>std::abs(u.x-v.x);
    if(steep){std::swap(u.x,u.y);std::swap(v.x,v.y);}
    if(u.x>v.x){std::swap(u,v);std::swap(pa,pb);}
    int w=film->w,h=film->h;
    int W=steep?h:w,H=steep?w:h;
    int left=bound(u.x,W),right=bound(v.x,W);
    if(left==right)return;
    double inv=1./(v.x-u.x),slope=(v.y-u.y)*inv;
    double height=std::sqrt(1.+slope*slope),weight=1./height;
    double push=1.+bias/f.cam.focal;
    for(int i=left;i<right;++i){
        double t=(i+.5-u.x)*inv;
        double mid=mix(u.y,v.y,t),z=mix(u.z,v.z,t)*push;
        double radius=.5*film->sx*max(0.,mix(pa,pb,t));
        double pad=(radius+.5)*height;
        int lo=bound(mid-pad,H),hi=bound(mid+pad,H);
        for(int j=lo;j<hi;++j){
            auto& sample=film->grain[steep?size_t(i)*w+j:size_t(j)*w+i];
            if(float(z)<sample.z)continue;
            double aa=min({1.,2.*radius,radius+.5-std::abs(j+.5-mid)*weight});
            film->imprint(sample,z,colour,aa);
        }
    }
}
void Canvas::tri(V a,V b,V c,C p,double k){
    film->triangle<0>(film->project(a,p),film->project(b,p),film->project(c,p),k);
}
void Canvas::tri(V a,V b,V c,C p,C q,C s,double k){
    film->triangle<1>(film->project(a,p),film->project(b,q),film->project(c,s),k);
}
void Canvas::quad(V a,V b,V c,V d,C p,double k){
    Film::H u=film->project(a,p),v=film->project(c,p);
    film->triangle<0>(u,film->project(b,p),v,k);film->triangle<0>(u,v,film->project(d,p),k);
}
void Canvas::quad(V a,V b,V c,V d,C p,C q,C r,C s,double k){
    Film::H u=film->project(a,p),v=film->project(c,r);
    film->triangle<1>(u,film->project(b,q),v,k);film->triangle<1>(u,v,film->project(d,s),k);
}
void Canvas::surface(V a,V b,V c,V d,Shader sh,const void*data,double k){
    Film::H u=film->project(a,{}),v=film->project(c,{});
    film->triangle<2>(u,film->project(b,{}),v,k,sh,data);film->triangle<2>(u,v,film->project(d,{}),k,sh,data);
}
void Canvas::facet(V a,V b,V c,Shader sh,const void*data,double k){
    film->triangle<2>(film->project(a,{}),film->project(b,{}),film->project(c,{}),k,sh,data);
}
void Canvas::poly(std::initializer_list<V> pts,C color,double k){
    auto a=pts.begin();for(size_t i=2;i<pts.size();++i)tri(*a,a[i-1],a[i],color,k);
}
void Canvas::line(V a,V b,double width,C c,double bias){film->stroke(a,b,width,width,false,c,bias);}
void Canvas::taper(V a,V b,double w0,double w1,C c,double bias){film->stroke(a,b,w0,w1,false,c,bias);}
void Canvas::pen(V a,V b,double width,C c,double bias){film->stroke(a,b,width,width,true,c,bias);}
void Canvas::nib(V a,V b,double w0,double w1,C c,double bias){film->stroke(a,b,w0,w1,true,c,bias);}
void Canvas::dot(V p,double radius,C c,double bias){film->stroke(p,p,2*radius,2*radius,false,c,bias);}
void Canvas::speck(V p,double radius,C c,double bias){film->stroke(p,p,2*radius,2*radius,true,c,bias);}
void Canvas::path(std::initializer_list<V> pts,double w,C c,double k){
    auto p=pts.begin();for(size_t i=1;i<pts.size();++i)line(p[i-1],p[i],w,c,k);
}
void Canvas::hatch(std::initializer_list<V> pts,double w,C c,double k){
    auto p=pts.begin();for(size_t i=1;i<pts.size();++i)pen(p[i-1],p[i],w,c,k);
}
void Canvas::box(V a,V b,C top,C x,C z,double k){
    V d=b-a,u=X*d.x,v=Y*d.y,w=Z*d.z;
    quad(a+v,a+v+u,b,a+v+w,top,k);
    quad(a,a+u,a+u+w,a+w,top*.69,k);
    quad(a,a+w,a+w+v,a+v,x,k);
    quad(a+u,a+u+w,b,a+v+u,x,k);
    quad(a,a+u,a+u+v,a+v,z,k);
    quad(a+w,a+u+w,b,a+v+w,z,k);
}
}
