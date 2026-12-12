#pragma once
#include "scene.h"

// Covered part of one repeating blade swept past a ray. The primitive works
// across full turns too, so a slowing prop never has to change models.
inline float sweptBlade(float bearing,float duty,float sweep){
    auto primitive=[duty](float q){
        float i=floorf(q);
        return i*duty+min(q-i,duty);
    };
    float q=fr(bearing)+.5f*duty;
    return (primitive(q+.5f*sweep)-primitive(q-.5f*sweep))/sweep;
}

inline void exposeBlade(V &dst,float &coverage,const V &point,float radius,float tip,float turns,float speed,float pixel){
    float root=ss(.19f,.55f,radius);
    float chord=(.071f+.052f*root)*ss(1.423f,1.255f,radius);
    float duty=atan2f(chord,radius)*(3.f/PI);
    float sweep=max(.0023f+pixel*.54f/radius,speed*(3.f*.474f/24.f));
    float bearing=3.f*(atan2f(point.y,point.x)/TAU+turns-.0095f*radius*radius);
    float blur=ss(3.f,16.f,speed);
    float mask=mix(sweptBlade(bearing,duty,sweep),duty,.98f*blur);
    float rim=sweptBlade(bearing+.36f*duty,.145f*duty,sweep);
    rim=mix(rim,.145f*duty,.98f*blur);
    float g=ss(-.76f,1.f,(point.y+.33f*point.x)/radius);
    V steel=mix(rgb(21,25,33),rgb(59,72,83),g);
    V paint=mix(steel,rgb(165,159,132),tip*.91f);
    V gleam=V(.146f,.157f,.18f)*sq(g)+V(.31f,.34f,.37f)*ss(.776f,1.f,point.y/radius);
    gleam*=.18f+.82f*blur;
    float alpha=mask*ss(1.4f,1.376f,radius)*ss(.164f,.199f,radius);
    dst=mix(dst,paint+gleam,alpha)+V(.076f,.087f,.094f)*rim*ss(1.4f,1.376f,radius);
    coverage=mix(coverage,1.f,alpha);
}

// The tarmac streaks past the lens, but the umbra beneath the rubber stays
// with the aeroplane. Resolve that part after the background exposure.
inline void tyreShadows(Frame&out,const Action&act,const Camera&cam){
    if(act.take!=LAND&&act.take!=ANSWER)return;
    for(int side:{-1,1,0}){
        V hub=act.ship.at(act.hub(side));
        float height=max(0.f,hub.y-(side?.386f:.286f));
        if(height>.77f)continue;
        V ground(hub.x,0,hub.z),p=cam.project(ground);
        if(p.z<=.1f)continue;
        float h=.027f+height;
        float rx=(side?.183f:.106f)+.52f*h,rz=(side?.243f:.163f)+.7f*h;
        float strength=.83f/(1.f+9.62f*height);
        float pad=2.7f*max(rx,rz)*cam.F/p.z+3;
        for(int y=max(0,int(p.y-pad));y<=min(cam.h-1,int(p.y+pad));++y)
        for(int x=max(0,int(p.x-pad));x<=min(cam.w-1,int(p.x+pad));++x){
            V ray=cam.ray(x+.5f,y+.5f);
            if(ray.y>-.01f)continue;
            V d=cam.p-ray*(cam.p.y/ray.y)-ground;
            float dist=sq(dot(d,act.ship.r)/rx)+sq(dot(d,act.ship.f)/rz);
            if(dist<6)out.color(x,y)*=1.f-strength*expf(-dist);
        }
    }
}
