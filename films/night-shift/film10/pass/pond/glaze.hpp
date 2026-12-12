#pragma once
#include "body.hpp"
namespace pond { namespace glaze {
// The surface of the road and the smooth surface on the toad catch the
// same lights. Bind individual droplets to the sculpt, including a pendant
// at the jaw that is loosened when the throat settles.
inline V dew(const Life& a,float station,float theta){
    return body::model(a,station,theta,true);
}
inline void bead(Sculpt& sc,float station,float theta,float radius,float cling,int n){
    V p=dew(sc.a,station,theta);
    V longitudinal=norm(dew(sc.a,station+.018f,theta)-dew(sc.a,station-.018f,theta));
    V across=norm(dew(sc.a,station,theta+.014f)-dew(sc.a,station,theta-.014f));
    V normal=norm(cross(across,longitudinal));
    across=norm(cross(longitudinal,normal));
    float r=radius*(1+.045f*sc.a.breathe);
    V c=p+normal*(.102f*r);
    sc.bean(c,longitudinal*(r*cling),normal*(r*.793f),across*(r*.95f),sc.material(WaterBead),n);
}
inline constexpr float looseAt=61.774f;
inline V anchor(const Life& a){
    return dew(a,10.23f,2.47f);
}
inline V dropPoint(){
    Life a=score(looseAt);
    V world=a.world(anchor(a));
    return world-V(.00018f,.00152f,0);
}
inline float splashtime(){return looseAt+sqrtf(std::max(0.f,dropPoint().y)*2.f/9.806f);}
inline void pin(Sculpt& sc){
    const Life& a=sc.a;
    float dt=a.t-looseAt;
    V p=anchor(a);
    V centre=p+V(.16f,-.51f,.17f);
    float grow=pulse(58.2f,61.78f,a.t);
    float strain=pulse(61.46f,61.77f,a.t);
    float rad=.53f+grow*.41f;
    V scale(rad*.98f,rad*(1.18f+.87f*strain),rad);
    centre.y-=strain*1.01f;
    if(dt>0){
        V pos=dropPoint()+V(-.01f*dt,-4.903f*dt*dt,.002f*dt);
        centre=a.local(pos);
        if(dt>.087f) centre=V(24.f,24.f,10.f);
        scale=V(.77f,1.14f,.8f);
    }
    sc.seed(centre,scale,sc.material(WaterBead),13);
}
inline void dress(Sculpt& sc){
    // A long clean skyline over the forehead and shoulders, and a few
    // accumulated tears at the grooves. Most of the film remains invisible.
    for(int i=0;i<61;i++){
        unsigned j=110726+i*313u+sc.a.identity*311081u;
        float s=3.0f+9.77f*rnd(j), theta=-.53f+2.069f*rnd(j+67);
        float r=.112f+.54f*sq(rnd(j+101));
        bead(sc,s,theta,r,1.04f+.27f*rnd(j+45),r>.48f?11:7);
    }
    bead(sc,11.04f,.875f,.755f,1.22f,13);
    bead(sc,11.58f,.72f,.475f,.86f,11);
    bead(sc,12.32f,1.04f,.47f,1.31f,11);
    bead(sc,9.27f,1.12f,.519f,1.18f,11);
    bead(sc,7.8f,1.32f,.39f,1.16f,11);
    bead(sc,6.1f,.772f,.889f,1.26f,13);
    if(sc.a.identity==0) pin(sc);
    else {
        bead(sc,4.29f,.83f,.83f,1.43f,13);
        bead(sc,4.50f,.89f,.31f,1.07f,9);
        bead(sc,5.41f,.151f,.72f,1.28f,13);
        bead(sc,4.88f,.163f,.57f,1.03f,11);
    }
}
inline void glass(const Life& a,const Hit& hit,V p,Mat& m,V& n){
    V ray=n*(2.f*dot(n,hit.view))-hit.view;
    float rim=sq(1-sat(dot(n,hit.view)));
    float key=std::pow(sat(dot(ray,norm(V(.93f,.97f,.31f)))),90.f);
    float below=pulse(.12f,-.74f,n.y);
    float skin=field(p*.28f)*.69f+.45f;
    m.base=V(.054f,.042f,.028f)*skin*(1.21f-.32f*rim);
    m.coat=1.f;m.rough=.073f;m.metal=.018f;
    m.emit=(V(.008f,.011f,.014f)+V(.25f,.31f,.37f)*key+V(.129f,.109f,.065f)*below*(.72f+.67f*rim))*a.value;
}
}}
