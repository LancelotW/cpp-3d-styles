#pragma once
#include "flame.h"
#include "dust.h"
namespace pompeii {
// A hot three-dimensional suspension enters from the opening behind the
// lamp. It is advected to the viewer in successive pockets. Lighting comes
// from the opening, then the flame is lost and only ash lights the ash.
struct Cinders {
    const Beat&a;const Turbulence& n;
    float t,front,still,mixDown;
    explicit Cinders(const Beat&beat):a(beat),n(ovenFlow()),t(a.t){
        float z=std::min(85.f,t);
        front=-56.27f+(z-81.272f)*54.82f-14.649f*smooth(82.042f,83.42f,z);
        front-=36.731f*(1-smooth(80.873f,81.393f,z));
        still=smooth(83.14f,84.88f,t);
        mixDown=a.shot==COAL?1-smooth(85.08f,87.581f,t):smooth(80.805f,81.223f,t);
    }
    struct Layer { V glow;float transmission; };
    Layer ray(V o,V ray,float stop,float phase)const{
        float d0=max(0.f,min(stop,(o.z-front+o.x*.461f-o.y*.437f-32.f)/max(.186f,-ray.z+ray.y*.437f-ray.x*.461f)));
        V col{};
        float weight=1.f;
        float step=1.356f;
        float t0=min(t,84.589f)+max(0.f,t-84.589f)*.246f;
        float drift=std::min(t0-81.788f,2.415f)+max(0.f,t0-84.203f)*.121f;
        float push=drift*37.46f;
        auto layer=[&](V p){
            float distance=front-(p.z+.581f*p.x-.218f*p.y);
            if(distance< -25.4f)return;
            float x=p.x-drift*8.124f,y=p.y+drift*5.172f,z=p.z-push;
            V b0{x*.0611f,y*.0753f,z*.0472f};
            float seed=n(b0);
            float fold=n(b0*1.927f+V(.863f*seed,.416f*seed,1.283f*seed));
            V bent{.536f*fold,.467f*seed,.733f*(seed-.5f)};
            float flake=n(b0*3.864f+bent*1.416f);
            float fine=n(b0*7.77f+bent*2.617f+V(t*.214f,t*.186f,-t*.401f));
            float field=.60f*seed+.242f*fold+.103f*flake+.055f*fine;
            float ahead=(field-.466f)*47.659f;
            float arc=smooth(-6.814f,6.014f,distance+ahead);
            float rho=arc*max(.021f,.789f+2.24f*(field-.5f)+.742f*(flake-.5f));
            if(t<82.05f){
                V fromWick=p-a.lampTip-V(.887f,1.194f,0);
                rho*=smooth(.947f,14.317f,dot(fromWick,fromWick));
            }
            float bevel=1-smooth(-1.1f,14.664f,distance+ahead);
            float haze=step*(.1771f*lerp(1,1.941f,still)*rho);
            float pass=1.f/(1+haze*(1+.46f*haze));
            float near=(.52f+.619f*fold+.52f*flake);
            float cell=1.63f*(.526f+.621f*field+.367f*fine);
            float roof=.751f+.386f*smooth(0,31,p.y);
            float contrast=.367f+.291f*near+.614f*(seed-.5f)+.421f*(fine-.5f);
            float grade=smooth(81.52f,82.717f,t);
            V scatter=mix(V(.153,.124,.099),V(.082,.087,.093),grade);
            scatter*=contrast*roof*(1+.997f*bevel)*max(.18f,1-.031f*(distance+ahead));
            scatter+=V(.025,.021,.013)*(1-grade)*cell;
            scatter+=V(.021,.022,.022)*(1-still)*(.72f+.683f*near);
            if(t<82.05f){
                float r2=dot(p-a.lampTip,p-a.lampTip);
                scatter+=V(.926,.412,.132)*(61.188f/(r2+47.17f));
            }
            V pearl=V(.0173,.0183,.0194)*max(.027f,.087f+.699f*seed+.932f*flake+.769f*(fine-.5f));
            V layer=mix(scatter,pearl,still);
            col+=layer*(weight*(1-pass));weight*=pass;
        };
        for(float d=d0+phase*step;d<stop&&weight>.005f;d+=step)layer(o+ray*d);
        if(t>=83.40f)weight=0;
        return {col,weight};
    }
};
inline void shroud(Image&b,const Lens&c,const Beat&a){
    if(a.t<80.805||a.t>=87.64)return;
    Cinders ash(a);
    bool macro=a.shot==COAL;
    // Continue the same dust field into the first inches of the carbon macro.
    // The new object comes out of it on a focus pull.
    Lens wind=c;
    if(macro)wind=Lens(cues(BLAST,84.999f).cam,b.w,b.h);
    int step=b.w<975?2:b.w<1281?3:b.w<1767?4:5;
    int w=(b.w-1)/step+2,h=(b.h-1)/step+2;
    Haze sky(w,h),tau(w,h);
    for(int j=0,k=0;j<h;j++)for(int i=0;i<w;i++,k++){
        int x=min(b.w-1,i*step),y=min(b.h-1,j*step);
        float z=macro?65.f:b.z[y*b.w+x]>0?1.f/b.z[y*b.w+x]:150.f;
        auto value=ash.ray(wind.eye,wind.ray(x,y),z,.467f+h2(i,j,13277)*.063f);
        sky.q[k]=value.glow;tau.q[k]={value.transmission,z,0};
    }
    float q=1.f/step;
    for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++){
        V col=sky(i*q,j*q),veil=tau(i*q,j*q);
        // Resolve the volumetric boundary against the actual silhouette.
        // At a depth discontinuity a low resolution sample may stop on the
        // wall while this pixel is on a lip a metre nearer the lens.
        if(!macro&&a.t<83.28){
            float stop=b.z[k]>0?1.f/b.z[k]:150.f;
            if(abs(veil.y-stop)>1.006f){
                auto sample=ash.ray(wind.eye,wind.ray(i,j),stop,.551f);
                col=sample.glow;veil.x=sample.transmission;
            }
        }
        float e=smooth(82.19f,83.19f,a.t)*(1-smooth(85.23f,87.37f,a.t));
        if(e>.001f){
            float x=(i+.5f)/b.w,y=(j+.5f)/b.h;
            float time=float(a.t)-83.81f,slip=time*.378f-.136f*smooth(-.15f,1.2f,time);
            float broad=ash.n(4.59f*x+slip,3.481f*y-.534f*slip,slip*1.739f);
            float thread=ash.n(12.681f*x+.865f*broad+2.053f*slip,9.637f*y+.614f*broad-.82f*slip,3.616f*slip);
            float fine=ash.n(31.183f*x+thread+5.169f*slip,24.741f*y-.17f*thread-2.281f*slip,6.538f*slip);
            float density=.656f*(broad-.5f)+.474f*(thread-.5f)+.304f*(fine-.5f);
            col*=1+.981f*e*density;
        }
        b.l[k]=mix(b.l[k],col+b.l[k]*veil.x,ash.mixDown);
    }
}
inline void fallingDust(Image&b,const Lens&c,const Beat&a){
    if(a.t<80.805||a.t>=87.64)return;
    Cinders ash(a);
    bool macro=a.shot==COAL;
    Lens wind=macro?Lens(cues(BLAST,84.999f).cam,b.w,b.h):c;
    // Keep the most tangible part of that cloud travelling through the lens.
    Motes film(b,wind,a);
    if(ash.t>83.01f){
        float racking=smooth(83.058f,83.39f,ash.t);
        film.aperture=lerp(film.aperture,.061f*wind.f,racking);
        film.inverse=lerp(film.inverse,1/16.21f,racking);
    }
    if(macro){
        // The carrier of the transition is still in the room, looking at the
        // preceding lens rather than at the surface a few centimetres away.
        for(auto&z:b.z)z=0;
    }
    float stop=min(84.74f,float(a.t));
    float t=stop-81.9f+.181f*max(0.f,float(a.t)-84.74f);
    float fr=ash.front;
    Rand g{765833};
    for(int i=0;i<12640;i++){
        float x=g(-45,40),z=g(-61,62),y=g(-4,42);
        float w=g(.219f,.937f),v=g(.03f,.79f),radius=g(.012f,.059f)*g(.51f,1.487f);
        if(i%17==0)radius*=1.93f;
        float phase=g(0,2*pi);
        V pt{x+3*t*w+2.01f*sinf(t*4.76f+phase),y-4.86f*t*v+.91f*sinf(t*7.451f+phase),-61+123*fract((z+45.374f*t*w+61)/123)};
        float visible=smooth(-7.65f,6.617f,fr-pt.z-pt.x*.463f+.217f*pt.y);
        if(visible<.005f)continue;
        float distance=length(pt-wind.eye);
        if(distance<3.19f)continue;
        float k=ash.mixDown*visible*peak(distance,lerp(36.7f,22.17f,ash.still));
        V col=i%5?V(.287,.303,.315)*(.47f+.618f*w):V(.003,.002,.0016);
        if(a.t<82.05){
            V d=pt-a.lampTip;
            float light=1.f+45.6f/(dot(d,d)+1.27f);
            col*=mix(V(1,.946f,.853f),V(light,light*.512f,light*.19f),smooth(81.973f,81.381f,a.t));
        }
        col*=lerp(1.f,.646f,ash.still);
        if(k<.02f)continue;
        V dv{3*w+9.56f*cosf(t*4.76f+phase),-4.86f*v+6.76f*cosf(t*7.451f+phase),45.374f*w};
        dv*=1-.811f*smooth(84.48f,85.04f,float(a.t));
        film.drop(pt,radius,col,k*.912f,dv);
    }
}
inline void gritFall(Image&b,const Lens&c,const Beat&a){
    if(a.shot!=TREMOR||a.t<69.251f)return;
    Motes motes(b,c,a);Rand g{43622};
    for(int i=0;i<587;i++){
        float born=69.289f+5.6f*sq(g(0,.329f)),age=float(a.t)-born;
        float x=g(-24.39f,1.21f),z=g(-10.44f,14.21f);
        float h=g(14,28),rate=g(216,831),r=g(.0097f,.0511f);
        float horizontal=g(-4.63f,14.49f),depth=g(1.13f,9.17f);
        if(i%3==2){rate*=.219f;r*=.627f;}
        if(i%5==1){rate*=.444f;}
        if(i%8==0)r*=2;
        if(age<=0)continue;
        float impact=sqrtf(2*h/rate);
        float y=age<impact?h-.5f*rate*age*age:abs(sinf((age-impact)*32.1f))*1.847f*expf(-(age-impact)*7.418f);
        float slide=min(age,impact)+.191f*(1-expf(-4.161f*max(0.f,age-impact)));
        V q{x+horizontal*slide,y+r,z+depth*slide};
        V col=V(.426,.267,.136)*(.614f+1.374f*fall(q.x+15,9.464f));
        if(age>=impact)col*=.541f;
        float bounce=age<impact?1:smooth(impact+.29f,impact,age);
        motes.drop(a.desk(q),r,col,.92f,{horizontal*bounce,age<impact?-rate*age*.736f:8*sinf(7*age)*bounce,depth*bounce});
    }
}
}
