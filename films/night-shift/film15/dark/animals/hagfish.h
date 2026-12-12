#pragma once
#include "hag-fish.h"
namespace animals::sleeve {
inline void skinLight(const Hit&hit,Mat&m,V&n){
    int id=m.tag-MANTLE;
    float u=hit.uv.x,c=hit.uv.y,k=hit.uv.z;
    float aa=hit.pixel,side=k>0?1.f:-1.f;
    float stage=u*37.8f-2.72f*c;
    float patch=fb(u*19.94f+1.62f*k,2.13f*c+1.133f*k,762+id);
    float fine=noise(stage*2.61f+patch*1.781f,8.f*c+1.23f*k,821+id);
    float dust=noise(u*382.f+9.411f*k,34.49f*c-.783f*fine,988+id);
    float pigment=patch+.264f*(fine-.5f)+.092f*(dust-.5f);
    float piebald=ss(.654f,.818f,pigment)*(.379f+.447f*h(id,882));
    V pale=mix(rgb(163,138,124),rgb(133,113,110),h(id,818));
    V skin=mix(m.base,V(luma(m.base)),.243f)*V(.786f,.751f,.764f);
    skin*=.421f+.743f*patch+.361f*fine;
    skin*=.797f+.342f*dust;
    // A faint smoky dorsal cap gives way to a paler, more translucent belly.
    skin*=1.f-.218f*ss(.29f,.97f,c);
    float ventral=ss(-.153f,-.914f,c+.237f*(fine-.5f)+.47f*(patch-.5f));
    skin=mix(skin,pale,.147f*ventral);
    skin=mix(skin,pale,piebald);
    skin=mix(skin,rgb(141,103,95),.302f*ss(.069f,.0f,u));
    float vein=gaussian((c+.195f+.06f*sinf(28.63f*u+id)+.06f*(fine-.5f))*47.89f);
    skin*=1.f-.181f*vein*ss(.31f,.053f,u);
    float muscle=sinf((u+.014f*c+.0025f*c*c)*TAU*84.f+.401f*fine);
    skin*=1.f+.031f*muscle*ss(.0021f,.00045f,aa);
    float shell=ss(.762f,.973f,dust)*ss(.572f,.851f,fine)*ss(.002f,.00068f,aa);
    skin=mix(skin,rgb(156,149,126),shell*.546f);
    float relief=0;
    if(u<.105f){
        // The vestigial eye is covered over. What shows is a small cloudy
        // island of pale skin, with a trace of the vessels underneath.
        float eyeX=.054f+.004f*h(id,681);
        float a=(u-eyeX)*89.f,b=(c-.086f)*3.86f;
        float eye=ss(1.74f,.172f,sqrtf(a*a+b*b)+.471f*(fine-.5f)+.196f*dust);
        float capillary=gaussian((b-a*.31f+.178f*sinf(7.f*a+id))*14.7f)*ss(.002f,.00027f,aa);
        V shade=mix(rgb(173,145,132),rgb(131,76,73),capillary*.719f);
        skin=mix(skin,shade,eye*(.556f+.371f*patch));
    }
    if(u>.127f&&u<.345f&&abs(c)<.6f){
        // Eleven separate branchial openings on each side. The rearmost
        // aperture is often appreciably larger than its neighbours.
        float f=(u-.1637f)*69.61f;int ix=std::clamp(int(roundf(f)),0,10);
        float jitter=h(id,ix,int(side))-.5f;
        float delta=(f-ix)*.00716f-.00032f*jitter;
        float up=(c+.181f+.031f*jitter-.014f*sinf(3.71f*ix+id))*.0164f;
        float d=sqrtf(sq(delta*.939f)+up*up);
        float rad=ix==10?.00175f:.00117f+.00018f*jitter;
        float holes=ss(rad+aa*.74f,max(0.f,rad*.286f-aa*.28f),d);
        float rim=ss(rad+.00094f+aa,rad,d)*ss(rad*.39f,rad*.931f,d);
        skin*=1.f-.784f*holes;
        skin=mix(skin,pale,.262f*rim);
        relief+=rim*(up<0?-1.f:1.f)*.171f;
    }
    if(u>.064f&&u<.954f&&c<-.24f){
        float a=(u-.066f)*89.1f,ix=floorf(a+.5f);
        float jitter=h(id+81,int(ix),int(side))-.5f;
        float x=(a-ix)*.00558f-.000341f*jitter;
        float y=(c+.429f-.016f*jitter+.019f*sinf(42.f*u+id))*.016f;
        float d=sqrtf(sq(x)+sq(y));
        float mark=ss(.00089f+aa*.394f,.000057f,d)*ss(.00189f,.00039f,aa);
        skin*=1.f-.465f*mark;
        skin=mix(skin,pale,.14f*ss(.000512f+aa,.00023f,abs(d-.000771f))*ss(.002f,.00048f,aa));
    }
    float membrane=ss(.784f,.949f,u)*ss(.918f,.994f,abs(c));
    float rays=noise(u*244.f+4.08f*abs(k),2.78f*k,327)-.5f;
    float edge=ss(.969f,.998f,abs(c))*ss(.786f,.911f,u);
    skin=mix(skin,pale,.219f*membrane+.318f*edge);
    skin*=1.f+.719f*membrane*rays;
    m.base=skin;
    m.rough=.347f+.073f*(fine-.51f)+.166f*(patch-.481f)+.063f*piebald;
    m.sheen=.642f+.193f*(patch-.5f)+.148f*(dust-.442f);
    m.trans=.048f+.211f*membrane;
    float speckle=attenuation(1250.f,aa)*(noise(u*616.f+3.742f*k,42.871f*c+8.74f*k,id+873)-.5f);
    n=stipple(n,(fine-.5f)*.092f+(dust-.5f)*.087f+speckle*.091f+relief+.04f*muscle,
        (patch-.5f)*.084f+(dust-.5f)*.095f+speckle*.079f);
}
inline void shade(const Hit&hit,Mat&m,V&n){
    if(m.tag>=MANTLE&&m.tag<CAUDAL){skinLight(hit,m,n);return;}
    if(m.tag==TENDRIL){
        m.base=mix(m.base,rgb(191,168,151),.336f*ss(.157f,.922f,hit.uv.x));
    }
}
inline void build(Scene&s){
    float t=s.s-dark::starts[dark::PULSE];
    auto cast=school(t);
    const Basin&g=basin();
    for(auto&e:cast)animal(s,&g,e);
    s.velocity=0;
    struct Event{float t;int id,node;float radius,strength;};
    constexpr Event events[]={
        {.311f,13,2,.0071f,.022f},{.998f,13,1,.008f,.05f},
        {1.571f,14,7,.006f,.026f},{2.171f,7,25,.0064f,.031f},
        {2.983f,9,35,.008f,.038f},{3.631f,13,1,.009f,.071f},
        {4.224f,10,36,.0061f,.021f},{5.38f,8,33,.0058f,.026f},
        {6.491f,15,5,.0094f,.083f},{7.176f,15,16,.008f,.043f}};
    for(auto&event:events){
        float age=t-event.t;if(age<0||age>3.241f)continue;
        Eel a=school(event.t)[event.id];
        int k=event.node;float gap=100;
        for(int i=max(0,k-8);i<=min(nodes,k+8);i++){
            float d=a.p[i].y-a.r[i]-g.bed(a.p[i]);
            if(d<gap){gap=d;k=i;}
        }
        if(gap>.006f)continue;
        V p=g.world(a.p[k]);p.y=dark::bed(p.x,p.z)+.0015f;
        s.puff(p,Y*.029f+a.drift[k]*.137f,age,event.radius,event.strength,key(k,event.id,217));
    }
}
}
