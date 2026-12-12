#pragma once
#include "surface.h"
namespace littoral {
// Selected optical flow at the moving water interface. The blue cap, grains
// and the triton have their own independently sampled rigid shutters.
struct Current {
    const Camera&cam;
    Camera left,right;
    Pic delta;
    float fraction,rate;
    Current(const Camera&c,float s):cam(c),delta(c.w,c.h){
        int i=s<14.f?1:2;float f=(s-coast::takes[i].start)*24.f;
        auto shutter=[&](float t){
            auto q=coast::Take(i,clip(t,0.f,143.f));
            return q.lens(c.w,c.h,block(q.seconds));
        };
        fraction=.216f;
        left=shutter(f-.5f*fraction);right=shutter(f+.5f*fraction);
        rate=fraction/(48.f*Sheet::rate);
    }
    inline V path(V p,V v)const{
        V a=left.project(p-v*rate),b=right.project(p+v*rate);
        return {b.x-a.x,b.y-a.y,0};
    }
    inline void mark(int k,V p,V v,float weight=1.f){
        V m=path(p,v);
        delta[k]={m.x,m.y,weight};
    }
    void expose(Frame&film)const{
        if(getenv("SHARP"))return;
        Pic out=film.color;
        const int w=cam.w,h=cam.h;
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            int k=i+w*j;auto m=delta[k];if(m.z<.021f)continue;
            float x=m.x,y=m.y;
            float length=sqrtf(x*x+y*y);
            if(length<.736f)continue;
            float d=min(length,21.37f);
            int n=std::clamp(int(d*.56f+.62f),1,9);
            float step=.479f*d/(length*(n+.13f));
            float sum=1.32f;
            V color=out[k]*sum;
            float z=film.z[k],tol=.37f+.038f*z;
            for(int l=-n;l<=n;l++){
                if(!l)continue;
                float p=i+x*l*step,q=j+y*l*step;
                int a=int(p+.5f),b=int(q+.5f);
                if(unsigned(a)>=unsigned(w)||unsigned(b)>=unsigned(h))continue;
                int m0=a+b*w;
                if(delta[m0].z<.08f||abs(film.z[m0]-z)>tol)continue;
                float weight=(1-.26f*sq(float(l)/n))*delta[m0].z;
                sum+=weight;
                color+=film.color.sample(p,q)*weight;
            }
            out[k]=mix(out[k],color/sum,ss(.74f,2.12f,length)*m.z);
        }
        swap(out,film.color);
    }
};
struct Beads {
    struct Bead {V p,v;float r,airy,clear;};
    vector<Bead> motes;
    float s;
    explicit Beads(float sec):s(sec){}
    inline void throwDrop(V origin,V v,float r,float tau,float air,float clear=1){
        if(r<.0018f||tau<0.f)return;
        // Quadratic drag reduced along the original axis for this short flight.
        float drag=.048f/(r+.008f);
        float time=tau*(1-.426f*drag*tau);
        V p=origin+v*time-Y*(490.5f*tau*tau*(1-.28f*drag*tau));
        if(p.y<-.02f)return;
        V velocity=v*(1-.852f*drag*tau)-Y*(981*tau*(1-.42f*drag*tau));
        motes.push_back({p,velocity,r,air,clear});
    }
    inline void toss(V p,V v,float r,float t,float air,RNG&rng,int companions=0,float affinity=1){
        throwDrop(p,v,r,t,air,affinity);
        for(int q=0;q<companions;q++){
            V jump=horizon(rng()*TAU)*rng(3.f,13.f)+Y*rng(-11.f,13.f);
            throwDrop(p+jump*.004f,v+jump,r*rng(.183f,.721f),t,air*rng(.75f,1.f),affinity);
        }
    }
    void light(Frame&film,const Camera&cam,const SunMap&key,const Current&shutter){
        if(motes.empty())return;
        const int w=cam.w,h=cam.h;
        std::sort(motes.begin(),motes.end(),[&](const Bead&a,const Bead&b){
            return dot(a.p,cam.f)>dot(b.p,cam.f);
        });
        Pic source=film.color;
        for(auto b:motes){
            V q=cam.project(b.p);
            if(q.z<.6f||q.x< -33||q.y< -33||q.x>w+33||q.y>h+33)continue;
            float radius=b.r*cam.F/q.z;
            if(radius<.119f)continue;
            V walk=shutter.path(b.p,b.v);
            float sweep=len(walk),length=.478f*sweep;
            float l=1.f/max(.01f,sweep);
            V A=sweep>.02f?walk*l:X;
            float r=max(.537f,radius);
            float cov=min(1.f,sq(radius/r));
            float boxX=r+abs(walk.x)*.48f+1.22f,boxY=r+abs(walk.y)*.48f+1.22f;
            int x0=max(0,int(q.x-boxX)),x1=min(w-1,int(q.x+boxX));
            int y0=max(0,int(q.y-boxY)),y1=min(h-1,int(q.y+boxY));
            V E=un(cam.p-b.p),R=un(cross(Y,-E)),U=cross(-E,R);
            float direct=key.cast(b.p,Y)*surfShade(b.p,s);
            float B=ss(.03f,.14f,b.r);
            float high=ss(.014f,.073f,b.r);
            float inv=1/r;
            int taps=min(10,1+int(.71f*sweep));
            V base=source.sample(q.x-.5f,q.y-.5f);
            for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
                int k=x+y*w;
                float z=film.z[k];if(z>.001f&&z<q.z-b.r-.003f)continue;
                V off(x+.5f-q.x,y+.5f-q.y,0);
                float along=dot(off,A),across=dot(off,V(-A.y,A.x,0));
                float gap=max(0.f,abs(along)-length);
                if(sq(gap)+sq(across)>sq(r+.65f))continue;
                float op=0;V color=0;
                for(int i=0;i<taps;i++){
                    V u=(off-walk*((i+.5f)/taps-.5f))*inv;
                    float rr=len2(u);
                    if(rr>sq(1+.52f*inv))continue;
                    float aa=sat((1-sqrtf(rr))*r+.5f);
                    float f=sqrtf(max(0.f,1-rr));
                    V n=un(E*f+R*u.x-U*u.y);
                    float cosi=sat(dot(n,E));
                    V refl=n*(2*cosi)-E;
                    float edge=q4(1-cosi);
                    float sun=sat(dot(refl,sunlight));
                    float facing=sat(dot(n,sunlight));
                    float brilliant=6.6f/sq(1+74.f*(1-sun));
                    float rim=ss(.7f,.981f,-dot(n,sunlight))+.41f*edge;
                    float glass=ss(-.2f,.12f,refl.y);
                    V c=base*V(.55f,.724f,.762f)*(.49f+.42f*f);
                    c+=V(.05f,.131f,.17f)*(.72f+glass);
                    c=mix(c,glass*V(.188f,.39f,.503f),.36f*edge);
                    V white=V(.201f,.36f,.443f)*(.69f+.31f*glass)+V(.979f,.923f,.795f)*direct*(.37f+.87f*facing);
                    c=mix(c,white,b.airy*(.56f+.32f*edge));
                    c+=V(1,.951f,.848f)*direct*(brilliant+.68f*rim+.23f*(1-high));
                    color+=c*aa;
                    op+=aa;
                }
                if(op<.001f)continue;
                float opacity=sat(cov*op/taps*b.clear);
                film.color[k]=mix(film.color[k],color/op,opacity);
                if(opacity>.46f)film.z[k]=q.z-b.r*.63f;
            }
        }
    }
};
}
