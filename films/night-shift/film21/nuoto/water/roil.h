#pragma once
#include "beads.h"
namespace water::pool {
// Millimetres of foam ride the displaced surface. A broken necklace of
// trapped air spreads out with the uprush and flattens as the water drains.
struct Roil {
    Beads& b;
    const Daylight& day;
    const Impact& hit;
    const Entry* solo=nullptr;
    inline float level(V p)const{
        return day.sample(p.x,p.z,.00782f).z+(solo?solo->value(p):hit.value(p));
    }
    inline void cell(V q,float r,float density,float hue,float flatten,float angle)const{
        q.y=level(q)+r*(.251f+.637f*hue);
        b.drop(q,r,density,hue,Beads::FIZZ,flatten,angle);
    }
    void patch(int j)const{
        const auto&a=hit.swimmers[j];
        bool close=hit.shot==AIR;
        float t=close?a.breach+.116f:hit.age;
        if(t<=0.f)return;
        float alive=ramp(.0f,close?.128f:.087f,t);
        float drain=expf(-(close?1.481f:.581f)*std::max(.0f,t-.24f));
        float reach=close?((j?.139f:.097f)+t*.174f):
                          ((j?.186f:.137f)+ramp(.017f,.473f,t)*.153f+t*.281f);
        V source=close?flat(a.crown):a.origin+X*(.091f+.144f*t);
        int n=close?(j?117:93):(j?226:171);
        float growth=ramp(.031f,close?.256f:.183f,t);
        for(int i=0;i<n;i++){
            Random rng{uint32_t(1838557+49207*i+17431*j+int(close)*5119721)};
            float theta=turn*(i+rng())/n;
            float phase=theta+.073f*sinf(theta*4.26f+6.7f*t);
            float chaos=rng.normal()*.351f;
            float front=1.f+.147f*cosf(5.0f*theta+j*1.13f)+.081f*sinf(9*theta-.31f);
            float radius=reach*(front+chaos);
            float size=rng(.45f,1.41f);
            if(!close&&rng()<.263f)radius*=rng(.23f,.87f);
            V axis=around(phase),side=cross(axis,Y);
            V mark=source+axis*radius;
            float width=rng(.009f,close?.041f:.119f)*(.41f+.57f*growth);
            float lean=rng.normal()*.275f;
            float weight=alive*drain*window(t,rng(-.06f,.041f),rng(.073f,.182f),rng(.991f,1.67f),rng(1.79f,3.47f));
            int count=int(size*rng(7.f,close?19.f:24.f));
            for(int k=0;k<count;k++){
                float s=rng.normal(),u=rng.normal();
                float f=sqr(rng());
                float r=(close?.00071f:.00121f)+(close?.00471f:.0093f)*f;
                float op=rng(.271f,.974f)*weight;
                V p=mark+width*(axis*(s*.559f+u*u*lean)+side*u);
                float dye=rng(.182f,.878f);
                float roll=rng.normal()*.451f;
                cell(p,r,op,dye,rng(.621f,.97f),roll);
            }
        }
    }
    // Contact with the surface of the returning parent parcel produces
    // a radial wave and, at sufficient normal speed, a few short jets.
    void contact(V q,float age,float mass,float speed,uint32_t seed)const{
        if(age<.0f||age>.511f)return;
        float scale=clip(speed*.287f);
        float strength=.0023f*scale*std::min(2.f,mass/.0072f);
        b.rain.push_back({flat(q),age,strength});
        if(age>.236f||mass<.0041f||speed<1.23f)return;
        float y=level(q);
        Random rng{seed};
        float thick=mass*rng(.421f,.793f);
        float power=.396f+scale*rng(.376f,.612f);
        int n=int(rng(3.9f,9.8f));
        for(int i=0;i<n;i++){
            float rise=power*rng(.413f,1.271f);
            float rim=rng(.171f,.613f);
            float dt=age-rng(.002f,.043f);
            V dir=around(turn*(i+rng())/n)*rim;
            float f=rng(.037f,.931f);
            float r=thick*rng(.293f,.951f);
            float h=dt*(rise-4.905f*dt);
            float opacity=ramp(.0f,.016f,dt)*ramp(.0f,.037f,h);
            float roll=rng(-.9f,.9f);
            if(opacity<.003f)continue;
            V p=flat(q)+Y*(y+h)+dir*dt;
            b.drop(p,r,opacity*.83f,f,Beads::SPRAY,1.f+.67f*scale,roll);
        }
    }
};
}
