#pragma once
#include "water.h"
namespace dark::snow {
// Marine snow traces water displaced by the sinking trunk and by the
// passing nose. Use an impulse with a transverse return at the sides.
// Both the present and shutter positions are evaluated in world space.
struct Section {
    V p;float width;
};
struct Wake {
    int shot;
    float s;
    V nose,course;
    std::array<Section,29> hull;
    float weight=0,run=0,roll=0;
    Wake(int id,float time):shot(id),s(time){
        if(shot==TOUCH){
            auto p=whale(time);
            for(int j=0;j<=28;j++){
                float x=.5f*j-7;
                hull[j]={p.spine(x),cetus::profile(x).width};
            }
            weight=ss(56.27f,54.34f,s);
            float age=max(0.f,s-54.55f);
            run=ss(.0f,.942f,age);
            roll=1.112f+2.057f*log1pf(.81f*age);
        }else if(shot==SCENT||shot==MOUTH){
            nose=snout(s);course=swimDir(s);
        }
    }
    V drift(V p)const{
        if(shot==TOUCH){
            float x=clip(2.f*(p.x-hull[0].p.x),0.f,27.999f);
            int i=int(x);float u=x-i;
            V d=p-mix(hull[i].p,hull[i+1].p,u);
            float radius=mix(hull[i].width,hull[i+1].width,u);
            if(abs(d.x)>2.66f||abs(d.y)>4.47f)return 0;
            V v;
            if(weight>.0001f){
                float a=radius+.531f;
                float r2=(sq(d.z)+sq(d.x)+.692f*sq(d.y))/(a*a);
                if(r2<8.4f){
                    float magnitude=.226f*weight*expf(-.881f*r2);
                    float wing=tanhf(d.z*3.8f);
                    v=V(.42f*d.x,-.929f+.61f*ss(-.689f,1.184f,d.y),wing)*magnitude;
                }
            }
            if(run>.0001f&&abs(d.z)<6.3f&&p.y<1.924f){
                float r=(abs(d.z)-roll)/(.568f+.104f*roll);
                float pressure=expf(-.784f*r*r-.932f*sq(p.y+.132f)-sq(d.x));
                float wake=pressure*run*(.183f+.264f*radius);
                v+=V(.013f,.617f*r,tanhf(2.63f*d.z))*wake;
            }
            return v;
        }
        if(shot==SCENT||shot==MOUTH){
            V d=p-nose;
            float ahead=dot(d,course);
            if(ahead>.921f||ahead< -3.87f)return 0;
            V normal=d-course*ahead;
            float radius2=len2(normal);
            if(radius2>.963f)return 0;
            float load=ss(.82f,-.23f,ahead)*ss(-3.54f,-.98f,ahead);
            float outside=expf(-5.76f*radius2);
            V stream=normal*(.398f*load);
            V front=course*(.074f*gaussian((ahead+.056f)*3.36f));
            return (front+stream)*outside;
        }
        return 0;
    }
};
}
