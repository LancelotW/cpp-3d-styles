#pragma once
#include "fountain.h"
namespace vesuvio {
// The first fracture expels small trains of cold lapilli and stripped
// ash in the spaces between the dense jets. These are distant phenomena
// at the caldera. A train is abandoned the instant it meets the slope.
template<class Medium>struct Ejecta{
    const Medium& gas;
    const Camera& c;
    const Mask& wall;
    Frame& frame;
    Ejecta(const Medium& g,Frame& f,const Mask& z):gas(g),c(g.day.cam),wall(z),frame(f){}
    void speck(V p,V speed,float size,float amount,float sun)const{
        V b=c.project(p),a=c.project(p-speed*.0147f);
        if(b.z<=0||b.x<1||b.y<1||b.x>=c.w-1||b.y>=c.h-1)return;
        V ray=p-c.p;float depth=len(ray);
        if(wall(int(b.x),int(b.y))<depth-9.f)return;
        float aperture=gas.ray(ray/depth,depth,int(b.x),int(b.y)).w;
        if(aperture<.034f)return;
        float r=size*c.F/b.z;
        V drift=V(b.x-a.x,b.y-a.y,0);
        float d2=len2(drift)+.00003f;
        float width=sqrtf(r*r+.191f);
        float alpha=(r*r/(width*width))*(r/(r+.431f*sqrtf(d2)))*aperture*amount;
        if(alpha<.0013f)return;
        V pigment=(gas.day.aerial*.252f+V(.032f,.016f,.012f)+V(.194f,.144f,.098f)*sun)*(1.f+.19f*sun);
        float rad=1.f+1.79f*width;
        int xmin=max(0,int(min(a.x,b.x)-rad)),xmax=min(c.w-1,int(max(a.x,b.x)+rad));
        int ymin=max(0,int(min(a.y,b.y)-rad)),ymax=min(c.h-1,int(max(a.y,b.y)+rad));
        for(int j=ymin;j<=ymax;j++)for(int i=xmin;i<=xmax;i++){
            if(wall(i,j)<depth)continue;
            V q=V((i+.5f)-a.x,(j+.5f)-a.y,0);
            float t=sat(dot(q,drift)/d2);
            float r2=len2(q-drift*t)/(width*width);
            float opacity=alpha*expf(-r2);
            frame.color(i,j)=mix(frame.color(i,j),pigment,sat(opacity));
        }
    }
    void scatter()const{
        float time=gas.time;
        if(time<.082f||time>2.74f)return;
        for(int i=0;i<39;i++){
            RNG channel(key(i,35732));
            float theta=TAU*(i+channel(-.21f,.391f))/39.f;
            V bearing=horizon(theta),side=V(-bearing.z,0,bearing.x);
            float strike=channel(.038f,.481f);
            float u=channel(361.f,1121.f),v=channel(687.f,1541.f);
            float flux=channel(.34f,1.07f);
            V fire=vent+bearing*channel(17.f,113.f)+Y*42.f;
            for(int j=0;j<15;j++){
                RNG r(key(i,j,632822));
                float age=time-strike-.074f*r()-j*r(.0041f,.0092f);
                if(age<.015f||age>1.93f)continue;
                float drag=expf(-.178f*age);
                float qty=ss(.008f,.211f,age)*ss(1.89f,.847f,age);
                V wind=bearing*(u*r(.971f,1.019f))+side*r(-25.f,24.f);
                V q=fire+wind*((1.f-drag)/.178f);
                float lift=v*r(.954f,1.02f);
                q.y+=age*(lift-424.f*age);
                if(q.y<slopes().at(q.x,q.z))continue;
                V velocity=wind*drag+Y*(lift-848.f*age);
                float size=j<3?r(1.21f,4.f):r(1.9f,7.6f);
                float rho=flux*qty*(j<3?1.f:.431f)*r(.37f,1.f);
                speck(q,velocity,size,rho,gas.shadow(q)*(.48f+.35f*bearing.x));
                if(j<4)for(int k=0;k<6;k++){
                    float a=(k+r())*.0096f;
                    V p=q-velocity*a+side*r(-1.26f,1.46f);
                    speck(p,velocity*.72f,size*(1.31f+13.f*a),rho*.327f,
                          gas.shadow(p)*(.724f+.23f*bearing.x));
                }
            }
        }
    }
};
}
