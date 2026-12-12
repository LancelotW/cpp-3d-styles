#pragma once
#include "atelier.h"
namespace wire::twins {
// Casting the low east light. The two paper matrices are fixed in world
// coordinates, one for equipment silhouettes and a tighter one for fingers
// on the parapet. The texture of the receiving paper survives the shadow.
struct Relief {
    struct Map {
        V origin,slant;
        int width=0,height=0;
        double scale=0.;
        std::vector<float> top;
        void reset(V base,double dx,double dz,double cell,V sun){
            origin=base-V{dx*.5,0,dz*.5};slant=V{sun.x/sun.y,0.,sun.z/sun.y};
            width=int(std::ceil(dx/cell))+3;height=int(std::ceil(dz/cell))+3;
            scale=1./cell;
            top.resize(size_t(width)*height);
        }
        V uv(V p)const{
            V d=p-origin;
            V a=d-slant*d.y;
            return {a.x*scale+1,a.y,a.z*scale+1};
        }
        inline void tri(V a,V b,V c){
            if(a.z>b.z)std::swap(a,b);
            if(b.z>c.z)std::swap(b,c);
            if(a.z>b.z)std::swap(a,b);
            if(c.z<0||a.z>height-1||min({a.x,b.x,c.x})>width-1||max({a.x,b.x,c.x})<0||c.z-a.z<1e-7)return;
            V e=(c-a)/(c.z-a.z);
            auto paint=[&](V d,V h){
                int first=max(0,int(std::ceil(d.z))),last=min(height,int(std::ceil(h.z)));
                if(first>=last)return;
                V f=(h-d)/(h.z-d.z),p=d+f*(first-d.z),q=a+e*(first-a.z);
                for(int z=first;z<last;z++,p+=f,q+=e){
                    V l=p,r=q;
                    if(l.x>r.x)std::swap(l,r);
                    int x0=max(0,int(std::ceil(l.x))),x1=min(width,int(std::ceil(r.x)));
                    if(x0>=x1)continue;
                    float slope=float((r.y-l.y)/max(r.x-l.x,1e-8));
                    float Y=float(l.y+(x0-l.x)*slope);
                    float* dest=top.data()+size_t(width)*z;
                    for(int x=x0;x<x1;x++,Y+=slope)dest[x]=max(dest[x],Y);
                }
            };
            paint(a,b);paint(b,c);
        }
        void quad(V a,V b,V c,V d){
            if(!width)return;
            a=uv(a);b=uv(b);c=uv(c);d=uv(d);
            tri(a,b,c);tri(a,c,d);
        }
        double sample(V a,double threshold=.011)const{
            double x=a.x,z=a.z;
            if(x<0||x>=width-1||z<0||z>=height-1)return 0.;
            int i=int(x),j=int(z);
            double u=x-i,v=z-j;
            const float* p=top.data()+j*width+i;
            float cut=float(a.y+threshold);
            double high=mix(double(p[0]>cut),double(p[1]>cut),u);
            double low=mix(double(p[width]>cut),double(p[width+1]>cut),u);
            return mix(high,low,v);
        }
    };
    const Tower& tower;
    Map main,detail;
    bool drawing=false;
    Relief(Studio& s,const Tower& t):tower(t){
        if(s.eye.y<t.o.y-.12||!window(s.f,t.o+Y*.75,gridE*(hside+.2),Y*1.02,gridN*(hside+.2)))return;
        V p=t.corner();
        bool close=window(s.f,p+X*(-5.49*t.dir()),X*8.3,Y*2.4,Z*7.)&&
                    len2(s.eye-p)<sq(68.);
        drawing=true;
        main.reset(t.o,93.,93.,.077,s.sun);
        if(close)
            detail.reset(p+V{-5.62*t.dir(),0,-3.63},14.5,17.5,.0115,s.sun);
    }
    void quad(V a,V b,V c,V d){
        main.quad(a,b,c,d);
        detail.quad(a,b,c,d);
    }
    void box(Basis f,V m,V size){
        V p=f.p(m.x,m.y,m.z);
        V u=f.u*(size.x*.5),v=f.v*(size.y*.5),w=f.w*(size.z*.5);
        quad(p+v+u+w,p+v+u-w,p+v-u-w,p+v-u+w);
        V sun=main.slant;
        if(dot(u,sun)<0)u=-u;
        if(dot(w,sun)<0)w=-w;
        quad(p+u-v-w,p+u-v+w,p+u+v+w,p+u+v-w);
        quad(p+w-v-u,p+w-v+u,p+w+v+u,p+w+v-u);
    }
    void pipe(V p,V q,double a,double b){
        V axis=norm(q-p);
        V u=norm(cross(axis,abs(axis.y)>.942?X:Y)),v=cross(axis,u);
        V prev=u;
        for(int j=1;j<=8;j++){
            double r=tau*j/8;
            V d=u*cos(r)+v*sin(r);
            quad(p+prev*a,p+d*a,q+d*b,q+prev*b);
            prev=d;
        }
    }
    void lip(){
        V n=gridE;
        for(int i=0;i<4;i++){
            V v=perp(n);Basis b{tower.o+n*hside,v,Y,n};
            box(b,{0,.525,-.172},{frontLength,1.05,.369});
            V corner=norm(n+v);
            Basis f{tower.o+corner*diagonal,perp(corner),Y,corner};
            if(tower.isLaunch(corner)){
                for(int j:{-1,1})
                    box(f,{j*(cut+.31)*.5,.525,-.171},{cut-.31,1.05,.368});
            }else box(f,{0,.525,-.171},{cut*2.,1.05,.368});
            n=v;
        }
    }
    double shade(V p,double /*foot*/,double threshold=.011)const{
        if(!drawing)return 0.;
        double k=0.;
        if(detail.width){
            auto a=detail.uv(p);
            double edge=min(min(a.x,a.z),min(detail.width-a.x,detail.height-a.z));
            double w=smooth(1.1,29.,edge);
            if(w>0){
                double d=detail.sample(a,threshold);
                if(w>.999)return d;
                k=d*w;
                return k+(1.-w)*main.sample(main.uv(p),threshold);
            }
        }
        return main.sample(main.uv(p),threshold);
    }
    C wash(C k,V p,double foot,double weight=1.)const{
        double h=shade(p,foot);
        if(h<.001)return k;
        C muted=mix(C(0x384459),C(k.r*.74,k.g*.76,k.b*.87),.64);
        return mix(k,muted,weight*h);
    }
};
} // namespace wire::twins
