#pragma once
#include "loft.h"

namespace wire::town {
// The sheet of light is an oblique orthographic projection onto the street.
// A lookup includes the height of the receiving point, even out on the river.
// Bins store the highest object crossed by a ray from each cobble to the sun.
struct Light {
    static constexpr double left=-1860,bottom=-1570,scale=1.333333333333;
    static constexpr int width=3416,height=3296;
    P to,reach;
    std::vector<unsigned short> m;
    inline P coord(P p,double h)const{
        P q=p-reach*h;return {(q.x-left)*scale,(q.y-bottom)*scale};
    }
    Light(V sun):to{dot(sun,gridE),dot(sun,gridN)},reach(to/sun.y),m(width*height,0){}
    void tri(P a,P b,P c,double za,double zb,double zc){
        int ymin=max(0,(int)std::ceil(min({a.y,b.y,c.y})));
        int ymax=min(height-1,(int)std::floor(max({a.y,b.y,c.y})));
        if(ymax<ymin)return;
        double d=cross2(b-a,c-a);if(std::abs(d)<1.e-7)return;
        double sx=((c.y-a.y)*(zb-za)-(b.y-a.y)*(zc-za))/d,sy=((b.x-a.x)*(zc-za)-(c.x-a.x)*(zb-za))/d;
        if(a.y>b.y)std::swap(a,b),std::swap(za,zb);
        if(b.y>c.y)std::swap(b,c),std::swap(zb,zc);
        if(a.y>b.y)std::swap(a,b),std::swap(za,zb);
        int mid=clamp((int)std::ceil(b.y),ymin,ymax+1);
        double across=(c.x-a.x)/(c.y-a.y);
        for(int n=0;n<2;n++){
            int lo=n==0?ymin:mid,hi=n==0?mid:ymax+1;
            P v=n==0?a:b,w=n==0?b:c;
            if(lo>=hi||w.y-v.y<1.e-8)continue;
            double edge=(w.x-v.x)/(w.y-v.y),u=a.x+(lo-a.y)*across,x=v.x+(lo-v.y)*edge;
            for(int y=lo;y<hi;y++,u+=across,x+=edge){
                int beg=max(0,(int)std::ceil(min(u,x))),end=min(width-1,(int)std::floor(max(u,x)));if(beg>end)continue;
                double z=za+(beg-a.x)*sx+(y-a.y)*sy;
                auto* row=m.data()+y*width;
                if(std::abs(sx)<1.e-10){
                    auto k=(unsigned short)std::clamp(96.*z,0.,65534.);
                    for(int i=beg;i<=end;i++)row[i]=max(row[i],k);
                }else for(int i=beg;i<=end;i++,z+=sx)row[i]=max(row[i],(unsigned short)(clamp(z*96.,0.,65534.)));
            }
        }
    }
    void cast(Rect r,double h){
        P a=coord(r.l(),h),b=coord(r.d(),h),c=coord(r.q(),h),d=coord(r.j(),h);
        tri(a,b,c,h,h,h);tri(a,c,d,h,h,h);
        P off=reach*(h*scale);
        auto wall=[&](P p,P q){
            tri(p,q,p+off,h,h,0);tri(q,q+off,p+off,h,0,0);
        };
        if(dot2(r.u,to)>0)wall(b,c);else wall(d,a);
        if(dot2(r.v(),to)>0)wall(c,d);else wall(a,b);
    }
    void prepare(const Map& map){
        cast({{-45.413,45.413},63.2,63.2},416.93);
        cast({{45.413,-45.413},63.2,63.2},415.1);
        for(auto& x:map.mass){
            auto p=x.lot.p;
            if(p.x<-453||p.x>1237||p.y<-1293||p.y>1274)continue;
            cast(x.lot,x.high);
        }
    }
    inline double query(P p,double h=0)const{
        P a=coord(p,h);
        if(a.x<0||a.y<0||a.x>=width-1||a.y>=height-1)return 0.;
        int i=int(a.x),j=int(a.y);auto r=&m[j*width+i];
        double u=a.x-i,v=a.y-j;int q=(int)(max(0.,h+1.02)*96.);
        return mix(mix(double(r[0]>q),double(r[1]>q),u),
                   mix(double(r[width]>q),double(r[width+1]>q),u),v);
    }
};
inline C darken(C c,double shade){
    return {c.r+(.49*c.r+10-c.r)*shade,c.g+(.52*c.g+12-c.g)*shade,
            c.b+(.62*c.b+25-c.b)*shade,c.a};
}
struct Brush {
    Canvas& p;
    const Frame& f;
    const Map& map;
    Light light;
    P eye;
    double height;
    Timing clock;
    explicit Brush(Canvas& p,const Frame& f):p(p),f(f),map(plan()),light(f.sun),eye(G(f.cam.eye)),height(f.cam.eye.y-concourse){}
    double ppm(P c,double h=0)const{return f.cam.focal/max(1.,f.cam.depth(W(c,h)));}
    // Choose the size of a physical mark once, from the midpoint of
    // the wire. The lens can bank and change focus without restocking
    // the sidings, moving a cistern or rebuilding the crown of a tree.
    // Actual image footprints still filter every painted surface.
    double detail(P c,double h=0.)const{
        return 2024./std::sqrt(4.+norm2(c)+sq(416.15-h));
    }
    bool see(P c,double radius,double h=0.)const{return p.visible(W(c,h),radius);}
    inline C wash(C c,P pos,double h=0.,double factor=1.)const{return darken(c,light.query(pos,h)*factor);}
    void rect(const Rect& r,double h,C c,double bias=0){
        p.quad(W(r.l(),h),W(r.d(),h),W(r.q(),h),W(r.j(),h),c,bias);
    }
    void edge(P a,P b,double z,double h,C c,double bias=0){
        p.quad(W(a,z),W(b,z),W(b,h),W(a,h),c,bias);
    }
    void pen(P a,P b,double h,double px,C c,double bias=.2){p.pen(W(a,h),W(b,h),px,c,bias);}
    void line(P a,P b,double h,double width,C c,double bias=.2){p.line(W(a,h),W(b,h),width,c,bias);}
    void solid(const Rect& r,double z,double h,C top,C lit,C dark,double bias=0){
        P dx=eye-r.p;
        rect(r,h,top,bias);
        double sx=dot2(dx,r.u),sy=dot2(dx,r.v());
        if(sx>r.w*.5)edge(r.d(),r.q(),z,h,dot2(r.u,light.to)>0?lit:dark,bias);
        if(sx<-r.w*.5)edge(r.j(),r.l(),z,h,dot2(r.u,light.to)<0?lit:dark,bias);
        if(sy>r.h*.5)edge(r.q(),r.j(),z,h,dot2(r.v(),light.to)>0?lit:dark,bias);
        if(sy<-r.h*.5)edge(r.l(),r.d(),z,h,dot2(r.v(),light.to)<0?lit:dark,bias);
    }
    void triangle(P a,P b,P c,double z,C k,double bias=0){p.tri(W(a,z),W(b,z),W(c,z),k,bias);}
    void disk(P a,double z,double rx,double ry,C k,double bias=.13,int n=16){
        P t=a+E*rx;
        for(int j=1;j<=n;j++){
            double u=tau*j/n;P s=a+P{rx*cos(u),ry*sin(u)};triangle(a,t,s,z,k,bias);t=s;
        }
    }
};
}
