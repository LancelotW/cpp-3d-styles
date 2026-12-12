#pragma once
#include "mesh.h"
namespace animals::cow {
// Hexanchus griseus, body sections of the principal animal. The upper and
// lower ordinates differ, particularly over the upper jaw and tail stock.
struct Band{float x,rise,fall,width;};
constexpr Band part[]={
 {0.f,0.f,0.f,0.f},{.002f,.011f,.010f,.035f},{.012f,.026f,.024f,.076f},
 {.037f,.046f,.035f,.122f},{.086f,.066f,.055f,.165f},
 {.136f,.086f,.070f,.191f},{.202f,.115f,.086f,.213f},
 {.253f,.124f,.098f,.223f},{.326f,.142f,.114f,.236f},
 {.407f,.149f,.126f,.248f},{.516f,.165f,.141f,.263f},
 {.632f,.187f,.172f,.277f},{.766f,.225f,.193f,.286f},
 {.914f,.255f,.214f,.292f},{1.118f,.268f,.238f,.298f},
 {1.383f,.253f,.247f,.284f},{1.639f,.236f,.230f,.251f},
 {1.862f,.217f,.198f,.209f},{2.054f,.189f,.160f,.164f},
 {2.27f,.152f,.121f,.117f},{2.482f,.123f,.099f,.091f},
 {2.667f,.092f,.077f,.065f},{2.791f,.078f,.067f,.053f},
 {2.864f,.072f,.074f,.049f},{2.961f,.052f,.067f,.035f},
 {3.058f,.043f,.055f,.009f},{3.111f,.012f,.016f,.001f}
};
inline Band profile(float x){
    constexpr int n=sizeof(part)/sizeof(part[0]);
    int l=0,r=n-1;
    while(r-l>1){int s=(r+l)/2;if(x<part[s].x)r=s;else l=s;}
    const auto &a=part[max(0,l-1)],&b=part[l],&c=part[r],&d=part[min(n-1,r+1)];
    float span=c.x-b.x,u=sat((x-b.x)/span),v=1-u;
    float left=span*u*v*v/(c.x-a.x),right=span*u*u*v/(d.x-b.x);
    auto eval=[&](float Band::*f){return mix(b.*f,c.*f,u*u*(3-2*u))+(c.*f-a.*f)*left-(d.*f-b.*f)*right;};
    return {x,eval(&Band::rise),eval(&Band::fall),eval(&Band::width)};
}
enum Tag{HIDE=10,FIN=11,WEB=12,GILL=13,GEODE=14,IRIS=15,SEAM=16,BONE=17,SPECK=18,NOSE=19};
inline V visitor(float s){
    static constexpr dark::Mark k[]={
        {64,{6.8f,3.8f,1.33f}},{68,{3.78f,3.03f,.661f}},{70,{2.64f,2.65f,-.114f}},
        {73,{.453f,2.547f,-.628f}},{75,{-1.18f,2.423f,-.398f}},
        {77,{-2.75f,2.271f,-.061f}},{79,{-4.338f,2.496f,-.378f}},{82,{-6.9f,2.24f,-.37f}}};
    return dark::track(k,s)+Y*(.064f+.201f*ss(73.56f,75.92f,s));
}
inline V rostrum(float s,int who){return who?visitor(s):point(s);}
inline V course(float s,int who){
    if(!who)return aft(s);
    return un(visitor(s-.039f)-visitor(s+.039f));
}
inline float breath(float s,int who){
    return sat(.41f+.336f*sinf(2.19f*s+.95f*who+.36f*sinf(.817f*s))
        +.124f*cosf(3.721f*s-.71f*who)+.179f*ss(76.28f,77.96f,s));
}
struct Spine {
    static constexpr int steps=132;
    static constexpr float dx=4.15f/steps;
    Axes bone[steps+1];
    float s,scale,vent,gape,beat,drive;
    int who;
    V velocity;
    const cetus::Pose* hold=nullptr;
    Spine(float time,int animal,const cetus::Pose* contact=nullptr):s(time),scale(animal?.813f:1.f),who(animal),hold(contact){
        vent=breath(s,who);
        float lunge=who?0.f:ss(76.51f,78.113f,s)*ss(79.128f,78.473f,s);
        gape=.0062f+.0102f*vent+.067f*lunge;
        float extra=who?0.f:ss(72.7f,75.87f,s);
        beat=(2.901f+.223f*who)*s+.319f*sinf(.883f*s+who)+1.441f*extra+3.209f*who;
        drive=.91f+.096f*sinf(1.187f*s-.28f)+.203f*extra-.261f*lunge;
        velocity=(rostrum(s+.03125f,who)-rostrum(s-.03125f,who))*16;
        float roll=who?.089f*sinf(s*.719f+.13f):bank(s);
        Axes base=frame(rostrum(s,who),course(s,who),roll);bone[0]=base;
        V last=base.a;
        // Follow the curved track backwards by measured distance, then
        // pass a lateral wave along unit tangents. The length cannot pump.
        float lag=0.f;
        for(int i=1;i<=steps;i++){
            float x=i*dx,gain=ss(.34f,1.43f,x);
            if(x>.423f){
                float rate=len(rostrum(s-lag+.0625f,who)-rostrum(s-lag-.0625f,who))*8.f;
                lag+=scale*dx/clip(rate,.562f,1.26f);
            }
            V A=un(mix(base.a,course(s-lag,who),gain*.857f));
            float localRoll=roll;
            if(!who&&s>77.41f)localRoll=mix(roll,bank(s-.403f*x),ss(.32f,1.986f,x)*.838f);
            Axes local=frame(0,A,localRoll);
            float wave=beat-(.792f+1.796f*x-.038f*x*x);
            float bend=ss(.47f,2.941f,x);
            float alpha=(.045f*ss(.521f,1.449f,x)+.459f*bend+.036f*ss(2.504f,3.45f,x))*drive;
            float yaw=alpha*(sinf(wave)+.148f*sinf(2.f*wave+.785f));
            float rise=.025f*bend*cosf(.803f*wave+1.f)-.054f*gain*sinf(.89f*x+1.54f);
            A=un(A*cosf(yaw)+local.c*sinf(yaw)+local.b*rise);
            V p=bone[i-1].p+un(A+last)*(scale*dx);
            bone[i]=frame(p,A,localRoll+.095f*bend*sinf(wave+1.258f));last=A;
        }
    }
    Axes get(float x)const{
        float f=clip(x/dx,0.f,steps-.001f);
        int j=int(f);f-=j;
        const auto &a=bone[j],&b=bone[j+1];
        return {mix(a.p,b.p,f),mix(a.a,b.a,f),mix(a.b,b.b,f),mix(a.c,b.c,f)};
    }
    V put(V p)const{
        auto n=get(p.x);V q=n.at(0,p.y*scale,p.z*scale);
        // Compliance of the far cheek on the final turn. A few millimetres
        // of indentation are retained where the jaw takes pressure.
        if(hold&&s>=77.957f&&!who&&p.x<.46f&&p.z>.023f&&q.z>-.957f){
            float d=hold->distance(q);
            if(d<.004f)q.z-=ss(.005f,-.023f,d)*max(0.f,-d-.005f)*.876f;
        }
        return q;
    }
    Point bind(V p)const{return {put(p),p};}
};
}
