#pragma once
#include "air.h"
#include "domain.h"
#include "scoria.h"
namespace vesuvio {
struct Grid{
    int nx,ny,nz,plane;
    V base,delta,inv;
    vector<vec> dust;
    vector<float> direct,up;
    Grid(int x,int y,int z,V corner,V scale):nx(x),ny(y),nz(z),plane(nx*nz),base(corner),delta(scale),
        inv(1.f/scale.x,1.f/scale.y,1.f/scale.z),dust(plane*ny),direct(plane*ny),up(plane*ny){}
    inline V at(int x,int y,int z)const{return base+delta*V(x,y,z);}
    inline int ix(int x,int y,int z)const{return y*plane+z*nx+x;}
    inline vec sample(V p)const{
        int a=int(p.x),b=int(p.y),c=int(p.z);
        return eight(dust.data()+ix(a,b,c),nx,plane,p.x-a,p.z-c,p.y-b);
    }
    inline float bilinear(const vector<float>& a,float x,int y,float z)const{
        x=clip(x,.001f,nx-1.001f);z=clip(z,.001f,nz-1.001f);
        return four(a.data()+ix(int(x),y,int(z)),nx,x-int(x),z-int(z));
    }
    void shadows(V light){
        float forward=delta.y/light.y;
        V d=light*inv*forward;
        for(int y=ny-1;y>=0;y--){
            for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
                int k=ix(x,y,z);
                float tau=dust[k].w;
                float sun=y+1==ny?0:bilinear(direct,x+d.x,y+1,z+d.z);
                direct[k]=sun+tau*forward;
                up[k]=(y+1==ny?0:up[k+plane])+delta.y*tau;
            }
        }
    }
    inline bool window(V p,V d,float& t0,float& t1)const{
        V n=V(nx-1.001f,ny-1.001f,nz-1.001f);
        for(int a=0;a<3;a++){
            if(abs(d[a])<.000000001f){if(p[a]<.001f||p[a]>n[a])return false;continue;}
            float front=(.001f-p[a])/d[a],back=(n[a]-p[a])/d[a];
            t0=max(t0,min(front,back));t1=min(t1,max(front,back));
        }
        return t1>t0;
    }
};

template<class Medium> void transport(const Medium& object,Frame& f,const Mask& limits,int target){

        int w=f.w,h=f.h;
        if(auto q=getenv("CALDERA_RES"))target=max(320,atoi(q));
        int n=min(target,w),m=(n*h+w-1)/w;
        struct Path{vec light;float stop;};
        vector<Path> buf(n*m);
        const Camera& c=object.day.cam;
        for(int j=0;j<m;j++)for(int i=0;i<n;i++){
            float x=(i+.5f)*(w/float(n)),y=(j+.5f)*(h/float(m));
            float stop=limits.at(int(x),int(y));
            buf[i+j*n]={object.ray(un(c.ray(x,y)),stop,i,j),stop};
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V& col=f.color(x,y);
            float s=limits.at(x,y);
            float u=(x+.5f)*(n/float(w))-.5f,v=(y+.5f)*(m/float(h))-.5f;
            int i=std::clamp(int(u),0,n-2),j=std::clamp(int(v),0,m-2);
            float a=sat(u-i),b=sat(v-j);
            vec sum{};float weight=0;
            auto add=[&](int id,float lambda){
                const Path& q=buf[id];
                float ds=abs(q.stop-s)/(1.16f+.008f*min(q.stop,s));
                float similar=ds<2.51f?sat(1-.16f*ds*ds):0.f;
                float mw=lambda*similar;
                sum+=q.light*mw;weight+=mw;
            };
            if(n==w&&m==h){sum=buf[y*w+x].light;weight=1.f;}
            else{
                add(j*n+i,(1-a)*(1-b));add(j*n+i+1,a*(1-b));
                add((j+1)*n+i,(1-a)*b);add((j+1)*n+i+1,a*b);
            }
            if(weight>.001f)sum*=1.f/weight;
            else sum=object.ray(un(c.ray(x+.5f,y+.5f)),s,x,y);
            col=v3(sum)+col*sum.w;
        }
    }
}
