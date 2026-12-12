#pragma once
#include "chips.h"
#include "flame.h"
#include "dust.h"
namespace pompeii {
// Only the near-black material in the last inches before the lens.
// These are the same grains as at the head of the carbon macro.
// The court and meal are extinguished independently by the simulation.
struct Cinders {
    const Beat&a;const Turbulence& n;
    float t,front,still,mixDown;
    explicit Cinders(const Beat&beat):a(beat),n(ovenFlow()),t(a.t){
        float z=std::min(85.f,t);
        front=-56.27f+(z-81.272f)*54.82f-14.649f*smooth(82.042f,83.42f,z);
        front-=36.731f*(1-smooth(80.873f,81.393f,z));
        still=1.f;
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
            float haze=step*(.1771f*lerp(1,1.941f,still)*rho);
            float pass=1.f/(1+haze*(1+.46f*haze));
            V pearl=V(.0173,.0183,.0194)*max(.027f,.087f+.699f*seed+.932f*flake+.769f*(fine-.5f));
            V layer=pearl;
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
    // It takes the eye a beat to recover a glint in the near-black
    // suspension. At the handoff this is the original exposure.
    float recovery=lerp(.298f,1.f,smooth(83.397f,84.647f,float(a.t)));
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
        b.l[k]=mix(b.l[k],col*recovery+b.l[k]*veil.x,ash.mixDown);
    }
}
inline void fallingDust(Image&b,const Lens&c,const Beat&a,float gain=1.f){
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
        col*=lerp(1.f,.646f,ash.still);
        if(k<.02f)continue;
        V dv{3*w+9.56f*cosf(t*4.76f+phase),-4.86f*v+6.76f*cosf(t*7.451f+phase),45.374f*w};
        dv*=1-.811f*smooth(84.48f,85.04f,float(a.t));
        float bridge=smooth(84.122f,84.702f,float(a.t));
        float sharp=.174f+.094f*w+.062f*cosf(phase);
        dv*=lerp(sharp,1.f,bridge);
        // In the first moments the nearest flakes are unlit. The
        // returning narrow beam reaches the finer grains first.
        float nearField=smooth(3.82f,10.818f,distance);
        float silt=.44f+.56f*smooth(.104f,.046f,radius);
        k*=lerp((.193f+.141f*v)*nearField*silt,1.f,bridge);
        film.drop(pt,radius,col,(k*.912f)*gain,dv);
    }
}
inline void gritFall(Image&b,const Lens&c,const Beat&a){
    if(a.shot!=TREMOR&&a.shot!=BLAST)return;
    float t=a.t;
    bool first=a.shot==TREMOR;
    float time=t-(first?69.29f:80.668f);
    if(time<-.05f||time>1.793f)return;
    Motes film(b,c,a);Rand g{319967};
    for(int i=0;i<1911;i++){
        float begin=.014f+sq(g())*.566f;
        float u=time-begin;
        float x=first?g(-30.f,2.91f):g(-25.47f,21.281f);
        float z=g(-6.376f,16.387f);
        float lift=g(13.79f,21.412f);
        float wind=g(-13.661f,17.91f),fall=g(16.18f,126.11f);
        float scale=g(.0036f,.027f),turn=g(-pi,pi);
        float v=g(.36f,1.16f);
        if(i%8==0)scale*=1.33f;
        if(u<=0||u>1.14f)continue;
        float y=lift-u*fall-10.83f*sq(u);
        if(y<=.01f)continue;
        float s=smooth(0,.061f,u)*smooth(.024f,1.411f,y)*smooth(1.14f,.514f,u);
        V q=a.desk({x+u*wind+u*sinf(u*4.683f+turn),y,z+3.177f*u});
        V ds{wind,-fall-21.66f*u,3.177f};
        V d=q-a.lampTip;
        float reflected=37.317f/(dot(d,d)+7.819f);
        V light=V(.171f,.14f,.099f)+V(.818f,.381f,.099f)*reflected;
        film.drop(q,scale,light*v,.689f*s,ds*.349f);
    }
    // Short puffs at impact. Broken particles leave the same point
    // at different angles, lose momentum, then fall back into the dust.
    for(int ring=0;ring<7;ring++){
        cornice::Flight hit(ring+(first?0:345));
        float dt=t-hit.hit;
        if(dt<=0||dt>.623f)continue;
        Rand wind{hash(743891u+ring)};
        float weight=(ring==0?.73f:.327f)*smooth(.52f,.076f,dt)*smooth(.004f,.052f,dt);
        int count=ring==0?244:119+wind.pick(78);
        V longAxis=norm(hit.speed+X*1.877f+Z*1.438f);
        V normal=cross(longAxis,Y);
        float extent=wind(.531f,1.721f);
        for(int i=0;i<count;i++){
            float spread=wind(.23f,1.328f);
            float lift=wind(.711f,6.265f),gravity=wind(4.361f,17.47f);
            float r=wind(.0047f,.0216f),energy=wind(.238f,1.17f);
            float rate=wind(3.41f,9.22f),drag=expf(-rate*dt);
            float step=(1-drag)/rate;
            float lateral=wind(-6.715f,8.369f)*spread;
            float drift=wind(-6.516f,24.731f)*extent*spread;
            float phase=wind(0,tau);
            V d=longAxis*drift+normal*lateral+Y*lift;
            V scatter=ground(phase)*wind(.012f,.264f);
            V p=hit.spot+scatter+d*step-Y*(gravity*dt*dt);
            p.x+=.414f*sinf(9.721f*dt+phase)*smooth(0,.403f,dt);
            if(p.y<.034f)continue;
            V v=d*drag-Y*(2*gravity*dt);
            V col=V(.341f,.248f,.134f)*energy;
            film.drop(a.desk(p),r,col,weight*.491f,v);
        }
    }
}
}
