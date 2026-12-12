#pragma once
#include "impulse.h"
namespace water::pool {
// The tilted lens can see the top of a crest on an otherwise upward
// sightline. Project the actual displaced interface before tracing the
// refracted rays. This also finds the nearest of several overlapping folds.
struct FilmPlane {
    int w=0,h=0;
    V eye,r,u,d;
    float fx=0,fy=0;
    void aim(const Cue&c,bool invert=false,float scale=1.f){
        int W=c.rasterW>0?c.rasterW:c.w,H=c.rasterH>0?c.rasterH:c.h;
        w=int(W*scale+.5f);h=int(H*scale+.5f);
        fx=c.focal*w/c.w;fy=fx;
        auto transform=[&](V p){return invert?V{p.x,-p.y,p.z}:p;};
        eye=transform(c.eye);r=transform(c.right);u=transform(c.up);d=transform(c.forward);
    }
    inline V point(V p)const{
        V a=p-eye;
        float z=dot(a,d);
        float q=1.f/std::max(.024f,z);
        return {w*.5f-.5f+dot(a,r)*q*fx,h*.5f-.5f-dot(a,u)*q*fy,z>.024f?q:-1.f};
    }
    inline V sample(V ray)const{
        float z=dot(ray,d);
        float q=1.f/std::max(.00001f,z);
        return {w*.5f+dot(ray,r)*q*fx,h*.5f-dot(ray,u)*q*fy,q};
    }
    template<class Write>
    inline void facet(V a,V b,V c,Write write)const{
        if(a.z<=0||b.z<=0||c.z<=0)return;
        int x0=std::max(0,int(ceilf(std::min({a.x,b.x,c.x}))));
        int x1=std::min(w-1,int(floorf(std::max({a.x,b.x,c.x}))));
        if(x1<x0)return;
        int y0=std::max(0,int(ceilf(std::min({a.y,b.y,c.y}))));
        int y1=std::min(h-1,int(floorf(std::max({a.y,b.y,c.y}))));
        if(y1<y0)return;
        V x=b-a,y=c-a;
        float det=x.x*y.y-x.y*y.x;
        if(fabsf(det)<.0000001f)return;
        float inv=1.f/det;
        float ux=y.y*inv,uy=-y.x*inv,vx=-x.y*inv,vy=x.x*inv;
        for(int j=y0;j<=y1;j++){
            float off=j-a.y,cut=x0-a.x;
            float p=off*uy+cut*ux,q=off*vy+cut*vx;
            for(int i=x0;i<=x1;i++,p+=ux,q+=vx){
                if(p<-.000018f||q<-.000018f||p+q>1.000018f)continue;
                float iz=a.z+p*x.z+q*y.z;
                write(i,j,iz,p,q);
            }
        }
    }
};
struct RippleMark {
    V centre;
    float age,weight;
};
struct FreeSurface {
    FilmPlane cam;
    bool ready=false;
    std::vector<V> field;
    struct Vertex {V screen,slope;float lift;};
    std::vector<Vertex> patch;
    static void axis(std::vector<float>&v,float near,float far,float mid,float focus,float step){
        auto stride=[&](float x){
            float d=std::max(.0f,fabsf(mid-x)-focus);
            return std::min(.053f,step*(1.f+1.08f*d+1.32f*d*d));
        };
        for(float x=mid;x>near;x-=stride(x))v.push_back(x);
        v.push_back(near);std::reverse(v.begin(),v.end());
        for(float x=mid+step;x<far;x+=stride(x))v.push_back(x);
        v.push_back(far);
    }
    template<class Surface> void mesh(const Cue& c,const Daylight& day,const Surface& hit,const std::vector<RippleMark>& rain){
        ready=false;
        bool close=c.shot==AIR;
        bool vertical=c.shot==SWAN;
        if(!close&&c.shot!=TWO&&!vertical)return;
        if(c.eye.y<.016f||(!vertical&&c.forward.x>-.61f)||(vertical&&c.forward.z<.68f))return;
        cam.aim(c);
        field.assign(cam.w*cam.h,V{});
        std::vector<float> xs,zs;
        float scale=std::clamp(1400.f/c.w,.85f,2.37f);
        float dx=(close?.0061f:.0103f)*scale;
        if(vertical){
            axis(xs,-end,end,-6.69f,1.031f,.0084f*scale);
            axis(zs,std::max(-side,c.eye.z+.068f),side,0.f,1.246f,.0084f*scale);
        }else{
            axis(xs,-end,c.eye.x-.051f,close?-5.031f:-6.627f,close?1.02f:1.30f,dx);
            axis(zs,-side,side,0,close?1.399f:1.51f,dx);
        }
        int nx=int(xs.size()),nz=int(zs.size());
        patch.resize(nx*nz);
        for(int j=0;j<nz;++j){
            float z=zs[j];
            for(int i=0;i<nx;++i){
                auto&v=patch[i+j*nx];
                float x=xs[i];
                V w=day.sample(x,z,.00782f);
                float lift=hit.value(V(x,0,z));
                v.lift=lift;
                v.screen.y=w.z;
                v.slope=V(w.x,w.y,1.f);
            }
        }
        // A returning drop dents the water and makes a short, dispersive
        // capillary train. Add its signed height before differentiating
        // the surface. The rings turn the reflected set in the same way
        // as a larger wave and vanish in its troughs.
        for(auto& mark:rain){
            const V p=mark.centre;
            float t=mark.age;
            float crest=.011f+.392f*t,thickness=.013f+.034f*t;
            float reach=crest+2.63f*thickness;
            auto index=[](const std::vector<float>& v,float a){
                return int(std::lower_bound(v.begin(),v.end(),a)-v.begin());
            };
            int i0=index(xs,p.x-reach),i1=index(xs,p.x+reach);
            int j0=index(zs,p.z-reach),j1=index(zs,p.z+reach);
            float power=mark.weight*ramp(.0f,.018f,t)*ramp(.512f,.283f,t)*expf(-6.38f*t);
            float freq=1.91f-.78f*t;
            for(int j=j0;j<j1;j++)for(int i=i0;i<i1;i++){
                float d2=sqr(xs[i]-p.x)+sqr(zs[j]-p.z);
                if(d2>reach*reach)continue;
                float r=sqrtf(d2),u=(r-crest)/thickness;
                float lens=cosf(freq*u-.33f*u*u)*bell(u*.71f);
                patch[j*nx+i].lift+=power*(lens-.793f*bell(r/.018f-.26f)*bell(t/.059f));
            }
        }
        for(int j=0;j<nz;++j){
            int up=std::min(j+1,nz-1),down=std::max(0,j-1);
            float rz=1.f/(zs[up]-zs[down]);
            for(int i=0;i<nx;++i){
                auto&v=patch[i+j*nx];
                int b=std::min(i+1,nx-1),a=std::max(0,i-1);
                v.screen=cam.point({xs[i],v.lift+v.screen.y,zs[j]});
                v.slope.x+=(patch[b+j*nx].lift-patch[a+j*nx].lift)/(xs[b]-xs[a]);
                v.slope.y+=(patch[i+up*nx].lift-patch[i+down*nx].lift)*rz;
                v.slope*=v.screen.z;
            }
        }
        auto face=[&](const Vertex& a,const Vertex& b,const Vertex& e){
            cam.facet(a.screen,b.screen,e.screen,[&](int i,int j,float z,float u,float v){
                V& f=field[j*cam.w+i];if(f.z>=z)return;
                f=a.slope+(b.slope-a.slope)*u+(e.slope-a.slope)*v;
                f.z=z;
            });
        };
        for(int j=0;j<nz-1;++j)for(int i=0;i<nx-1;++i){
            auto v=patch.data()+j*nx+i;
            face(v[0],v[1],v[nx]);face(v[1],v[nx+1],v[nx]);
        }
        ready=true;
    }
    // Multiply by 1/z and then by the length of the unnormalised ray.
    inline bool hit(V ray,float& distance,V& g)const{
        V p=cam.sample(ray);int i=int(p.x),j=int(p.y);
        if(unsigned(i)>=unsigned(cam.w)||unsigned(j)>=unsigned(cam.h))return false;
        V wave=field[j*cam.w+i];if(wave.z<.0001f)return false;
        float d=1.f/wave.z;distance=p.z*d;
        g={wave.x*d,wave.y*d,0};
        return true;
    }
};
} // namespace water::pool
