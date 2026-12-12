#pragma once
#include "surface.h"
#include "../milo/arc.h"
namespace water::pool {
struct Entry {
    float age=-1.f;
    V place;
    int who=0;
    milo::Dive girl{};
    Impact impact;
    Rings dive;
    void set(const Cue& c){
        impact.set(c);
        if(impact.active){age=impact.age;place=landing(0);who=2;return;}
        who=c.shot==PIKE;
        place={who?-6.9f:-6.7f,0,0};
        age=(who||c.shot==SWAN||c.shot==DEEP)?c.t-milo::entry(who):-1.f;
        if(age>=0){
            girl=milo::dive(c.t);
            float t=age*(who?1.046f:1.f);
            dive.start(place);
            dive.send(t-.001f,.051f,-.019f,.176f);
            dive.send(t-.035f,.098f,-.049f,.433f);
            dive.send(t-.087f,.136f,.022f,.331f);
            dive.send(t-.176f,.087f,.051f,.629f);
            dive.send(t-.287f,.062f,-.032f,-.188f);
            dive.ready();
        }
    }
    // For a clean hands-first entry, each pulse is fed into the same
    // narrowing hollow. The short last pulse appears at the heels.
    inline float value(V p)const{
        if(impact.active)return impact.value(p);
        if(age<=.0f||age>3.9f)return 0.f;
        V v=p-place;
        float t=age*(who?1.046f:1.f);
        float distance2=v.x*v.x+v.z*v.z;
        if(distance2>sqr(dive.reach+.183f))return 0.f;
        float r=sqrtf(distance2+.000001f);
        float lateral=(v.x*v.z+.256f*(v.z*v.z-v.x*v.x))/(r+.033f);
        float base=dive.h(r+.062f*lateral-.041f*v.x);
        if(t>.041f&&t<1.868f&&r<2.21f){
            // The falling collar drives a second, shorter train. Its
            // phase runs ahead of the group, overtaking its own crest.
            float radius=r+.059f*lateral-.017f*v.x;
            float half=.079f+.124f*t;
            float crest=radius-.097f-.872f*t;
            if(fabsf(crest)<half*2.73f){
                float phase=(28.3f-5.94f*t)*crest-.771f*sqr(crest/half)-.294f;
                float energy=window(t,.041f,.203f,1.086f,1.868f);
                base+=.0138f*energy*expf(-.923f*t)*sinf(phase)*bell(crest/half);
            }
        }
        if(r>1.088f||t>1.119f)return base;
        float x=v.x-.024f*ramp(.017f,.161f,t)-.125f*t;
        float rho=sqrtf(x*x+v.z*v.z);
        float spread=.051f+.084f*ramp(.014f,.091f,t);
        float tuck=window(t,.0f,.049f,.161f,.244f);
        float crown=bell((rho-spread)/(.038f+.011f*t))-.98f*bell(rho/(spread*.747f));
        float breakUp=cloud(13.6f*x+.892f*t,14.43f*v.z+2.83f*t,135+who*41)-.5f;
        float froth=window(t,.041f,.195f,.404f,1.119f)*bell(rho/(.217f+.342f*t));
        return base+tuck*.061f*crown+.074f*breakUp*froth;
    }
    inline V packet(V p) const {
        if(age<=0||age>4.331f)return {};
        if(impact.active&&(fabsf(p.x+5.76f)>4.5f||fabsf(p.z)>4.8f))return {};
        if(!impact.active&&hlen(p-place)>dive.reach+.197f)return {};
        float h=value(p);
        constexpr float eps=.011f;
        return {(value(p+X*eps)-h)/eps,(value(p+Z*eps)-h)/eps,h};
    }
    inline float air(V p,float px) const {
        if(impact.active)return impact.foam(p,px);
        if(age<0||age>2.41f)return 0;
        V d=p-place;
        d.x-=.096f*ramp(.012f,.20f,age)+.068f*age;
        float r2=d.x*d.x+d.z*d.z;
        float radius=.047f+.224f*ramp(.02f,.279f,age)+.141f*age;
        if(r2>4.f*radius*radius)return 0;
        float a=cloud(9.72f*d.x-3.36f*age,10.83f*d.z+1.15f*age,37);
        float b=cloud(27.13f*d.x+1.37f*age,23.3f*d.z-4.8f*age,873);
        float r=sqrtf(r2)/radius+.57f*(a-.5f)+.26f*(b-.5f);
        float shell=bell((r-.73f)*3.24f);
        float core=ramp(1.39f,.38f,r)*ramp(.055f,.244f,age);
        float alpha=(.72f*shell+.73f*core)*ramp(0,.038f,age)*expf(-1.68f*std::max(0.f,age-.27f));
        float grit=cloud(d.x*85.4f+age*4.1f,d.z*86.3f-age*3.73f,1683);
        alpha*=.77f+.71f*(b-.35f)+.86f*(grit-.47f)*ramp(.022f,.005f,px);
        return clip(alpha);
    }
    // Approximate only the depth at which to look into the submerged
    // colour plate. The silhouette, materials and all small detail come
    // back from the actual posed mesh. No second image of the child.
    inline float find(V p,V dir) const {
        if(age<0)return 0;
        V centre=(impact.active?(impact.swimmers[0].posed.hip+impact.swimmers[1].posed.hip)*.5f:girl.hips)-p;
        float at=dot(centre,dir);
        if(at< -1.4f||dot(centre,centre)-at*at>(impact.active?2.79f:2.10f))return 0;
        float hit=0.f,best=1;
        auto limb=[&](V a,V b,float width) {
            V w=b-a,r=a-p;
            float u=dot(dir,w),v=dot(dir,r);
            float l=clip((u*v-dot(w,r))/std::max(.000001f,dot(w,w)-u*u));
            float t=v+u*l;
            if(t<0.f)return;
            V c=r+w*l-dir*t;
            float d=dot(c,c)/(width*width);
            if(d<best){hit=t;best=d;}
        };
        if(impact.active){
            for(int j=0;j<2;j++){
                auto&a=impact.swimmers[j];auto&q=a.posed;
                float r=a.body;
                limb(q.head,q.shoulder,a.radius*1.47f);
                limb(q.hip,q.shoulder,r*1.21f);
                for(int s=0;s<2;s++){
                    limb(a.joint[s],q.hip+q.right*((s?1.f:-1.f)*r),r*.68f);
                    limb(q.hip,q.ankle[s],r*.74f);
                    limb(q.ankle[s],q.sole[s],r*.52f);
                }
            }
            return hit;
        }
        limb(girl.cap,girl.hips,.25f);
        for(int i=0;i<2;i++){
            limb(girl.hips,girl.knee[i],.17f);limb(girl.knee[i],girl.toe[i],.108f);
            limb(girl.shoulder[i],girl.elbow[i],.122f);limb(girl.elbow[i],girl.finger[i],.10f);
        }
        return hit;
    }
};
} // namespace water::pool
