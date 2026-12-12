#pragma once
#include "animal.h"
#include "../suspension.h"

namespace blue::glass {
struct Dust:Aperture {
    float t;
    Dust(Frame& image,const Stage& stage):Aperture(image,stage),t(stage.s-begins[VEIL]){}
    // Little flashes off the path of the falling fluke. Each is a point
    // source in the water. A short attack is followed by a longer decay.
    void encounter()const{
        struct Spark {float t,u,v,d,r,p;};
        static constexpr Spark glints[]={
            {.583f,.219f,.371f,.938f,.00043f,2.171f},
            {.897f,.242f,.398f,.967f,.00039f,1.369f},
            {1.84f,.828f,.677f,.522f,.00031f,1.012f},
            {2.87f,.618f,.258f,.418f,.00023f,1.73f},
            {3.06f,.641f,.308f,.479f,.00027f,1.318f},
            {3.51f,.705f,.368f,.726f,.00032f,2.101f}
        };
        for(const auto& a:glints){
            float dt=t-a.t;
            if(dt<-.016f||dt>.63f)continue;
            const auto z=stage(VEIL,g.w,g.h,a.t*24/(frames[VEIL]-1)).cam;
            V flow(-.021f,-.027f,.011f);
            V x=z.p+z.ray(a.u*g.w,a.v*g.h)*a.d+flow*dt;
            V q=c.project(x);
            float intensity=ss(-.016f,.031f,dt)*expf(-7.29f*max(0.f,dt-.033f));
            V color=V(.131f,.747f,1.031f)*(intensity*a.p);
            float blur=divergence(c,q.z);
            fleck(q,drift.velocity(x,flow),a.r*c.F/q.z,blur,color,1.62f,0);
            fleck(q,drift.velocity(x,flow),a.r*c.F/q.z*2.51f,blur*1.32f,color,.083f,0);
        }
    }
    // Faint, suspended organic aggregates close enough to catch the
    // operator's small macro lights. The heavy flocs slowly rotate.
    void dust()const{
        constexpr int count=7704;
        V current(-.0032f,-.0099f,.0085f);
        RNG r(19046845);
        for(int i=0;i<count;i++){
            float x=r(-.42f,.596f),y=r(-.507f,.376f),z=r(-.11f,.936f);
            float size=r(),m=r(),tilt=r(-PI,PI),hue=r(),floc=r();
            V home=V(7.402f,.109f,-5.361f)+V(x,y,z);
            float phase=tilt+(.636f+1.21f*m)*t;
            float e=.0031f+.0039f*m;
            V orbital=V(cosf(phase),sinf(phase*.613f),cosf(phase-.8f));
            V p=home+current*t+orbital*e;
            V rel=p-c.p;
            float d=dot(rel,c.f);
            if(d<.043f||d>.629f)continue;
            V q=c.project(p);
            if(q.x< -20||q.y< -20||q.x>g.w+20||q.y>g.h+20)continue;
            V velocity=current+V(-sinf(phase),.613f*cosf(phase*.613f),-sinf(phase-.8f))*e*(.636f+1.21f*m);
            V dv=drift.velocity(p,velocity);
            V c1=mix(V(.426f,.656f,.724f),V(.871f,.736f,.543f),hue);
            float a=dot(un(rel),c.f);
            float light=(.321f+.381f*ss(.621f,.983f,a))*(.57f+.612f*sq(cosf(phase)));
            float k=ss(.046f,.083f,d)*ss(.631f,.383f,d);
            float rad=(.000054f+.000203f*q4(size))*c.F/d;
            float blur=divergence(c,d);
            if(floc>.956f){
                for(int j=-1;j<=1;j++){
                    V off(cosf(phase+j*.313f),sinf(phase+j*.174f),0);
                    fleck(q+off*(.831f*j*rad),dv,rad*.721f,blur,c1*light,k*.66f,.836f);
                }
            }else fleck(q,dv,rad,blur,c1*light,k*(.171f+.325f*m),.681f);
        }
    }
    void record()const{dust();encounter();}
};
}
