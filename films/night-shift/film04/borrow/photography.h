#pragma once
#include "dance.h"

#include "sediment.h"
inline Blocking tracingBlock(float s){return s<20.f?tenants::evaluate(s,true):Blocking{};}

#define ground beachHeight
#include "brace.h"
#include "../shore/lens.h"
#include "../shore/optics.h"
#define block tracingBlock
#include "../shore/drift.h"
#undef block
#include "../shore/strand.h"
namespace coast {
inline float sandRay(V eye,V ray){
    float d=seaBed(eye,ray);
    if(d<=.03f||abs(ray.y)<.014f||abs(ray.y)>.41f)return d;
    V p=eye+ray*d;
    if(p.x<-18.4f||p.x>18.4f||p.z<-9.99f||p.z>6.01f)return d;
    float slope=ray.y+(p.z>4?.022f*ray.z:0.f);
    if(abs(slope)<.012f)return d;
    for(int k=0;k<4;k++){
        float delta=beachHeight(p.x,p.z)-p.y;
        if(abs(delta)<.00044f)break;
        d+=clip(.683f*delta/slope,-.282f,.282f);
        p=eye+ray*d;
    }
    return d;
}
struct MovingShot:Shot {
    using Shot::Shot;
    Camera lens(int w,int h,const Blocking&b)const{
        if(id==3||id==4)return Shot::lens(w,h,b);
        V point,eye,sharp;
        float F,tilt,iris;
        if(id==5){
            // When Blue skirts the front row, preserve all of the growing
            // curve. Come up and over the lip as he tucks in at the end.
            float lift=ss(-.071f,.733f,t);
            float run=tenants::pulse(t,.036f,.28f,.395f,.68f);
            float left=ss(.083f,.59f,t);
            point=V(2.185f-2.35f*left,1.083f,-1.807f+1.928f*ss(.274f,.785f,t)-.713f*run);
            eye=V(3.522f-4.63f*t,16.862f+13.017f*lift,-17.89f+6.81f*t);
            F=.859f+.037f*ss(.46f,.91f,t);tilt=-.035f+.064f*sm(t);
            iris=.104f;sharp=point;
        }else if(id==6){
            float rise=ss(.83f,3.882f,local);
            float step=ss(3.545f,4.847f,local);
            float give=ss(4.219f,5.68f,local);
            float follow=ss(4.986f,6.981f,local);
            float release=tenants::pulse(local,3.389f,4.543f,5.111f,6.342f);
            point=V(6.484f-.294f*rise-4.455f*follow,1.763f-.357f*step+.227f*follow,
                    1.119f-.774f*step-1.586f*release+.103f*follow);
            eye=point+V(-.474f-2.155f*rise+2.84f*give,
                    4.18f+3.337f*rise+.634f*step-.742f*follow,-15.621f-.426f*rise+.668f*follow);
            F=.949f+.076f*rise-.113f*give+.053f*follow;
            auto& a=b.crabs[4];auto&d=b.crabs[3];
            V p=a.p+Y*(a.D*.355f)+a.f()*(a.D*.152f);
            V q=d.p+Y*(d.D*.361f)+d.f()*(d.D*.173f);
            sharp=mix(mix(p,point,.318f),mix(center(b.shells[4]),q,.47f),ss(4.46f,5.713f,local));
            iris=.143f-.046f*release;tilt=-.0167f+.034f*sm(t);
        }else{
            // Let the vacancy lead the pan by half a stride. The next
            // pair is already in view when its smaller claw takes hold.
            float a=ss(1.983f,4.051f,local),d=ss(5.164f,6.829f,local),e=ss(7.64f,9.319f,local);
            float tip=tenants::pulse(local,1.089f,1.943f,2.366f,3.301f);
            float duck=tenants::pulse(local,4.511f,5.067f,5.614f,6.523f);
            float dart=tenants::pulse(local,7.02f,7.621f,8.023f,8.754f);
            float x=1.026f-5.065f*a-4.137f*d-3.211f*e;
            point=V(x,1.612f-.318f*a-.263f*d-.181f*tip-.177f*duck-.168f*dart,
                    -.177f-.716f*a+.248f*d+.573f*e-.889f*tip-.948f*duck-.57f*dart);
            eye=point+V(-1.196f+2.541f*a-2.443f*d+1.406f*e,
                    6.583f+.168f*a-1.491f*d-1.28f*e,-12.146f+.542f*a+1.067f*d+1.258f*e);
            F=.862f+.032f*a+.069f*d+.196f*e;
            iris=.113f;tilt=.011f*cosf(t*PI);
            sharp=point;
        }
        V f=un(point-eye),r=un(cross(Y,f)),u=un(cross(f,r));
        float sway=.00172f*sinf(seconds*1.12f+.346f)+.000479f*sinf(4.348f*seconds);
        float nod=.00131f*sinf(seconds*1.371f+.17f)+.000611f*sinf(4.538f*seconds+.44f);
        point+=(r*sway+u*nod)*(len(point-eye)/F);
        Camera cam(w,h,eye,point,F,tilt+.538f*sway);
        cam.focus=max(.32f,dot(sharp-eye,cam.f));cam.iris=iris;
        return cam;
    }
};
}
namespace coast {
// A low belly looking straight into wet grains has almost no view of
// the skylight. The contact map already shadows the beach. On the shell
// itself take away the cold environmental bounce lost to those grains.
inline V nearBeach(const FilmTri& f,float u,float v,V p,V view,float pixel,float sec,const Illumination& light){
    V colour=opaque(f,u,v,p,view,pixel,sec,light);
    if(p.y>.78f||(f.m.k!=SHELL&&f.m.k!=NACRE&&f.m.k!=PLASTIC))return colour;
    float gap=p.y-beachHeight(p.x,p.z);
    float span=.247f+.067f*clip(f.m.b,2.4f,6.7f);
    if(gap>=span)return colour;
    V n=un(f.a.n*(1-u-v)+f.b.n*u+f.c.n*v);
    if(dot(n,view)<0)n=-n;
    float screen=ss(span,.023f,gap)*ss(.59f,-.534f,n.y);
    float seal=ss(.092f,.002f,gap);
    float close=screen*(.58f+.143f*seal)+seal*.091f;
    return colour*(V(1.f)-V(.88f,.936f,.998f)*close);
}
}
#define opaque nearBeach
#define Shot MovingShot
#define seaBed sandRay
#include "../shore/camera.h"
#undef opaque
#undef seaBed
#undef Shot
#undef ground
