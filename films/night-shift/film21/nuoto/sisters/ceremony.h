#pragma once
#include "../puppet.h"

// Both sides of the embrace use the same marks. All points, including
// the girls' eyes and the soles of the feet, are in WORLD metres.
// Index 0 is the red sister with Papa, index 1 the gold sister with Milo.
// The receivers face +Z. A girl's right hand is on world +X.
namespace ceremony {
using stage::V;
using stage::X;using stage::Y;using stage::Z;
using stage::mix;
inline float sat(float t){return std::clamp(t,0.f,1.f);}
inline float ease(float a,float b,float t){
    float q=sat((t-a)/(b-a));return q*q*(3-2*q);
}
inline float hold(float a,float b,float c,float d,float t){
    return ease(a,b,t)*ease(d,c,t);
}
inline float bell(float t,float centre,float width){
    float u=(t-centre)/width;return expf(-u*u);
}
inline float arc(float a,float b,float t){
    return sinf(3.141592654f*sat((t-a)/(b-a)));
}
inline float passage(float t,float a,float b,float from,float to,float enter,float leave){
    float s=sat((t-a)/(b-a));
    return from+(to-from)*s*s*(3-2*s)+(b-a)*s*(1-s)*((1-s)*enter-s*leave);
}
struct Chart {
    int girl;
    float t,kiss,u;                 // film time, kiss time, time from kiss
    float kneel,bow,press,inhale,hug,look;
    float farWing,nearWing,wrap,reach,squeeze,rebound;
    V base;                         // under the sister, on the paving
    V floor,centre;                 // final and travelling receiver, deck
    V foot[2];float load[2];        // Milo, anatomical left then right
    V shoulder,capCentre,crown;     // receiver, crown is the KISS mark
    float headPitch;                // Milo's nod in radians, up positive
    V girlShoulder,girlWaist,girlEyes,girlBack;
    V eyes;                         // receiver's gaze reference for sister
};
inline Chart chart(float t,int girl){
    Chart h{};h.girl=girl;h.t=t;
    const bool dad=girl==0;
    h.kiss=dad?110.125f:109.75f;
    float u=h.u=t-h.kiss;
    const V base=h.base={dad?10.8f:9.2f,.16f,8.60f};
    h.floor=base-Z*(dad?.57f:.32f);
    h.kneel=dad?ease(107.62f,108.76f,t):0;
    h.bow=hold(-.78f,-.055f,.1667f,.906f,u);
    h.press=hold(-.242f,-.025f,.115f,.38f,u);
    h.inhale=dad?hold(111.92f,112.63f,113.25f,113.66f,t):0;
    h.reach=dad?hold(111.63f,112.75f,113.25f,113.5417f,t):0;
    h.rebound=dad?bell(t,113.487f,.126f):0;
    h.hug=dad?ease(113.43f,114.145f,t):
                  hold(108.28f,109.33f,110.19f,111.21f,t)+.82f*ease(115.33f,116.04f,t);
    h.squeeze=dad?hold(113.79f,114.138f,114.52f,115.18f,t):
                  hold(109.27f,109.741f,109.976f,110.49f,t)+hold(115.51f,116.05f,116.28f,116.91f,t);
    h.look=dad?hold(114.57f,115.085f,115.686f,116.5f,t):hold(110.84f,111.34f,115.28f,115.89f,t);
    float sweep=t-(dad?.068f:0);
    h.farWing=ease(108.472f,109.095f,sweep);
    h.nearWing=ease(108.558f,109.27f,sweep);
    h.wrap=.5f*(h.farWing+h.nearWing);
    if(!dad){
        // Two damp paces and the short gather of the trailing foot.
        // The centre flows through the planted insteps without a stop.
        float a=arc(106.62f,107.235f,t),b=arc(107.235f,107.898f,t),c=arc(107.898f,108.42f,t);
        float along=t<107.235f?passage(t,106.62f,107.235f,-.625f,-.391f,0,.467f):
                    t<107.898f?passage(t,107.235f,107.898f,-.391f,-.091f,.467f,.311f):
                    passage(t,107.898f,108.42f,-.091f,0,.311f,0);
        float sway=.017f*(-a+b-.67f*c);
        h.centre=h.floor+V{sway,0,along};
        h.foot[0]=h.floor+V{.069f+.007f*(a+c),.051f*a+.036f*c,
                 -.651f+.436f*ease(106.62f,107.235f,t)+.225f*ease(107.898f,108.42f,t)};
        h.foot[1]=h.floor+V{-.068f-.008f*b,.055f*b,-.603f+.594f*ease(107.235f,107.898f,t)};
        h.load[0]=1-a-c;h.load[1]=1-b;
        float nest=h.hug,breathe=.0024f*sinf(4.04f*t-.3f);
        h.shoulder=h.centre+V{.32f*sway+.006f*nest+.005f*h.look,
                    .995f-.015f*nest-.005f*h.squeeze+breathe-.012f*(a+b+.62f*c),
                    .006f*(a+b+c)+.011f*nest-.031f*h.look};
        h.headPitch=.148f-.255f*nest+.093f*h.look-.065f*h.press;
        float sp=sinf(h.headPitch),cp=cosf(h.headPitch);
        h.capCentre=h.shoulder+V{.005f*nest+.024f*h.look,
                         .193f+.022f*sp-.063f*(1-cp),.022f-.063f*sp};
        // The kiss is slightly down the wet front slope of the cap.
        // This leaves room for a real chin and for both sets of toes.
        h.crown=h.capCentre+V{-.002f,.08834f*cp+.047f*sp,.047f*cp-.08834f*sp};
        h.eyes=h.capCentre+V{.029f*h.look,-.012f*cp+.076f*sp,.076f*cp+.012f*sp};
    }else{
        float k=h.kneel,p=h.bow;
        h.centre=h.floor-Z*(.633f*(1-ease(106.62f,108.13f,t)));
        h.shoulder=h.centre+V{-.012f*h.hug,1.498f-.423f*k-.030f*p+.016f*h.inhale-.013f*h.hug,
                              .012f+.073f*k+.032f*p+.032f*h.hug};
        h.crown=h.centre+V{-.016f*h.hug,1.87f-.44f*k-.12f*p+.012f*h.inhale-.025f*h.hug,
                           .036f+.072f*k+.180f*p+.051f*h.hug};
        h.eyes=h.crown+V{-.031f*h.look,-.118f-.036f*p,.093f-.098f*p};
        h.capCentre=h.crown-Y*.131f;
    }
    float settle=ease(107.95f,108.92f,t);
    float lean=dad?.018f+.088f*h.wrap+.040f*h.bow+.034f*h.reach+.115f*h.hug:
                   .009f+.029f*h.wrap+.038f*h.bow+.015f*h.hug;
    float dip=dad?.022f*h.wrap+.011f*h.bow+.007f*h.reach+.081f*h.hug:
                  .013f*h.wrap+.008f*h.bow+.008f*h.hug;
    float x=dad?.006f-.006f*settle+.111f*h.hug:.004f*settle-.008f*h.hug+.014f*h.bow;
    h.girlShoulder=base+V{x,(dad?1.272f:1.188f)-dip+.0025f*sinf(3.54f*t+girl),-lean};
    h.girlWaist=base+V{.34f*x,(dad?.944f:.883f)-.61f*dip,-.31f*lean};
    h.girlBack=mix(h.girlShoulder,h.girlWaist,.34f)+V{0,dad?-.01052f:-.00788f,dad?.099f:.092f};
    h.girlEyes=h.girlShoulder+V{.016f*h.look,(dad?.183f:.169f)-.068f*h.bow,
                                  -.103f-.046f*h.bow-.021f*h.hug};
    return h;
}
} // namespace ceremony
