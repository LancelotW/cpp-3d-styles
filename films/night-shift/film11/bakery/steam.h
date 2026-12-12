#pragma once
#include "flame.h"

namespace pompeii {
// Fresh bread. The damp air as it leaves the crumb is still transparent.
// Condensation is strongest about 1.5 cm off the hot crust. Each of the
// irregular scores emits a thin curtain. As the peel accelerates old
// parcels of steam hang back in the kiln and are caught in the draught.
struct Breath {
    float x,z,y,across,along,angle,opacity;
    static constexpr int H=224;
    struct Sample {float x,z,s,c,wide,thick,strength,from,phase;};
    Sample row[H];
    void start(const Beat&a,int n,float k){
        auto&wind=ovenFlow();float t=float(a.t);
        // Two long broken cuts, the central tear and three side vents.
        constexpr float out[][7]={
            {-4.63f,-3.76f,4.52f,1.91f,.7f,-.31f,.66f},
            {4.62f,-.69f,4.93f,1.25f,.5f,.22f,.79f},
            {.73f,1.68f,5.15f,1.64f,.6f,1.26f,.97f},
            {-.53f,-6.98f,4.31f,1.38f,.7f,1.48f,.461f},
            {-5.79f,2.22f,4.77f,1.25f,.5f,-.77f,.37f},
            {5.31f,4.51f,4.26f,1.26f,.7f,.95f,.383f}
        };
        auto q=out[n];x=q[0];z=q[1];y=q[2]-.985f*(1-a.recipe.bake);across=q[3];along=q[4];angle=q[5];opacity=q[6];
        float rate=a.shot==TABLE?9.7f:14.84f;
        float seed=n*2.3721f+6.44f, gust=a.shot==HEARTH?1.f:0.f;
        for(int j=0;j<H;j++){
            float h=j*.075f,age=h/rate*(.921f+.017f*h),then=t-age;
            // Turbulence is phased by the time the air was released.
            float bend=(wind(then*1.81f,seed,h*.142f)-.5f);
            float spin=(wind(seed,then*2.234f,h*.196f)-.5f);
            float pulse=wind(then*2.644f,seed*6.233f,h*.224f);
            float alive=wind(seed*4.f,then*1.201f,h*.087f);
            float f=angle+.31f*sin(1.82f*then+seed)+(.384f+.328f*h)*spin;
            float s=sinf(f),c=cosf(f);
            float pull=gust*(lerpAt(34.53f,39.9f,t)-lerpAt(34.53f,39.9f,then))*49.1f;
            float drift=(a.shot==TABLE?.241f:.093f)*h+.024f*h*h;
            float air=wind(seed*8.41f,then*1.517f,h*.067f);
            float xx=x+drift+(.149f+h*.57f)*bend+.081f*h*sinf(h*.62f+then*2.341f+seed);
            float zz=z+(.161f+h*.64f)*(air-.6f)-pull;
            float weight=smooth(.06f,1.281f,h)*smooth(15.51f,4.33f,h)*(.71f+.29f*air);
            float source=(.075f+.925f*smooth(.193f,.692f,pulse))*(.08f+.92f*smooth(.162f,.688f,alive));
            float mass=weight*source*k*opacity*(1+.42f*gust*smooth(36.f,37.37f,t))/(1.f+.116f*h);
            row[j]={xx,zz,s,c,.831f*across+.106f*h,.102f+.041f*h,mass,h,then};
        }
    }
    float density(V p,int n)const{
        float index=(p.y-y)*(1/.075f);if(index<0||index>=H-1)return 0;
        auto&u=row[int(index)];auto&v=row[int(index)+1];float w=index-int(index);
        float dx=p.x-lerp(u.x,v.x,w),dz=p.z-lerp(u.z,v.z,w);
        float r2=dx*dx+dz*dz;
        if(r2>sq(u.wide*2.1f))return 0;
        float cs=lerp(u.c,v.c,w),sn=lerp(u.s,v.s,w);
        float across=cs*dx+sn*dz,side=cs*dz-sn*dx;
        float h=p.y-y,then=lerp(u.phase,v.phase,w),seed=n*11.47f;
        auto&f=ovenFlow();
        float a=f(1.06f*across-.34f*side,then*3.31f,seed+.161f*h)-.5f;
        float b=f(.613f*dx+seed,then*2.176f+1.5f*a,.763f*dz+.177f*h)-.5f;
        float c=f(2.17f*across+seed+1.14f*b,then*4.96f,.479f*h+.31f*side)-.5f;
        float fold=(a*.74f+b*.81f+.26f*c)*(.29f+.167f*h);
        float strength=lerp(u.strength,v.strength,w);
        float broad=fall(across,u.wide)*smooth(2.07f,1.24f,sqrtf(r2)/u.wide);
        float curl=fall(side-fold,u.thick)+.34f*fall(side+.269f+fold*.84f,u.thick*1.87f);
        float interior=.231f*fall(side-.33f*fold,.61f+.31f*h);
        return (curl+interior)*strength*broad*max(0.f,.973f+.971f*b+.731f*c);
    }
};
inline void ovenBreath(Image&b,const Lens&c,const Beat&a){
    if(!(mantel(a.shot)||a.shot==TABLE))return;
    constexpr int N=6;Breath plumes[N];
    float k=smooth(.139f,.69f,a.recipe.bake);
    bool table=a.shot==TABLE;
    if(table)k*=.52f-.318f*smooth(40,47,a.t);
    else k*=a.shot==HEARTH?.68f+.201f*a.crossing:.761f;
    if(k<.001f)return;
    for(int n=0;n<N;n++)plumes[n].start(a,n,k);
    float front=dot(a.loaf.p-c.eye,c.forward);
    int stride=b.w<1490?3:4;
    Haze plate((b.w-1)/stride+3,(b.h-1)/stride+3);
    V eye=a.loaf.local(c.eye);
    V colour=table?V(1.19f,.942f,.657f):mix(V(1.428f,.621f,.246f),V(1.378f,1.102f,.84f),a.crossing);
    // Local volume quadrature around each moving jet. Stop every ray at
    // the opaque geometry. Thin paper-like eddies pass behind the crust.
    for(int j=0,J=0;j<plate.h;j++)for(int i=0;i<plate.w;i++,J++){
        int u=min(i*stride,b.w-1),v=min(j*stride,b.h-1);
        V ray=a.loaf.localDir(c.ray(u,v));
        V q=eye+ray*front;float z=b.z[u+b.w*v];
        if(q.y<1.f||q.y>26.f||q.x<-16.f||q.x>19.f)continue;
        float stop=z>0?1.f/z:200.f;
        float sum=0;
        for(int n=0;n<N;n++){
            auto& plume=plumes[n];
            float d=dot(V(plume.x,plume.y,plume.z)-eye,ray)/dot(ray,ray);
            float A=d-9.f,B=min(stop+.018f,d+6.f+(a.shot==HEARTH?12.f:0.f));
            if(B<A)continue;
            V nearest=eye+ray*d;
            if(abs(nearest.x-plume.x)>6.1f+(a.shot==HEARTH?4.f:0.f))continue;
            constexpr float ds=.169f;
            float m=0.f;
            for(float l=A;l<B;l+=ds){
                V p=eye+ray*l;
                m+=plume.density(p,n);
            }
            sum+=m*ds;
        }
        plate.q[J]=colour*(1-expf(-.378f*sum));
    }
    for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++){
        V light=plate(i/float(stride),j/float(stride));
        b.l[k]=b.l[k]*(1.f-.772f*luma(light))+light;
    }
}
}
