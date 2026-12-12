#pragma once
#include "gallery.hpp"
namespace salone {
inline int bound(int x,int n){return std::max(0,std::min(x,n-1));}
inline float fifth(float a){return a*sq(sq(a));}
inline float sqrlen(V a){return dot(a,a);}

inline float fract(float x){return x-floorf(x);}
inline V mirror(V incident,V n){return incident-n*(2*dot(n,incident));}
inline float hash2(int x,int y,uint32_t s=0){return rnd(uint32_t(x)*0x92b7145bu+uint32_t(y)*0x73acfb3du+s);}
inline float grain(float x,float y,uint32_t seed=0){
    int i=int(floorf(x)),j=int(floorf(y));float a=x-i,b=y-j;a=a*a*(3-2*a);b=b*b*(3-2*b);
    return mix(mix(hash2(i,j,seed),hash2(i+1,j,seed),a),mix(hash2(i,j+1,seed),hash2(i+1,j+1,seed),a),b);
}
struct Field {
    int w=0,h=0;std::vector<float> a;
    void allocate(int W,int H){w=W;h=H;a.resize(w*h);}
    float sample(float x,float y)const{
        x=std::clamp(x,0.f,w-1.001f);y=std::clamp(y,0.f,h-1.001f);
        int i=int(y)*w+int(x);float u=x-int(x),v=y-int(y);
        return mix(mix(a[i],a[i+1],u),mix(a[i+w],a[i+w+1],u),v);
    }
    void shrink(const Field& src){
        allocate(std::max(2,src.w/2),std::max(2,src.h/2));
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=std::min(src.h-2,2*y)*src.w+std::min(src.w-2,2*x);
            a[y*w+x]=.25f*(src.a[i]+src.a[i+1]+src.a[i+src.w]+src.a[i+src.w+1]);
        }
    }
};
struct Fragment {
    float iz=0,u=0,v=0;int id=-1;
};
struct Vertex {V p,w;};
enum class Pass { Negative, Shadow, Pane };
struct Plate {
    int w=0,h=0,seen=0,density=1;
    Camera c;
    V clipAxis=salone::Y;float clipPlane=0;
    std::vector<Fragment> opaque;
    std::vector<float> shadow;
    void start(Camera camera,Pass pass){
        c=camera;w=int(c.w);h=int(c.h);
        if(pass==Pass::Shadow)shadow.assign(w*h,0);
        else opaque.assign(w*h,{});
    }
    template<Pass mode> void draw(Vertex a,Vertex b,Vertex d,int id){
        constexpr bool sh=mode==Pass::Shadow;
        float ia=sh?1.f:1/a.p.z,ib=sh?1.f:1/b.p.z,ic=sh?1.f:1/d.p.z;
        float ax=.5f*(w-1)+c.focal*a.p.x*ia,ay=.5f*(h-1)-c.focal*a.p.y*ia;
        float bx=.5f*(w-1)+c.focal*b.p.x*ib,by=.5f*(h-1)-c.focal*b.p.y*ib;
        float cx=.5f*(w-1)+c.focal*d.p.x*ic,cy=.5f*(h-1)-c.focal*d.p.y*ic;
        float x0=std::min({ax,bx,cx}),x1=std::max({ax,bx,cx}),y0=std::min({ay,by,cy}),y1=std::max({ay,by,cy});
        if(x1<0||x0>w-1||y1<0||y0>h-1)return;
        int L=int(ceilf(std::max(0.f,x0))),R=int(floorf(std::min(w-1.f,x1)));
        int T=int(ceilf(std::max(0.f,y0))),B=int(floorf(std::min(h-1.f,y1)));
        if(L>R||T>B)return;
        float x10=bx-ax,x20=cx-ax,y10=by-ay,y20=cy-ay;
        float det=x10*y20-x20*y10;if(fabsf(det)<1.e-9f)return;
        float inv=1/det,du=y20*inv,dv=-y10*inv,eu=-x20*inv,ev=x10*inv;
        bool scan=R-L>11&&B-T>1;
        float k0=y10!=0?x10/y10:0,k1=cy!=by?(cx-bx)/(cy-by):0,k2=y20!=0?x20/y20:0;
        float za=65536.f-a.p.z,zb=65536.f-b.p.z,zc=65536.f-d.p.z;
        for(int y=T;y<=B;y++){
            int lo=L,hi=R;
            if(scan){
                float low=x1,high=x0;
                auto side=[&](float px,float py,float qy,float slope){
                    if((y>=py&&y<=qy)||(y<=py&&y>=qy)){float x=px+(y-py)*slope;low=std::min(low,x);high=std::max(high,x);}
                };
                side(ax,ay,by,k0);side(bx,by,cy,k1);side(ax,ay,cy,k2);
                if(high<L-.01f||low>R+.01f)continue;
                lo=int(floorf(std::max(float(L),low)));hi=int(ceilf(std::min(float(R),high)));
            }
            float shiftU=(y-ay)*eu,shiftV=(y-ay)*ev;
            int ix=y*w+lo;
            for(int x=lo;x<=hi;x++,ix++){
                float u=(x-ax)*du+shiftU,v=(x-ax)*dv+shiftV,wt=1-u-v;
                if(u<-.000019f||v<-.000019f||wt<-.000019f)continue;
                if constexpr(sh){
                    float z=wt*za+u*zb+v*zc;
                    shadow[ix]=std::max(shadow[ix],z);
                }else{
                    float iz=ia*wt+ib*u+ic*v;if(iz<=opaque[ix].iz)continue;
                    V bs=a.w*(ia*wt)+b.w*(ib*u)+d.w*(ic*v);
                    Fragment f{iz,bs.y/iz,bs.z/iz,id};
                    opaque[ix]=f;
                }
            }
        }
    }
    template<Pass mode> void raster(const Tri& q,int id){
        constexpr bool ortho=mode==Pass::Shadow;
        V a=c.local(q.a),b=c.local(q.b),d=c.local(q.c);float z=c.nearZ;
        bool above=true;
        if constexpr (mode==Pass::Pane) {
            if(!q.reflect)return;
            float ca=dot(q.a,clipAxis),cb=dot(q.b,clipAxis),cc=dot(q.c,clipAxis);
            if(std::max({ca,cb,cc})<clipPlane)return;
            above=std::min({ca,cb,cc})>=clipPlane;
        }
        if(a.z<z&&b.z<z&&d.z<z)return;
        float xr=.501f*w/c.focal,yr=.501f*h/c.focal;
        float az=ortho?1:a.z,bz=ortho?1:b.z,cz=ortho?1:d.z;
        if((a.x>az*xr&&b.x>bz*xr&&d.x>cz*xr)||(a.x< -az*xr&&b.x< -bz*xr&&d.x< -cz*xr)||
           (a.y>az*yr&&b.y>bz*yr&&d.y>cz*yr)||(a.y< -az*yr&&b.y< -bz*yr&&d.y< -cz*yr))return;
        seen++;
        Vertex A{a,{1,0,0}},B{b,{0,1,0}},C{d,{0,0,1}};
        // Clip in camera space on all five planes. With a microscope
        // lens, even the narrow bevel of a tray can project
        // millions of pixels past the frame and exhaust float precision.
        auto small=[&](V v){float q=ortho?1.f:v.z;return v.z>=z && std::abs(v.x)<xr*q*1.61f && std::abs(v.y)<yr*q*1.61f;};
        if(above&&small(a)&&small(b)&&small(d)){draw<mode>(A,B,C,id);return;}
        Vertex v[12]={A,B,C},poly[12];int count=3;
        for(int pass=0;pass<5+int(!above);pass++){
            auto distance=[&](V v)->double{
                if(pass==0)return double(v.z)-z;
                if(pass==5)return double(dot(c.p,clipAxis))-clipPlane+double(dot(c.r,clipAxis))*v.x+double(dot(c.u,clipAxis))*v.y+double(dot(c.f,clipAxis))*v.z;
                double depth=ortho?1.:double(v.z);
                if(pass==1)return depth*xr+v.x;
                if(pass==2)return depth*xr-v.x;
                if(pass==3)return depth*yr+v.y;
                return depth*yr-v.y;
            };
            int n=0;
            for(int i=0;i<count;i++){
                auto& l=v[i];auto& r=v[(i+1)%count];
                double x=distance(l.p),y=distance(r.p);
                if(x>=0)poly[n++]=l;
                if((x>=0)!=(y>=0)){
                    double f=x/(x-y),inv=1.-f;
                    V pt{float(l.p.x*inv+r.p.x*f),float(l.p.y*inv+r.p.y*f),float(l.p.z*inv+r.p.z*f)};
                    poly[n++]={pt,l.w*float(inv)+r.w*float(f)};
                }
            }
            if(n<3)return;
            std::copy_n(poly,n,v);count=n;
        }
        for(int i=2;i<count;i++)draw<mode>(v[0],v[i-1],v[i],id);
    }
    Hit hit(const Tri& t,const Fragment& f,V ray,int x,int y)const{
        Hit h;const float a=1-f.u-f.v;
        h.depth=1.f/f.iz;h.pixel=h.depth/c.focal;h.p=c.p+ray*h.depth;h.view=-norm(ray);
        h.n=norm(t.na*a+t.nb*f.u+t.nc*f.v);if(dot(h.n,h.view)<0)h.n=-h.n;
        h.u=f.u;h.v=f.v;h.px=x;h.py=y;h.object=t.object;return h;
    }
};
inline Camera axes(V eye,V aim,V up,float scale,int size){
    Camera c;c.w=c.h=size;c.p=eye;c.f=norm(aim);c.r=norm(cross(up,c.f));c.u=cross(c.f,c.r);
    c.focal=scale;c.nearZ=.41f;return c;
}
inline V positive(V v){return {std::max(v.x,0.f),std::max(v.y,0.f),std::max(v.z,0.f)};}
inline float peak(V q){return std::max({q.x,q.y,q.z});}
inline float lum(V q){return .222f*q.x+.697f*q.y+.081f*q.z;}
inline V maxV(V a,V b){return {std::max(a.x,b.x),std::max(a.y,b.y),std::max(a.z,b.z)};}
inline V minV(V a,V b){return {std::min(a.x,b.x),std::min(a.y,b.y),std::min(a.z,b.z)};}
struct Layer {
    int w=0,h=0;
    std::vector<V> a;
    void allocate(int W,int H){w=W;h=H;a.resize(w*h);}
    V sample(float x,float y)const{
        x=std::clamp(x,0.f,w-1.001f);y=std::clamp(y,0.f,h-1.001f);
        int i=int(y)*w+int(x);float u=x-int(x),v=y-int(y);
        return mix(mix(a[i],a[i+1],u),mix(a[i+w],a[i+w+1],u),v);
    }
    void shrink(const Layer& src){
        allocate(std::max(2,src.w/2),std::max(2,src.h/2));
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=std::min(src.h-2,2*y)*src.w+std::min(src.w-2,2*x);
            a[y*w+x]=(src.a[i]+src.a[i+1]+src.a[i+src.w]+src.a[i+src.w+1])*.25f;
        }
    }
    void blur(){
        std::vector<V> tmp(a.size());
        for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++)tmp[k]=(a[k-(x>0)]+a[k]*2+a[k+(x+1<w)])*.25f;
        for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++)a[k]=(tmp[k-(y>0)*w]+tmp[k]*2+tmp[k+(y+1<h)*w])*.25f;
    }
};
}
