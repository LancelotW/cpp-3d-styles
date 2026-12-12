#pragma once
#include "light.h"
#include "optics.h"
#include "stray.h"
#include "camera.h"

namespace widescreen {
struct Edge{int k;float coverage;};
struct Plate{
    Frame f;const Stage&g;const Weather&w;
    vector<Edge> border;
    Plate(const Stage&g,const Weather&w):f(g.w,g.h),g(g),w(w){}
    void resolve(int aa){
        Timer m;
        const Camera&cam=g.cam;
        Raster raster(cam.scaled(aa));
        raster.draw(g);m.mark("raster");
        baylight::Surface shaders(g,w,raster);
        int count=aa*aa;
        for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
            int a=x*aa,b=y*aa;
            RayHit first=raster.image(a,b),last=raster.image(a+aa-1,b+aa-1);
            bool one=first.id==last.id&&first.id==raster.image(a+aa-1,b).id&&first.id==raster.image(a,b+aa-1).id;
            if(aa>2&&one)for(int i=0;i<aa;i++)for(int j=0;j<aa;j++)one=one&&first.id==raster.image(a+i,b+j).id;
            if(one&&!first.id)continue;
            V r=cam.ray(x+.5f,y+.5f),view=-un(r),c=0;float depth=FAR;
            if(one){
                depth=2/(first.iz+last.iz);
                V p=cam.p+r*depth;
                c=shaders.surface(g.faces[first.id-1],p,(first.u+last.u)*depth*.5f,(first.v+last.v)*depth*.5f,view,depth,depth/cam.F,x,y);
            }else if(aa==2){
                // Preserve the four independent depths and exact coverage.
                // Shade each visible face once at its covered centroid, with
                // perspective-correct texture and normal interpolation.
                const RayHit hits[4]={first,raster.image(a+1,b),raster.image(a,b+1),last};
                int done=0,covered=0;
                float close=0.f;
                for(int i=0;i<4;i++){
                    if(!hits[i].id||(done&(1<<i)))continue;
                    RayHit hit=hits[i];int n=1;
                    close=max(close,hit.iz);
                    int xsum=i&1,ysum=i>>1;
                    for(int j=i+1;j<4;j++)if(hits[j].id==hit.id){
                        done|=1<<j;close=max(close,hits[j].iz);
                        hit.iz+=hits[j].iz;hit.u+=hits[j].u;hit.v+=hits[j].v;
                        xsum+=j&1;ysum+=j>>1;n++;
                    }
                    float inv=1.f/hit.iz,z=n*inv,scale=.5f/n;
                    V p=cam.p+cam.ray(x+.25f+xsum*scale,y+.25f+ysum*scale)*z;
                    c+=shaders.surface(g.faces[hit.id-1],p,hit.u*inv,hit.v*inv,view,z,z/cam.F,x,y)*float(n);
                    covered+=n;
                }
                if(!covered)continue;
                depth=1.f/close;
                if(covered<4)border.push_back({x+y*g.w,.25f*covered});
                c*=1.f/covered;
            }else{
                int covered=0;
                for(int i=0;i<aa;i++)for(int j=0;j<aa;j++){
                    auto hit=raster.image(a+i,b+j);if(!hit.id)continue;
                    float z=1/hit.iz;V p=cam.p+raster.cam.ray(a+i+.5f,b+j+.5f)*z;
                    c+=shaders.surface(g.faces[hit.id-1],p,hit.u*z,hit.v*z,view,z,z/cam.F,x,y);
                    depth=min(depth,z);covered++;
                }
                if(!covered)continue;
                if(covered<count)border.push_back({x+y*g.w,float(covered)/count});
                c*=1.f/covered;
            }
            f.color(x,y)=c;f.z(x,y)=depth;
        }
        m.mark("pigment");
    }
    void blend(){
        // Thin rigging, foliage and roof tiles often cover only one
        // corner of a pixel. Borrow from the adjacent air or sea.
        for(auto e:border){
            int i=e.k,x=i%g.w,y=i/g.w;
            V scatter=0;float weight=0;
            float minDepth=f.z[i]*1.004f+.026f;
            for(int u=-1;u<=1;u++)for(int v=-1;v<=1;v++){
                if((u||v)&&f.z.at(x+u,y+v)>minDepth){
                    float k=u&&v?.43f:1.f;weight+=k;scatter+=f.color.at(x+u,y+v)*k;
                }
            }
            if(weight>.01f)f.color[i]=mix(scatter/weight,f.color[i],e.coverage);
        }
    }
    void shutter(){
        const auto&cam=g.cam;
        int total=g.shot==TREE?240:g.shot==SURGE?216:g.shot==TERRACE?168:192;
        float h=(g.shot==TERRACE?.214f:g.shot==RUN?.189f:.172f);
        Camera A=camera(g.shot,g.w,g.h,g.s-h/24.f,g.t-h/(total-1));
        Camera B=camera(g.shot,g.w,g.h,g.s+h/24.f,g.t+h/(total-1));
        Pic src=f.color;
        for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
            float z=f.z(x,y);
            if(g.shot==COAST&&z<7.1f)continue; // Rig moves with the eye.
            V p=cam.p+cam.ray(x+.5f,y+.5f)*z;
            V d=B.project(p)-A.project(p);
            float q=sqrtf(d.x*d.x+d.y*d.y);if(q<.56f)continue;
            int n=min(8,max(1,int(ceilf(q*.471f))));
            float k=1.f/(n+n+1);
            V sum=src(x,y);
            for(int j=1;j<=n;j++){
                float u=d.x*k*j,v=d.y*k*j;
                sum+=src.sample(x+u,y+v)+src.sample(x-u,y-v);
            }
            f.color(x,y)=mix(src(x,y),sum*k,ss(.55f,1.06f,q));
        }
    }
    static unsigned char print(float x,float dither){
        x=max(0.f,x);
        float q=x*(1.415f*x+.763f)/(x*(1.415f*x+1.238f)+.758f);
        return (unsigned char)clip(255.f*sqrtf(max(0.f,q))+.51f+dither,0,255);
    }
    void write(){
        Timer timer;
        if(g.shot==COAST)glasshouse::stray(f.color,g.cam,w.sun);
        shutter();
        if((g.shot==TERRACE||g.shot==TREE||g.shot==COAST||g.shot==RUN)&&!getenv("BAY_SHARP"))glasshouse::focus(f,g.cam);
        timer.mark("lens");
        glow(f.color,g.shot==SURGE?.094f:.038f);
        vector<unsigned char> data(size_t(g.w)*g.h*3);
        for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
            int k=x+g.w*y;
            float dx=(x+.5f-g.w*.5f)/g.w,dy=(y+.5f-g.h*.5f)/g.w;
            V c=f.color[k]*(1-.399f*(dx*dx+dy*dy));
            V hue=(c-V(luma(c)))*.064f;
            c+=hue;
            float a=(h(x,y,1091)-.5f)*.871f;
            data[3*k]=print(c.x,a);data[3*k+1]=print(c.y,a);data[3*k+2]=print(c.z,a);
        }
        timer.mark("copy");
        if(fwrite(data.data(),1,data.size(),stdout)!=data.size())std::exit(1);
    }
};
}
