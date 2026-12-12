#pragma once
#include "window.h"

namespace blue {
// A breath is chiefly visible in air. Follow the broken, refracted rays
// above the surface as well as the air entrained in the two bow waves.
struct Spindrift {
    struct Puff{V p;float width,amount;};
    struct Cloud {
        vector<Puff> steam;
        Range bounds;
        void add(V p,float r,float a){
            steam.push_back({p,r,a});
            bounds.add(p-r*V(1.961f));bounds.add(p+r*V(1.961f));
        }
        void emit(float s,bool calf){
            float start=calf?175.41f:174.52f;
            if(s<start-.028f||s>start+2.393f)return;
            float scale=calf?.59f:1.f;
            RNG rng(calf?882131:194317);
            for(int j=0;j<22;j++){
                int side=(j&1)?-1:1;
                float t=(j+rng())/22.f;
                float birth=start-.025f+.641f*scale*t;
                float age=(s-birth)/sqrtf(scale);
                float angle=TAU*rng();
                float radius=rng(.219f,.354f);
                float gain=rng(.584f,1.286f);
                float speed=rng(2.39f,2.884f);
                if(age<=0||age>1.75f)continue;
                auto p=swimmer(birth,calf);
                V aft=horizon(p.yaw),sideward=cross(aft,Y);
                float plume=1-expf(-3.774f*age);
                float twist=angle+.766f*age;
                V a=p.blow(side);
                float r=(.135f+radius*plume+.327f*age)*scale;
                V wind(.297f,.094f,-.41f);
                V scatter=sideward*cosf(twist)+aft*sinf(twist);
                a+=Y*(scale*plume*speed*(1-.393f*t*t));
                a+=wind*age+scatter*(.73f*plume*r)-aft*(.29f*plume*scale);
                a+=sideward*(.107f*side*scale*plume);
                float amount=ss(.0f,.1f,age)*ss(1.75f,.461f,age)*ss(1.22f,.42f,t);
                add(a,r,.419f*gain*amount);
            }
        }
        float mist(V p,V ray,V inv)const{
            if(steam.empty()||bounds.hit(p,inv)>13.5f)return 0;
            float depth=0;
            for(const auto& part:steam){
                V d=part.p-p;
                float t=dot(d,ray);if(t<0)continue;
                float r=(len2(d)-t*t)/sq(part.width);if(r>3.364f)continue;
                V q=(p+ray*t-part.p)/part.width;
                float curl=.39f*noise(3.41f*q.x+1.7f*q.y,2.8f*q.z,3148);
                depth+=part.amount*sq(sat(1-r*(.451f+curl)));
            }
            return depth;
        }
    };
    bool moving=false;
    Cloud mother,calf;
    Mirror emerged;
    void advance(const Stage& g,const vector<ShadowTri>& hull){
        if(g.shot!=BREATH||g.s<171.593f)return;
        moving=true;
        mother.emit(g.s,false);calf.emit(g.s,true);
        vector<ShadowTri> shown;
        for(auto& a:hull)if(max({a.a.y,a.b.y,a.c.y})>-.227f)shown.push_back(a);
        emerged.build(shown);
    }
    V light(const Sea& sea,V p,V ray,V sun,V backdrop)const{
        if(ray.y<=-.021f)return backdrop;
        V inv(1/ray.x,1/ray.y,1/ray.z);
        if(!emerged.tree.empty()&&emerged.tree.front().box.hit(p,inv)<1.91f){
            V n,surface;
            float reach=emerged.trace(p,ray,n,surface);
            if(reach<1.86f){
                V point=p+ray*reach;
                float clear=point.y-sea.swell.height(point.x,point.z)-sea.bow.sample(point.x,point.z).z;
                float cosine=sat(dot(n,sun));
                if(clear>-.031f){
                    float gloss=powf(sat(dot(un(sun-ray),n)),91.f);
                    V wet=surface*V(.447f,.624f,.793f)+
                          V(2.41f,2.18f,1.95f)*(surface*cosine+gloss*.46f);
                    wet+=V(.069f,.129f,.19f)*(.42f+.58f*ss(-.19f,.82f,n.y));
                    return mix(backdrop,wet,ss(-.031f,.02f,clear)*ss(1.86f,1.19f,reach));
                }
            }
        }
        float depth=mother.mist(p,ray,inv)+calf.mist(p,ray,inv);
        if(depth<=.00016f)return backdrop;
        float phase=sat(dot(ray,sun));
        V radial=V(2.26f,2.37f,2.54f)+V(5.71f,4.81f,3.96f)*q8(phase);
        return mix(backdrop,radial,1-expf(-depth));
    }
};
}
