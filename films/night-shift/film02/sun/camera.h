#pragma once
#include "workshop.h"
namespace solaire {
float startTime(const string& name){
    if(name=="glint")return 75.f;
    if(name=="purpose")return 79.f;
    if(name=="start")return 82.f;
    if(name=="overtime")return 85.f;
    return -1;
}
inline Stage blocking(const string& shot,float t){
    using namespace lamplight;
    Stage a{};a.t=t;float f=beat(t);
    a.shot=part(f);
    auto g=motion(t);const auto& p=g.p;
    a.machine=g.base();a.yaw=p.yaw;a.light=p.light;
    a.signal=g.glass();a.signalAxis=g.optic(.096f);
    a.door=0;a.lift=progress(f-96,46,69);
    Camera& c=a.cam;
    if(shot=="glint"){
        float d=progress(f,52,78),q=step(5,41,f);
        c.eye=mix(V(1.001,.828,9.095),V(.726,.903,9.229),d);
        c.look=mix(V(.174,.165,9.630),V(.285,.016,9.432),d);
        c.field=76.8f-1.34f*q-30.66f*d;c.expose=1.176f;
        V focus=mix(a.signal,stamp+Y*.01f,step(6,33,f));
        c.focus=dot(focus-c.eye,norm(c.look-c.eye));c.blur=.0054f+.0021f*d;
    }else if(shot=="purpose"){
        float b=f-96;
        if(a.shot==car){
            float d=step(0,34,b);
            c.eye={.621-.086*d,.486-.041*d,9.272+.077*d};
            c.look={.075,.412+.0275*d,9.809};c.field=44.75f;
            c.focus=dot(a.signal-c.eye,norm(c.look-c.eye));c.blur=.0104f;c.expose=1.118f;
        }else{
            float q=step(61,73,b);
            c.eye={.009,.763+.048*q,11.004-.057*q};
            c.look={.015,.315,8.905-.25*q};c.field=64.15f;
            c.focus=lerp(1.392f,5.41f,step(50,69,b));c.blur=.0046f;c.expose=1.175f;
        }
    }else if(a.shot==trial){
        float d=step(0,71,f-168);
        c.look=rose+V(-.222+.082*d,.019,.008);
        c.eye=c.look+V(.012,1.185-.105*d,.307-.206*d);
        c.field=61.33f;c.blur=.0025f;c.expose=1.053f;
    }else if(a.shot==copper){
        float d=step(0,40,f-240);
        c.look=rose+V(.091-.085*d,.023,.001);
        c.eye=c.look+V(.0001,1.173+.205*d,.114-.113*d);
        c.field=60.03f;c.blur=.002f;c.expose=1.09f;
    }else if(a.shot==blueHour){
        float d=step(0,39,f-280);
        c.look=rose+V(.004+.093*d,.019,.012+.023*d);
        c.eye=c.look+V(.001,1.489+.166*d,.113+.105*d);
        c.field=60.03f;c.focus=length(c.look-c.eye);c.blur=.002f;c.expose=1.135f;
    }else{
        float d=step(0,38,f-320);
        V q=marks().maple.p;
        c.look=q+V(.012-.085*d,.021,.119-.116*d);
        c.eye=c.look+V(.157-.039*d,.449-.088*d,.452-.035*d);
        c.field=58.25f-3.57f*d;
        c.focus=dot(q-c.eye,norm(c.look-c.eye))-.037f*(1-d);
        c.blur=.00596f;c.expose=1.169f;
    }
    if(c.focus<=0)c.focus=length(c.look-c.eye);
    return a;
}
}
