#pragma once
#include "stage.h"
#include "surf_atmosphere.h"
namespace wash {
// Each surf section is parametrised along shore. The falling side of a running
// bore drains more slowly, in strands, leaving a moving tidemark in wet quartz.
struct Section {
    float edge,tip,run,history;
};
struct Tide {
    static constexpr int N=4097;
    array<Section,N> profile;
    float s=-1000.f,windfall=0,refuge=0,fallen=0,surge=0;
    float lo;
    inline Section row(float x)const{
        float u=clip(x*16+2048,0,4095.99f);
        int i=int(u);
        const auto &a=profile[i],&b=profile[i+1];float t=u-i;
        return {mix(a.edge,b.edge,t),mix(a.tip,b.tip,t),mix(a.run,b.run,t),mix(a.history,b.history,t)};
    }
    void build(float time){
        if(s==time)return;
        s=time;
        windfall=ss(12.38f,14.34f,s)*ss(17.23f,15.78f,s);
        refuge=ss(67.09f,68.61f,s)*ss(71.22f,69.48f,s);
        surge=windfall+refuge;
        fallen=ss(14.5f,16.92f,s)*ss(22.25f,17.4f,s)+ss(69.f,71.1f,s)*ss(76.2f,71.5f,s);
        lo=1000;
        for(int i=0;i<N;i++){
            float x=float(i-2048)/16.f;
            float nominal=9.02f+1.04f*sinf(.212f*x+1.42f*s)+.71f*sinf(.057f*x-.91f*s+.61f)+.64f*sinf(.42f*x-.92f*s);
            float shore=nominal,tip=14,run=0;
            float reach=3.37f+.42f*sinf(.267f*x)+1.44f*(fb(.127f*x,.543f,516)-.51f);
            float flood=gaussian((x-10.54f)*.058f),surgeHit=gaussian((x+15.61f)*.079f);
            float intrude=0;
            if(s<7.4f){
                float a=ss(0.f,3.14f,s)*ss(7.3f,3.245f,s);
                float w=ss(7.02f,3.61f,s);
                float mild=5.27f+.106f*(x+10)+.38f*sinf(.51f*(x+10));
                shore=mix(shore,mild-2.38f*a,w);
                if(s>3.12f)reach=min(reach,mild-2.38f);
            }
            if(s>12.03f&&s<20.16f){
                // Funnel of white water that drops the new triton.
                float local=s-.018f*(x-10.5f)-.18f*(.5f-noise(.186f*x,1.9f));
                float a=ss(12.89f,14.89f,local)*ss(19.97f,15.41f,local);
                float front=2.45f-9.6f*flood+.55f*sinf(.391f*x+2.03f);
                shore=mix(shore,front,a);
                tip=mix(24.f,1.65f,ss(12.18f,15.34f,local))+2.16f*(1-flood);
                run=7.19f*flood*ss(12.13f,14.01f,local)*ss(16.95f,15.69f,local);
                intrude=ss(12.3f,14.52f,local)*ss(18.2f,16.1f,local);
                float spit=gaussian((x-16.85f)*.187f)*ss(14.02f,15.06f,s)*ss(16.18f,15.25f,s);
                shore-=4.75f*spit;
                tip=mix(tip,-5.13f,spit);
                run+=.92f*spit;
            }
            if(s>=15.2f){
                float mark=2.45f-9.6f*flood+.55f*sinf(.391f*x+2.03f)-4.42f*gaussian((x-16.85f)*.187f);
                reach=min(reach,mark+3.41f*ss(20.f,58.f,s));
            }
            if(s>66.15f&&s<72.62f){
                float local=s+.019f*(x+15.61f)-.135f*(.5f-noise(.139f*x,3.7f));
                float a=ss(67.26f,69.43f,local)*ss(72.32f,69.67f,local);
                float front=3.32f-8.5f*surgeHit+.32f*sinf(.673f*(x+15.61f));
                shore=mix(shore,front,a);
                tip=mix(24.1f,1.71f,ss(66.18f,69.41f,local))+3.62f*(1-surgeHit);
                run=3.76f*surgeHit*ss(66.7f,68.72f,local)*ss(70.89f,69.12f,local);
                intrude=ss(66.8f,68.86f,local)*ss(71.63f,69.97f,local);
            }
            if(s>=69.2f){
                float mark=mix(3.17f,3.32f-8.5f*surgeHit+.32f*sinf(.673f*(x+15.61f)),ss(69.22f,71.41f,s));
                reach=min(reach,mark+1.34f*ss(72.f,88.f,s));
            }
            if(s>82.32f){
                float a=ss(82.61f,87.43f,s+.004f*x);
                float dx=x+13.72f;
                float curl=1.16f*gaussian(dx*.878f)-.59f*gaussian((abs(dx)-1.57f)*1.64f);
                float finalZ=-.62f+.072f*dx+.334f*sinf(.61f*dx)+.093f*cosf(1.7f*dx)+curl;
                shore=mix(shore,finalZ+.85f*ss(87.62f,89.6f,s),a);
            }
            // Capillary fingers, larger eddies and the corrugated head of the bore.
            shore+=(.59f+.72f*intrude)*(.64f*sinf(.527f*x+1.06f*s)+1.13f*(fb(x*.47f,s*.76f,810)-.5f));
            shore+=(.41f+.29f*intrude)*(noise(x*2.02f,s*1.03f,815)-.5f)+.13f*(noise(x*6.62f,s,91)-.5f);
            float bleed=.17f*(fb(x*.62f,.54f,513)-.5f);
            reach=min(reach,shore)+bleed;
            profile[i]={shore,tip,run,reach};
            lo=min(lo,shore);
        }
    }
};
inline Tide tide;
inline float wet(V p,float s){
    Section a=tide.row(p.x);
    float x=p.x,z=p.z;
    float w=.072f+.31f*ss(-6.41f,7.1f,z);
    float margin=z-a.history;
    if(abs(margin)<2.3f)margin+=.66f*(noise(2.47f*x,2.93f*z,16)-.5f);
    w+=.448f*ss(-2.19f,.79f,margin);
    w+=.26f*ss(-1.21f,.14f,z-a.edge);
    return sat(w);
}
struct Swell {float y,foam,travel=0;};
inline Swell elevation(float x,float z,const Section& a,float s){
    float d=z-a.edge;
    if(d<-.29f)return {-.15f,-1.f};
    // Shallow-water dispersion. Longer waves steepen over the outer reef.
    float toe=ss(-.065f,.423f,d);
    float swell=0,breaking=0;
    if(z>11.5f){
        float rz=sqrtf(z+4.f);
        float loose=noise(.98f*x/rz,.52f*rz+.32f*s,578);
        float deform=noise(x*.029f-z*.02f,z*.039f+.362f*s,474);
        float ph=2.42f*rz+1.92f*s+(.15f*x)/(.58f+.041f*rz)+1.67f*(deform-.5f)+.83f*(loose-.5f);
        float crest=sinf(ph),bend=cosf(ph);
        float side=sinf(3.76f*rz-.077f*x+2.5f*s+deform*1.66f);
        float breakUp=ss(.17f,.83f,.74f*loose+.26f*deform);
        float lobe=crest+.26f*(2*crest*crest-1)-.38f*crest*bend+.28f*side;
        float H=min(6.9f,.0093f*z)*ss(11.52f,25.f,z)*(.51f+.61f*breakUp);
        swell=H*lobe;
        breaking=ss(.62f,1.16f,crest+.24f*bend+.19f*side+.29f*(breakUp-.5f))*ss(12,31,z)*(.08f+.91f*ss(.17f,.79f,breakUp));
        swell+=H*(.09f+.22f*breaking)*(noise(.28f*x,.32f*z+1.3f*s,516)-.5f)*ss(331.f,93.f,z);
    }
    float rip=0,eddy=.5f;
    if(z<130.f){
        float u=noise(.356f*x,.427f*z+1.71f*s,74);
        eddy=noise(x*.89f+.27f*s,z*.65f+1.33f*s,771);
        float r0=sinf(.84f*z+.24f*x+6.21f*s+u*4.5f);
        float r1=sinf(2.25f*z-.67f*x+8.81f*s+eddy*2.93f);
        float r2=sinf(5.5f*z+3.73f*x+11.26f*s+u*2.54f);
        rip=(.56f+.53f*ss(2,12,d))*(.042f*r0+.019f*r1+.0082f*r2+.075f*(eddy-.5f))*(1-ss(72.f,128.f,z));
    }
    // A breaking bore overruns the thin sheet already on the sand.
    float active=0,travel=0;
    if(a.run>.001f&&z<49.f){
        float gap=(z-a.tip);
        float q=noise(.56f*x-.37f*s,z*.617f+1.76f*s,47);
        float width=gap<0?6.33f:10.25f;
        float head=gaussian(gap/width)*ss(-.06f,3.24f,d);
        float cross=noise(x*1.75f-.8f*s,z*1.5f+2.45f*s,319);
        float lobe=.939f+.25f*(eddy-.5f)+.32f*(q-.5f)+.12f*(cross-.5f);
        float aerated=a.run*head*lobe;
        breaking+=ss(.21f,1.86f,aerated)*(.49f+.39f*q)*ss(10.f,1.6f,gap);
        breaking+=ss(.14f,2.22f,aerated)*.25f*ss(7.1f,2.f,d);
        // Shoreward orbital motion concentrates the front of the crest.
        // The crest outruns the lower water and a dark hollow opens below.
        float forward=ss(.69f,3.13f,a.run)*ss(.04f,2.39f,d);
        float phase=gap+1.21f+.37f*sinf(.623f*x-2.15f*s)+.53f*(eddy-.5f);
        float cap=gaussian(phase/2.72f),throat=gaussian((phase+2.84f)/1.72f);
        float slow=noise(.345f*x-.062f*s,.26f*gap+.519f*s,394);
        float orbit=(.302f+.208f*slow)*a.run*forward*cap;
        travel=min(.77f*max(0.f,d),orbit);
        float low=.964f+.084f*(eddy-.5f)+.176f*(q-.5f)+.082f*(cross-.5f);
        float splash=ss(.31f,.96f,slow+.436f*(cross-.5f))*cap;
        active=a.run*head*(low+.092f*splash-.051f*throat);
        breaking*=1.f-.56f*forward*throat;
        breaking+=forward*(.24f*cap+.164f*splash);
    }
    float base=-.022f*max(0.f,min(z,a.edge)-4.f);
    float rim=.065f*ss(-.24f,.09f,d)+(.032f+.048f*eddy)*ss(1.51f,.14f,d)*toe;
    float y=mix(base+rim+toe*rip-.088f*(1-toe),-.067f+rip,ss(1.2f,13.2f,d));
    float rimF=ss(.65f+1.66f*eddy,.0f,d)*(.254f+.427f*eddy);
    float foam=max(breaking,rimF)+.24f*tide.fallen*ss(14.f,1.f,d);
    if(s>85.f&&abs(x+13.72f)<4.2f&&z<4.f){
        float r=sqrtf(sq(x+13.72f)+sq(z-.05f));
        float meniscus=gaussian((r-1.234f)*3.83f)*ss(-.03f,.35f,d)*ss(85.18f,86.97f,s);
        y+=.172f*meniscus;
        foam+=.36f*meniscus;
    }
    return {y+swell+active,foam,travel};
}
} // namespace wash
inline float surfWet(V p,float s){return wash::wet(p,s);}
