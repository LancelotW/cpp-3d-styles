#pragma once
#include "../tessera/optics.h"
#include "choreography.h"
namespace solaire {
// Two small shadow cameras are enough for these lenses. One stays with
// the high window as its light sinks. The other looks out through the
// bull's eye of the sweeper's spun brass reflector.
struct Occultation {
    int w=0,h=0;float k=0;V centre,front,u,v;vector<float> film;
    bool perspective=false;
    V project(V p)const{
        V d=p-centre;
        float z=dot(d,front);
        float s=perspective?k/max(.015f,z):k;
        return {w*.5f+dot(d,u)*s,h*.5f+dot(d,v)*s,perspective?1.f/max(.015f,z):z};
    }
    void record(const Scene&s,V c,V axis,int size,float width,bool lens){
        perspective=lens;w=size;h=lens?size:int(.79f*size);k=size/width;
        centre=c;front=axis;u=norm(cross(front,Y));v=cross(front,u);
        film.assign(w*h,-100.f);
        int i=0;
        for(const auto& f:s.faces){
            ++i;
            if(f.m.texture==FLOOR||f.m.texture==GLASS||f.m.emit>.98f)continue;
            if(lens){
                if(i<=s.machineStart)continue;
                float a=dot(front,f.a-c),b=dot(front,f.b-c),d=dot(front,f.c-c);
                if(min({a,b,d})<.062f||min({a,b,d})>1.3f)continue;
            }
            raster<true>(film,nullptr,w,h,project(f.a),project(f.b),project(f.c),0);
        }
    }
    float visibility(V p,float nl)const{
        if(!w)return 0;
        V q=project(p);int i=int(q.x),j=int(q.y);
        if(i<3||j<3||i>=w-4||j>=h-4)return 1.f;
        float slope=min(4.6f,1.22f/max(.112f,abs(nl)));
        float z=q.z+max(.00022f,slope*(perspective?q.z:1.f)/k);
        const float*r=film.data()+j*w+i;
        float a=q.x-i,b=q.y-j;
        float k0=(r[-w-1]<z)*(1-a)+(r[-w]<z)+(r[-w+1]<z)+(r[-w+2]<z)*a;
        float k1=(r[-1]<z)*(1-a)+(r[0]<z)+(r[1]<z)+(r[2]<z)*a;
        float k2=(r[w-1]<z)*(1-a)+(r[w]<z)+(r[w+1]<z)+(r[w+2]<z)*a;
        float k3=(r[w+w-1]<z)*(1-a)+(r[w+w]<z)+(r[w+w+1]<z)+(r[w+w+2]<z)*a;
        return ((1-b)*k0+k1+k2+b*k3)*(1.f/9);
    }
};
struct Hour {
    Occultation sundial,projector;
    V key{sun},sunColour{2.77,1.941,1.005},fill{1,1,1},returnLight{1,1,1};
    V edge{.06,.11,.18};
    float beam=.7f,shift=0,night=0,glint=0;
    Hour(const Scene&s,const Stage&a){
        using namespace lamplight;
        int n=a.shot;
        float f=beat(a.t);
        if(n==car){
            // The dipped lens grazes one bevel, loses it, then finds the
            // whole setting. The old varnish is dull without the searchlight.
            beam=.63f;
            glint=.14f+.86f*bump(f,28.7f,3.17f)+.48f*bump(f,83.7f,3.9f);
        }else if(n==landing){
            beam=.26f;
            key=norm(V(-.413,.316,-.843));
            sunColour={3.43,2.015,1.02};
            fill={1,.931,.818};
        }else if(n==trial){
            float q=step(168,240,f);
            key=norm(V(-.453-.028*q,.355-.026*q,-.872));
            sunColour={3.342,2.223,1.002};fill={1.021,.947,.902};beam=.148f;
        }else if(n==copper){
            float q=step(240,280,f);
            key=norm(V(-.492-.289*q,.308-.183*q,-.885));
            sunColour=mix(V(4.45,1.78,.481),V(3.94,.74,.143),q);
            fill=mix(V(.866,.734,.822),V(.399,.369,.562),q);
            returnLight=mix(V(.994,.731,.547),V(.618,.408,.413),q);
            beam=.236f+.094f*q;night=.15f+.43f*q;
        }else if(n==blueHour){
            float q=step(280,320,f);
            key=norm(V(-.413,.304,-.841));
            fill=mix(V(.24,.397,.802),V(.128,.203,.492),q);
            returnLight={.191,.242,.473};
            sunColour=mix(V(.289,.467,.959),V(.155,.231,.506),q);
            beam=.432f+.073f*q;night=.77f+.14f*q;
        }else{
            key=norm(V(-.416,.295,-.845));fill=V(.072,.139,.351);
            returnLight={.131,.201,.365};sunColour={.058,.122,.302};
            night=1;beam=.478f;
        }
        if(n!=car){
            int size=min(3412,max(1270,int(s.width*1.56f)));
            V centre=n==landing?V(0,1.4,4.75):n==midnight?a.cam.look:rose;
            sundial.record(s,centre,key,size,n==landing?12.86f:n==midnight?1.86f:2.834f,false);
        }
        if(a.light>.025f&&n!=landing&&f<137.8f&&f>96)beam=.198f;
        if(a.light>.01f&&n!=landing)
            projector.record(s,a.signal,a.signalAxis,min(1596,max(498,int(.735f*s.width))),1.49f,true);
    }
    // A fluted reflector. Three intensity rings belong to the real
    // Fresnel cuts. Coordinates are lamp-space, never camera-space.
    float pool(const Stage&a,V p,V n)const{
        V d=p-a.signal;float z=dot(d,a.signalAxis);
        if(z<=.085f||z>1.68f||a.light<.01f)return 0.f;
        float ds=dot(d,d),r2=max(0.f,ds/(z*z)-1);
        if(r2>.518f)return 0;
        float k=step(.514f,.061f,r2);
        float core=.41f+.494f*step(.193f,.008f,r2);
        float rings=.14f*step(.019f,.0005f,abs(r2-.118f))+.092f*step(.043f,.0005f,abs(r2-.238f));
        float vis=projector.visibility(p,dot(d,n)/sqrtf(ds));
        return a.light*beam*k*(core+rings)*(.089f+.911f*vis)*step(1.66f,.842f,z)/(.147f+ds);
    }
};
}
