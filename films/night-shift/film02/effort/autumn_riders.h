#pragma once
#include "autumn_leaf.h"
#include "polisher_motion.h"
namespace october {
namespace hitchhikers {
struct Rider{
    // Attachment coordinates are right, height and forward on the machine.
    V local,drift;
    float catchAt,shakeOff,duration,radius,yaw,pitch,roll,curl;
    int colour,species;
    bool brush;
};
constexpr Rider riders[]={
    {{-.196,.360,.037},{-.655,.016,3.174},50.72,57.607,.754,.103,-.285,-.133,.552,-.528,0xedab19,0,false},
    {{.127,.355,.134},{.599,.008,3.024},51.08,57.763,.818,.093,.293,-.517,-.241,-.312,0xd67a0d,2,false},
    {{.131,.363,-.191},{.723,.011,3.693},51.74,59.577,.884,.104,-.551,.451,.084,-.47,0xf29817,0,false},
    {{-.138,.332,-.353},{-.743,.018,3.968},50.43,59.431,.882,.085,.28,1.165,.243,-.316,0xefa51f,0,false},
    {{-.211,.093,-.318},{-.337,.008,3.911},50.024,57.87,.475,.071,.903,1.13,.217,.225,0xb45613,1,false},
    {{-.152,.051,.354},{-.414,.011,2.812},51.34,57.623,.433,.084,-.284,-.868,.238,-.337,0xe59a0d,0,true},
    {{-.077,.046,.354},{-.306,.009,2.969},51.862,57.738,.405,.068,-1.158,-.317,.663,.221,0xb7400f,2,true},
    {{.062,.049,.344},{.036,.006,2.862},51.959,57.573,.489,.075,.531,-.639,-.248,.152,0xd5a528,0,true},
    {{.202,.059,.355},{.418,.013,2.892},51.062,59.285,.515,.073,.621,-.945,-.162,-.273,0xcc6717,0,true},
    {{.156,.054,.363},{.298,.009,2.956},51.686,57.785,.317,.064,.546,-.669,-.263,-.099,0xd74407,3,true},
    {{.204,.21,-.281},{.379,.012,3.999},51.41,57.836,.658,.092,-.31,1.421,-.115,.139,0xe89b11,0,false}
};
inline V anchor(const Rider&a,float t){
    auto m=automatic64::pose(t);
    if(a.brush)m.heave=m.roll=m.pitch=0;
    auto p=automatic64::mount(m,a.local.x,a.local.y,a.local.z);
    return V(p.x,p.y,p.z);
}
inline V where(const Rider&a,float t,int id){
    float start=a.catchAt-1.197f-.118f*(id%3);
    float flank=sign(a.local.x);
    if(t<a.catchAt){
        V home=anchor(a,a.catchAt);
        V approach=a.brush?V(.196*flank,.192,-.496):a.local.z<-.25f?V(.249*flank,.458,.036):V(.279*flank,.394,-.22);
        return spline(t,{{start-.816f,{1.715*flank,1.147,-2.925}},
            {start,{-.577*flank,.384+.394*(id%4),0}},
            {start+.443f,{.672*flank,.813+.503*std::sin(float(id)),home.z*.513}},
            {a.catchAt-.267f,home+approach},{a.catchAt,home}});
    }
    if(t<=a.shakeOff){
        V p=anchor(a,t);
        float u=(t-a.catchAt)*9.381f;
        p.y+=.021f*std::sin(pi*sat(u));
        if(a.brush)p.z-=.026f*window(t,57.561f,57.659f,57.997f,58.152f);
        return p;
    }
    float d=a.duration,start2=a.shakeOff;
    V home=anchor(a,start2),end=a.drift,crest=mix(home,end,.398f);
    if(a.brush)home.z-=.026f*window(start2,57.561f,57.659f,57.997f,58.152f);
    crest.y=home.y+(a.brush?.029f:.044f);
    V mid=mix(home,end,.807f);mid.y=.49f*home.y+.016f;
    return spline(t,{{start2,home},{start2+d*.258f,crest},{start2+d*.596f,mid},
      {start2+d*.792f,end+V(-.039f*flank,0,.033f)},{start2+d*.872f,end+V(-.021f*flank,.031f,.014f)},
      {start2+d,end}});
}
inline void shed(Scene&s,float t){
    if(t<47.8f||s.shot=="passenger")return;
    int id=0;
    for(const Rider&a:riders){
        id++;
        if(t<a.catchAt-2.25f)continue;
        V p=where(a,t,id);
        float age=t-a.catchAt,release=t-a.shakeOff,u=sat(release/a.duration);
        float flying=1-ease(age,-.24f,0),fall=std::sin(u*pi),loose=ease(u,.42f,.97f);
        float fan=window(t,57.493f,57.644f,57.751f,58.071f);
        float rattle=.093f*std::sin(48.36f*t+id)*fan*(1-ease(u,0,.3f));
        auto m=automatic64::pose(std::min(t,a.shakeOff));
        float yaw=a.yaw+float(m.yaw)+flying*(age*2.69f+.243f*std::sin(age*8.75f))
                    +sign(a.local.x)*ease(u)*(a.brush?1.234f:2.847f)+rattle;
        float pitch=lerp(a.pitch,.041f*std::sin(4.75f*id),loose)+flying*.914f*std::sin(age*7.854f)
                    +rattle+.45f*fall*std::sin(7.04f*u+id);
        float roll=lerp(a.roll,.079f*std::cos(2.149f*id),loose)+tau*(ease(age,-1.02f,-.106f)-1)
                     +flying*.681f*std::cos(7.816f*age)+.32f*fall*std::sin(4.469f*id+u*10.641f)
                     +rattle;
        if(!a.brush&&a.local.y>.16f)roll+=tau*ease(u,.051f,.781f)*sign(a.local.x);
        float flex=lerp(a.curl,.229f,loose)+.248f*(flying+fall)*std::sin(age*10.417f+id);
        if(t>60.34f && u>.99f)storm::jet(p,yaw,pitch,roll,flex,t,4716+id);
        int detail=(t>55.97f&&t<61.82f&&id<5)?2:1;
        auto mark=s.faces.size();
        Blade(s,p,a.radius,yaw,pitch,roll,flex,a.colour,id*731+337,detail,a.species).draw(p.y<.2f);
        shutter(s,mark,velocity(t,[&](float u){return where(a,u,id);}));
    }
}
} // hitchhikers
} // october
