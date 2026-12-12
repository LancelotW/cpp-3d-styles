#pragma once
#include "photography.h"
#include "../wash/bed.h"
#include "wrack.h"
#include "washline.h"
#include "footwork.h"
namespace tenants {
// A few grains of the drying crust cling to the shell before snapping
// back. The impetus comes from the moving lip or flank at each landing.
struct Knock {
    V p=0,axis=0;
    float radius=0,time=0,power=0;
    int id=0;
};
inline Knock impact(int j,float t,int tag,float power){
    auto b=block(t);
    auto s=b.shells[j];
    auto contact=support(s);
    V at=contact.p;
    auto left=block(t-.028f).shells[j];
    auto right=block(t+.015f).shells[j];
    V local=s.to(at);
    V velocity=(right.at(local)-left.at(local))/.043f;
    V axis=flat(velocity)+un(flat(at-shellCenter(s)))*1.913f;
    V dir=len2(axis)>.001f?un(axis):Z;
    return {at,dir,.077f+.052f*s.D,t,power,tag};
}
inline void spray(Stage&g,const Knock& k){
    if(!g.visible(k.p,1.08f))return;
    float t=g.s-k.time;
    if(t<-.477f||t>5.1f)return;
    V x=k.axis,z=cross(x,Y);
    int count=7+int(27*k.power);
    for(int n=0;n<count;n++){
        RNG rand(key(k.id,n,71413));
        float lift=rand(5.71f,24.42f)*k.power;
        float size=rand(.011f,.051f)*(.72f+.26f*k.power);
        float travel=rand(.65f,10.6f)*k.power;
        float age=max(0.f,t+rand(-.038f,.011f));
        V p=k.p+(x*rand(-.31f,.84f)+z*rand(-1.f,1.f))*k.radius;
        V fling=un(x*rand(.3f,1.04f)+z*rand(-1.13f,.822f));
        float airtime=lift*(2.f/981.f),ballistic=min(airtime,age);
        float bounce=clip(age-airtime,0.f,airtime*.164f);
        float height=ballistic*(lift-490.5f*ballistic)+bounce*(lift*.164f-490.5f*bounce);
        float surf=ballistic+.63f*bounce+.0086f*(1-expf(-29.f*max(0.f,age-airtime-bounce)));
        p+=fling*(surf*travel);
        float reveal=pulse(t,-.463f,-.188f,3.53f,5.08f);
        p.y=beachHeight(p.x,p.z)+height-size*(1.63f-1.43f*reveal);
        float spin=rand(-PI,PI)+surf*rand(-63.f,83.f);
        V shade=coast::limestone(rand(.026f,.99f),rand(.12f,.846f));
        M m(shade*.782f,SAND,n+4521,.588f,.52f);
        coast::grain(g,p,horizon(spin),size,size*rand(.48f,.79f),size*rand(.77f,1.27f),m,rand,5,true);
    }
}
inline void avalanche(Stage&g){
    auto emit=[&](int j,float t,int tag,float strength){
        if(g.s>=t-.47f&&g.s<t+5.1f)spray(g,impact(j,t,tag,strength));
    };
    emit(0,26.406f,5,.62f);emit(0,30.487f,7,.42f);
    emit(3,37.605f,9,.381f);emit(1,38.71f,12,.288f);
    emit(5,42.686f,14,.437f);
    for(int j=1;j<=4;j++){
        float strength=.371f+.14f*j;
        emit(j,thud[j]-.012f,17+j,strength);
        emit(j,thud[j]+rockTime(j)*.829f,26+j,strength*.735f);
        emit(j,thud[j]+rockTime(j)*2.812f,32+j,strength*.329f);
    }
}
inline void prepare(Stage& g,coast::StageFloor& floor,const Blocking& b){
    (void)footwork();
    soil.prepare(b,g.s);
    surfGeometry(g,b);
    floor.pressure.history(g.s);
    soil.print(floor.pressure);
    inscribe(floor.pressure,g.s);
    coast::ejecta(g,floor);tideLine(g);
    coast::amphipod(g);avalanche(g);
    honey::berm(g,ss(42.84f,41.73f,g.s));
    creep(g);
}
} // namespace tenants
