#pragma once
#include "autumn_tree.h"
namespace october {
namespace garden {
inline int dryPigment(Rng&r){
    constexpr int palette[]={0xe6981c,0xc17117,0xe4ac31,0x9d4422,0x793920,0x955022,
       0xbe6024,0xab7117,0xb2a535,0x98642c,0xc77e22,0xe8921c,0xc29837,0x774329,0x894818};
    return tint(palette[r.i(15)],r.f(.816f,1.134f));
}
inline float roadY(float z){return z<-1.637f&&z>-4.411f?-.1221f:z> -1.444f?-.0012f:-.0051f;}
inline void litter(Scene&s,float t){
    Rng r(8543);
    for(int i=0;i<2906;i++){
        // Small windrows along the two kerbs, thinner areas of scatter.
        float x=r.f(-11.59f,11.59f),z=r.f(-6.53f,-.371f);
        if(i%3!=0){
            float u=r.f();
            if(i&1)z=-4.398f+.821f*u*u*u;else z=-1.642f-.627f*u*u;
        }
        float yaw=r.f(0,tau),rad=r.f(.034f,.103f);
        if(i%13==0){
            float beat=.581f*t-.397f*z+.77f*x+2.47f*r.f();
            float dist=.121f*(std::floor(beat)+ease(frac(beat),.531f,1.f));
            x+=dist+.17f*ease(t,46,47.64)+.53f*ease(t,48.72,50.36);
            yaw+=dist*4.81f;
        }
        float width=r.f(.421f,.835f),fold=r.f(-.121f,.181f);
        V u=side(yaw)*(width*rad),f=horiz(yaw)*rad,p(x,roadY(z)+r.f(.0012f,.008f),z);
        V q=p+Y*r.f(.002f,.014f),top=p+f*1.143f+Y*(.31f*rad),
          a=p-u+Y*((.148f+fold)*rad),b=p+u+Y*((.148f-fold)*rad),tail=p-f*.779f;
        int pigment=dryPigment(r);
        Mat m(pigment,.714f,0,0,FOLIAGE);
        s.tri(a,top,q,m);s.tri(q,top,b,m);s.tri(tail,a,q,m);s.tri(tail,q,b,m);
        if(i%3==0)s.tri(tail-u*.094f,tail+u*.094f,p-f*1.331f,Mat(tint(pigment,.672f),.76f));
    }
}
inline void drifting(Scene&s,float t){
    Rng r(8427);
    float surge=window(t,18.95,20.977,24.68,28.956)+window(t,32.7,36.2,40.345,42.92)
               +window(t,40.51,45.836,51.35,54.286);
    // Integrate a smooth ramp instead of changing frame-local velocity. The
    // regular source and the fast gale share the same continuous wind field.
    auto integral=[&](float a,float b){
        float u=unit(t,a,b);return (b-a)*u*u*u*(1-.5f*u)+std::max(.0f,t-b);};
    float adv=t+.57f*(integral(19.53,21.03)-integral(23.82,26.36))
             +.42f*(integral(32.19,35.04)-integral(40.09,42.16))
             +1.31f*(integral(42.263,46.13)-integral(51,54.343));
    for(int i=0;i<117;i++){
        float u=frac(r.f()+adv*r.f(.074f,.149f)),w=t*r.f(2.74f,4.618f)+r.f(0,tau);
        float x=-13.13f+u*25.598f+.151f*std::sin(1.343f*w);
        float z=r.f(-6.394f,-1.02f)+.532f*std::sin(.6f*w+.331f*x);
        float y0=r.f(1.17f,3.86f),fly=r.f(),y=.023f+.115f*sq(std::sin(w));
        if(fly>.44f)y+=y0*(.25f+.62f*sq(std::cos(pi*(u-.387f))))*(.84f+.16f*std::sin(1.322f*w));
        if(i>34)y*=ease(surge,.21f+r.f()*.328f,1.01f);
        float size=r.f(.048f,.112f),pitch=.43f+.772f*std::cos(w*1.467f),roll=w*1.731f;
        int c=dryPigment(r),kind=r.f()<.42f?0:r.i(3)+1;
        if(i>34&&surge<.06f)continue;
        if(i>34){size*=ease(surge,.061f,.689f);if(size<.003f)continue;}
        Blade(s,{x,y+roadY(z),z},size,w*.678f,pitch,roll,.26f,c,i*41+142,0,kind,roadY(z)).draw(false);
    }
}
} // garden
inline void park(Scene&s,float t){
    if(s.shot=="passenger")return;
    garden::distant(s);garden::avenue(s);garden::planting(s,t);
    garden::litter(s,t);garden::drifting(s,t);
}
} // october
