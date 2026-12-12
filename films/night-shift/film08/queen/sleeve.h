#pragma once
#include "actor.h"
namespace loge {
// The long section of the original glove. Its first row shares all 25
// vertices with the short glove, including the out-of-plane displacement
// in the wrinkles behind the pearl catch. Distribute the wrist turn along
// the warp, retaining the radial ordering of the fingers' gussets.
struct Sleeve {
    const Wrist& w;
    V end,warp,upper,b,h1,h2;
    float bend;
    Sleeve(const Wrist& wrist,V elbow,V fromShoulder):w(wrist),end(elbow),
        warp(unit(w.axis)),upper(fromShoulder),b(unit(elbow-w.centre)){
        float length=len(end-w.centre);
        bend=clamp(.5f+.5f*dot(upper,b));
        float reach=.26f+.042f*step(.98f,.59f,dot(warp,b));
        h1=w.centre+warp*min(.069f,length*reach);
        h2=end-b*(length*.386f);
    }
    V axis(float t)const{return bez(w.centre,h1,h2,end,t);}
    V direction(float t)const{
        float v=1-t;
        return unit((h1-w.centre)*(v*v)+(h2-h1)*(2*t*v)+(end-h2)*(t*t));
    }
    V operator()(float u,float t)const{
        int i=min(24,int(25.f*u));
        V offset=mix(w.hem[i],w.hem[i+1],u*25.f-i)-w.centre;
        if(t<=.000001f)return w.centre+offset;
        V d=direction(t);
        float axial=dot(offset,warp);
        V flat=offset-warp*axial;
        V tangent=flat-(warp+d)*(dot(flat,d)/(1.f+dot(warp,d)+.000001f));
        V radial=unit(tangent);
        float angle=u*tau,along=dot(radial,unit(-upper+b));
        float drape=.0402f+.0031f*g(t,.66f,.211f);
        float crease=.00223f*sinf(23.1f*t+4.f*angle)*g(t,.21f,.24f);
        crease+=bend*.00337f*sinf(47*t+4*angle)*g(t,.865f,.121f)*step(-.33f,.68f,along);
        float width=lerp(len(flat),drape+crease,step(.002f,.62f,t));
        return axis(t)+radial*width+d*(axial*step(.41f,.0f,t));
    }
};
}
