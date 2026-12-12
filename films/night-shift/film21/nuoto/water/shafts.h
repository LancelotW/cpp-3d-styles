#pragma once
#include "entry.h"
#include "porcelain.h"
namespace water::pool {
// Refract the shadow of the moving swimmer onto the sunlit tiles.
// The narrow depth atlas above water cannot see this shadow because
// the intervening body is on the submerged part of the light path.
struct WakeShadow {
    struct Bone {V a,b;float r;};
    Bone bones[32]{};
    V middle{};
    int n=0;
    static inline V project(V p){return {p.x-plumb.x*p.y,p.y,p.z-plumb.z*p.y};}
    void read(const Entry& e) {
        n=0;if(e.age<0)return;
        const auto& a=e.girl;
        auto add=[&](V p,V q,float r){bones[n++]={project(p),project(q),r};};
        if(e.impact.active){
            middle=project((e.impact.swimmers[0].posed.hip+e.impact.swimmers[1].posed.hip)*.5f);
            for(auto& body:e.impact.swimmers){
                const auto&p=body.posed;
                add(p.head,p.head,body.radius);
                add(p.shoulder,p.hip,body.body*.88f);
                for(int j=0;j<2;j++){
                    add(p.hip,p.ankle[j],body.body*.407f);
                    add(p.ankle[j],p.sole[j],body.body*.25f);
                    add(body.joint[j],body.ports.elbow[j],body.body*.259f);
                    add(body.ports.elbow[j],body.ports.palm[j],body.body*.195f);
                    add(body.ports.palm[j],body.ports.fingers[j],body.body*.147f);
                }
            }
            return;
        }
        V h=(a.shoulder[0]+a.shoulder[1])*.5f;
        middle=project(a.hips);
        add(a.cap,a.cap,.126f);add(h,a.hips,.156f);
        for(int i=0;i<2;i++){
            add(a.hips,a.knee[i],.076f);add(a.knee[i],a.ankle[i],.050f);
            add(a.ankle[i],a.toe[i],.040f);add(a.shoulder[i],a.elbow[i],.051f);
            add(a.elbow[i],a.finger[i],.032f);
        }
    }
    inline float at(V p)const {
        if(!n)return 1.f;
        V q=project(p);
        if(fabsf(q.x-middle.x)>1.69f||fabsf(q.z-middle.z)>1.42f)return 1.f;
        float occlusion=0;
        for(int k=0;k<n;k++){
            const auto& a=bones[k];
            V d=a.b-a.a,r=q-a.a;
            float t=clip((d.x*r.x+d.z*r.z)/std::max(1.e-7f,d.x*d.x+d.z*d.z));
            float y=a.a.y+t*d.y;
            if(y<=p.y||y>=.097f)continue;
            float v=sqrtf(sqr(r.x-d.x*t)+sqr(r.z-d.z*t));
            float blur=.031f+.054f*(y-p.y);
            occlusion=std::max(occlusion,ramp(a.r+blur,a.r-.9f*blur,v));
        }
        return 1.f-.79f*occlusion;
    }
};
// Integrate the in-scattered sunlight along a sparse bundle of camera
// rays. A three-point depth profile holds the short path to the swimmer,
// the longer path to the surface, and the full path to the back wall.
// The tower shadow is sampled where each light beam enters the pool.
struct Shafts {
    static constexpr int nx=224,nz=112;
    int w=0,h=0;
    std::vector<float> shade;
    std::vector<V> energy;
    bool ready=false;
    inline float sunAt(float x,float z)const {
        float u=(x+end)*(nx-1)/length,v=(z+side)*(nz-1)/width;
        if(u<0||u>=nx-1||v<0||v>=nz-1)return 0.f;
        int i=int(u),j=int(v);u-=i;v-=j;
        auto p=shade.data()+i+j*nx;
        return lerp(lerp(p[0],p[1],u),lerp(p[nx],p[nx+1],u),v);
    }
    void prepare(const Cue& c,const Daylight& day){
        if(ready)return;
        w=std::clamp(c.w/4,160,352);h=std::max(32,w*c.h/c.w);
        shade.resize(nx*nz);energy.resize(w*h);
        for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)
            shade[i+j*nx]=through({-end+length*i/(nx-1),0,-side+width*j/(nz-1)});
        float rx=(c.w*.5f)/c.focal,ry=(c.h*.5f)/c.focal;
        V p=c.eye-plumb*c.eye.y;
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            V ray=unit(c.forward+c.right*(rx*(2.f*i/(w-1)-1))+c.up*(ry*(1-2.f*j/(h-1))));
            V dir=ray-plumb*ray.y;
            V e;
            float measure=0,total=0;
            float stop=std::min(masonry(c.eye,ray).t,ray.y>0?(-c.eye.y/ray.y):1.e6f);
            for(int s=0;s<48;s++){
                float d=(s+.5f)*.261f;
                if(d<stop) {
                    V q=p+dir*d;
                    float z=std::max(0.f,-c.eye.y-ray.y*d);
                    float shadow=sunAt(q.x,q.z);
                    float focus=day.caustic.body(q.x,q.z,z);
                    float phase=1.f+1.31f*(focus-1.f)/(1.f+.43f*fabsf(focus-1.f));
                    float power=shadow*(.30f+.70f*phase)*(1.f-.099f*z);
                    float weight=1.f/(1.f+.044f*d);
                    measure+=weight*power;total+=weight;
                }
                if(s==11)e.x=measure/std::max(.01f,total);
                if(s==23)e.y=measure/std::max(.01f,total);
            }
            e.z=measure/std::max(.01f,total);energy[i+j*w]=e;
        }
        ready=true;
    }
    inline float light(const Cue& c,V ray,float distance)const{
        float s=c.focal/std::max(.02f,dot(ray,c.forward));
        float x=std::clamp((.5f+dot(ray,c.right)*s/c.w)*(w-1),0.f,w-1.001f);
        float y=std::clamp((.5f-dot(ray,c.up)*s/c.h)*(h-1),0.f,h-1.001f);
        int i=int(x),j=int(y);x-=i;y-=j;
        auto p=energy.data()+w*j+i;
        V e=mix(mix(p[0],p[1],x),mix(p[w],p[w+1],x),y);
        float sum=distance<6.264f?lerp(e.x,e.y,clip((distance-3.132f)/3.132f)):
                                     lerp(e.y,e.z,clip((distance-6.264f)/6.264f));
        return sum;
    }
};
} // namespace water::pool
