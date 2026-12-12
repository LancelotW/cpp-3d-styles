#pragma once
#include "entry.h"
namespace water::pool {
// From the stands the same column of air is seen through a moving
// interface at a very oblique angle. Trace the transmitted ray through a
// small volume of actual bubble cross sections. Projecting ordinary
// underwater sprites onto the flat plane gives a second, slipping splash.
struct Undertow {
    static constexpr int nx=144,ny=124;
    int nz=50;
    static constexpr int plane=nx*ny;
    static constexpr float pitch=.038f;
    V origin,lower,upper;
    std::vector<float> density;
    std::vector<float> integrated;
    bool present=false;
    bool rising=false;
    void set(const Entry& e,const Cue& c){
        rising=c.shot==AIR;
        bool duet=c.shot==TWO||c.shot==AIR;
        present=(duet||c.shot==SWAN||c.shot==PIKE)&&e.age>.041f&&e.age<(duet?4.72f:1.56f)&&c.eye.y>0;
        if(!present)return;
        nz=duet?87:50;
        origin=(duet?V{-6.68f,0,0}:e.place)+V(-.836f,-(ny-1)*pitch,-.5f*(nz-1)*pitch);
        lower=V(nx,ny,nz)*pitch;upper=V(0,0,0);
        density.assign(nx*ny*nz,0.f);
    }
    inline void scatter(V p,float r,float alpha){
        V q=(p-origin)*(1.f/pitch);
        if(q.x<0||q.y<0||q.z<0||q.x>=nx-1||q.y>=ny-1||q.z>=nz-1)return;
        int x=int(q.x),y=int(q.y),z=int(q.z);
        // Include both sides of the trilinear reconstruction footprint.
        // Later the marcher may skip empty samples without changing the
        // phase or spacing of any sample that does meet the cloud.
        lower.x=std::min(lower.x,(x-1)*pitch);upper.x=std::max(upper.x,(x+2)*pitch);
        lower.y=std::min(lower.y,(y-1)*pitch);upper.y=std::max(upper.y,(y+2)*pitch);
        lower.z=std::min(lower.z,(z-1)*pitch);upper.z=std::max(upper.z,(z+2)*pitch);
        float a=q.x-x,b=q.y-y,v=q.z-z;
        float power=alpha*(.50f*turn)*sqr(r/pitch);
        float* f=density.data()+x+nx*y+plane*z;
        auto layer=[&](int k,float w){
            float s=w*(1.f-b),t=w*b;
            f[k]+=(1.f-a)*s;f[k+1]+=a*s;
            f[k+nx]+=(1.f-a)*t;f[k+nx+1]+=a*t;
        };
        layer(0,power*(1.f-v));layer(plane,power*v);
    }
    inline float sample(V q)const{
        int ix=int(q.x),iy=int(q.y),iz=int(q.z);
        float x=q.x-ix,y=q.y-iy,z=q.z-iz;
        const float* f=density.data()+ix+nx*iy+plane*iz;
        auto layer=[&](int k){
            return lerp(lerp(f[k],f[k+1],x),lerp(f[k+nx],f[k+nx+1],x),y);
        };
        return lerp(layer(0),layer(plane),z);
    }
    void integrate(){
        if(!present||!rising||lower.y>upper.y)return;
        // At this viewing angle the refracted beam runs just over one
        // cell down the pool for each cell of depth. Integrating a
        // triangular basis over that displacement has a second moment
        // of 1/6. Spread it into the neighbouring columns, conserving
        // mass, before consulting them at grazing incidence.
        integrated.resize(density.size());
        lower.x-=pitch;upper.x+=pitch;lower.z-=pitch;upper.z+=pitch;
        constexpr float along=.0851f,across=.0098f;
        std::copy_n(density.data(),plane,integrated.data());
        std::copy_n(density.data()+(nz-1)*plane,plane,integrated.data()+(nz-1)*plane);
        for(int k=1;k<nz-1;k++)for(int j=0;j<ny;j++){
            size_t offset=k*plane+j*nx;
            const float* a=density.data()+offset;
            float* b=integrated.data()+offset;
            b[0]=a[0];b[nx-1]=a[nx-1];
            for(int i=1;i<nx-1;i++){
                b[i]=(1-2*along-2*across)*a[i]+along*(a[i-1]+a[i+1])+across*(a[i-plane]+a[i+plane]);
            }
        }
    }
    // On the grazing return lens the ray always crosses the layers of
    // the slowly dispersing plume from top to bottom. Integrate the
    // column mass of each layer once, clipping the first and last to the
    // visible interval between the surface and the swimmer.
    inline void column(V p,V ray,float lo,float hi,float& sum,float& first)const{
        float inv=1.f/pitch;
        V u=p*inv,v=ray*inv;
        float top=u.y+v.y*lo,bottom=u.y+v.y*hi;
        int begin=std::min(ny-1,int(top+.5f)),last=std::max(0,int(bottom+.5f));
        float dt=1.f/(-v.y);
        for(int j=begin;j>=last;j--){
            float a=std::min(top,j+.5f),b=std::max(bottom,j-.5f);
            if(a<=b)continue;
            float t=(u.y-.5f*(a+b))*dt;
            float x=u.x+v.x*t,z=u.z+v.z*t;
            int i=int(x),k=int(z);
            const float* f=integrated.data()+i+j*nx+k*plane;
            float q=lerp(lerp(f[0],f[1],x-i),lerp(f[plane],f[plane+1],x-i),z-k);
            float d=q*(a-b);
            sum+=d;first+=d*t;
        }
        sum*=dt*inv;first*=dt*inv;
    }
    inline C transmit(V p,V dir,float distance,C water) const {
        if(!present||lower.y>upper.y)return water;
        V q=p-origin;
        float lo=0,hi=distance,enter=0,leave=distance;
        auto slab=[&](float x,float dx,float length,float low,float high){
            float inv=copysignf(1.f/std::max(.0000001f,fabsf(dx)),dx);
            float u=(low-x)*inv,v=(high-x)*inv;
            enter=std::max(enter,std::min(u,v));leave=std::min(leave,std::max(u,v));
            if(leave<=enter)return false;
            float a=(.001f-x)*inv,b=(length-x-.001f)*inv;
            lo=std::max(lo,std::min(a,b));hi=std::min(hi,std::max(a,b));
            return hi>lo;
        };
        if(!slab(q.z,dir.z,(nz-1)*pitch,lower.z,upper.z)||
           !slab(q.x,dir.x,(nx-1)*pitch,lower.x,upper.x)||
           !slab(q.y,dir.y,(ny-1)*pitch,lower.y,upper.y))return water;
        enter=std::max(lo,enter);leave=std::min(hi,leave);
        if(leave<=enter)return water;
        float tau=0,first=0;
        float interval=1.f;
        if(rising&&dir.y<-.34f){
            column(q,dir,enter,leave,tau,first);
        }else{
            int count=std::max(1,int(ceilf((hi-lo)/pitch)));
            float step=(hi-lo)/count;
            int start=int((enter-lo)/step);
            int stop=std::min(count,1+int((leave-lo)/step));
            for(int i=start;i<stop;i++){
                float t=lo+step*(i+.5f);
                float d=sample((q+dir*t)*(1.f/pitch));
                tau+=d;first+=d*t;
            }
            interval=step/pitch;
        }
        if(tau<.00025f)return water;
        float path=first/tau;
        float a=1.f-expf(-1.393f*tau*interval);
        C gas=extinction(V(.318f,.104f,.066f),path)*C(.752f,1.021f,1.094f);
        return mix(water,gas,.819f*a);
    }
};
} // namespace water::pool
