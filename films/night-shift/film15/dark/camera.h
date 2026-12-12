#pragma once
#include "choreography.h"
#include "reef/anchors.h"
#include "animals/align.h"
#include "animals/glimpse.h"
namespace dark {
inline float rolloff(float t,float a){return mix(t,sm(t),a);}
inline V bez(V a,V b,V c,V d,float u){
    float v=1-u;return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);
}
struct Carriage {
    Camera c;
    float shutter=.0185f,exposure=1;
    float lit=1; // scale for articulated lamp positions
};
inline Carriage dive(int shot,int w,int h,float t){
    float s=starts[shot]+t*(lengths[shot]-1)/24.f;
    auto p=whale(s);float x=rolloff(t,.43f);
    V eye,look;float roll=0,lens=.72f,iris=.006f,focus=0,drift=1,lit=1,exposure=1,shutter=.018f;
    if(shot==TOUCH){
        float fall=ss(50.4f,55.1f,s),settle=ss(54.f,58.5f,s),lag=ss(56.22f,60.95f,s);
        eye=bez({-8.2f,1.49f,-9.85f},{-6.43f,1.31f,-9.15f},{-4.11f,.98f,-7.21f},{-3.24f,.694f,-6.87f},t);
        look=mix(V(-1.92f,2.33f,-.44f),V(-1.722f,1.258f,-.33f),fall);
        look+=V(.953f,-.477f,-.91f)*settle+V(.46f,-.11f,-.48f)*lag;
        lens=.648f-.083f*x;roll=.061f-.095f*x;
        focus=len(eye-mix(p.spine(-2.8f),p.fin(-1,.64f),.37f*settle));
        iris=.0131f;drift=1.12f;lit=8.18f-1.076f*settle-.287f*lag;
    }else if(shot==SCENT){
        eye=bez({.22f,.94f,-3.63f},{.40f,.99f,-3.28f},{.84f,1.13f,-3.24f},{1.37f,1.235f,-3.02f},x);
        V n=snout(s),a=swimDir(s);
        V onHead=n-a*.25f+Y*.064f;
        look=onHead+V(.88f,-.037f,.0f)*(1-ss(.12f,.81f,t));
        look+=V(-.06f,.022f,-.06f)*ss(.71f,1.f,t);
        lens=1.317f-.167f*x;roll=-.092f+.14f*x;drift=.42f;
        float nearEye=min(dot(animals::eye(s,1)-eye,un(look-eye)),dot(animals::eye(s,-1)-eye,un(look-eye)));
        focus=mix(len(onHead-eye),nearEye,.941f*ss(.67f,.976f,t));iris=.0099f;lit=mix(4.f,1.34f,ss(.55f,1.034f,t));
    }else if(shot==MOUTH){
        static constexpr Mark run[]={
            {70,{-2.35f,1.62f,-4.42f}},{72,{-2.58f,1.56f,-3.882f}},
            {74,{-2.823f,1.438f,-3.326f}},{75.22f,{-3.03f,1.507f,-3.267f}},
            {75.81f,{-3.26f,1.671f,-3.386f}},{76.66f,{-4.29f,2.039f,-3.741f}},
            {77.81f,{-5.963f,1.663f,-3.628f}},{79,{-6.556f,1.008f,-2.796f}}};
        eye=track(run,s);
        float near=ss(72.36f,75.01f,s)*ss(78.0f,75.97f,s);
        float follow=.571f+.135f*ss(74.88f,76.23f,s)-.423f*ss(75.85f,77.94f,s);
        V nearSide=un(cross(swimDir(s-follow),Y));
        V head=snout(s-follow)+nearSide*(.233f*near)+Y*(.044f*near);
        look=head+V(-.37f,.11f,.37f)*(1-ss(70,73.4f,s));
        lens=.694f-.242f*near+.116f*ss(76.33f,78.91f,s);
        roll=.132f-.216f*x+.089f*sinf(1.32f*s);
        drift=.24f;
        float ocular=dot(animals::eye(s)-eye,un(look-eye)),slit=dot(animals::slits(s,2)-eye,un(look-eye));
        focus=mix(len(head-eye),max(.228f,mix(ocular,slit,ss(74.884f,75.261f,s))),ss(73.442f,74.527f,s)*ss(76.186f,75.374f,s));iris=.0049f;lit=max(.72f,focus*.9f);shutter=.0135f-.0058f*ss(73.8f,74.943f,s)*ss(76.457f,75.6f,s);
    }else if(shot==PULSE){
        V cleft=refuge(p);V span=un(p.fin(-1,.66f,0)-p.fin(-1,.63f,0));
        V lead=un(p.fin(-1,.64f,0)-p.fin(-1,.64f,.7f));
        float sweep=ss(.117f,.696f,x)*ss(1.06f,.788f,x);
        float rack=ss(.214f,.396f,x)*ss(.668f,.486f,x);
        eye=cleft+lead*(1.257f-.473f*x)+span*(.335f-.563f*x)-span*(.029f*sweep)
              +Y*(.206f-.117f*x-.033f*sweep);
        look=cleft+lead*mix(.308f,.209f,x)+span*(.093f-.127f*x)+Y*(.021f-.032f*x);
        look+=span*(.029f*rack);
        lens=.806f+.159f*x+.055f*sweep;
        roll=-.061f+.116f*x+.019f*sinf(5.129f*t+.68f);drift=.142f;
        focus=len(look-eye)-.041f*rack;iris=.0071f;lit=.823f-.253f*x;
    }else if(shot==WINTER){
        eye=bez({1.47f,1.53f,-4.75f},{1.163f,1.68f,-4.416f},{.467f,1.878f,-4.308f},{-.432f,1.986f,-3.883f},x);
        look=V(-.94f+.15f*x,.955f-.264f*x,-.42f+.316f*x);
        lens=.673f+.028f*x;roll=-.041f+.053f*x;drift=.248f;iris=.0091f;lit=4.2f;
        // Give the loose ribs room to roll towards the lens. Back the
        // housing away as the last soft tissue goes, following the two
        // contacts down and keeping the cold light trained on the floor.
        float room=ss(93.63f,98.13f,s);
        eye+=V(.114f,.121f,-.873f)*room;
        look+=V(.514f,-.352f,-.251f)*room;
        lens-=.044f*room;
        lit+=.64f*room;
        shutter=.012f;
    }else if(shot==VAULT){
        static constexpr Mark run[]={
            {100,{.853f,.532f,-2.87f}},{102,{.145f,.737f,-2.366f}},
            {104,{-.422f,.826f,-1.659f}},{105.71f,{-.609f,.919f,-1.018f}},
            {106.78f,{-.636f,1.061f,-.611f}},{107.82f,{-.668f,1.385f,-.539f}},
            {108.82f,{-.688f,1.64f,-.633f}},{110,{-.739f,1.587f,-.918f}}};
        static constexpr Mark faces[]={
            {100,{-1.38f,.725f,-.43f}},{102,{-1.213f,.816f,-.412f}},
            {104,{-.836f,.901f,-.62f}},{105.87f,{-.75f,1.124f,-.288f}},
            {106.84f,{-.785f,1.354f,-.345f}},{107.86f,{-.943f,1.506f,-.644f}},
            {108.78f,{-.952f,1.388f,-.795f}},{110,{-.899f,1.434f,-.812f}}};
        float seek=ss(106.92f,109.77f,s),slip=ss(102,106.8f,s);
        float enter=clip((s-108.353f)/(110.f-108.353f),0.f,1.f);
        float ease=s+.791f*(110.f-108.353f)*enter*enter*(1-enter);
        eye=track(run,ease);
        look=mix(track(faces,ease),reef::bloom(p)+reef::bloomNormal(p)*.006f,seek);
        lens=.672f-.173f*slip+.35f*seek;
        focus=len(look-eye);iris=.0047f-.0019f*seek;
        roll=-.114f+.247f*slip+.092f*seek;drift=.152f-.123f*slip;
        lit=max(.295f,mix(focus,.346f,seek));shutter=.014f;
    }else if(shot==PARISH){
        static constexpr Mark run[]={
            {141,{-1.93f,.294f,-.527f}},{143,{-1.338f,.248f,-.393f}},
            {145,{-.678f,.31f,-.509f}},{147,{.08f,.398f,-.573f}},
            {149,{.924f,.604f,-.718f}},{151,{1.83f,.698f,-1.13f}}};
        static constexpr Mark faces[]={
            {141,{-1.07f,.361f,-.668f}},{143,{-.53f,.178f,-.74f}},
            {145,{-.081f,.265f,-.538f}},{147,{.875f,.455f,-.206f}},
            {149,{1.566f,.292f,-.061f}},{151,{3.47f,.257f,.127f}}};
        eye=track(run,s);look=track(faces,s);
        lens=.551f+.12f*x;iris=.005f;roll=-.135f+.212f*x+.052f*sinf(s*.94f);drift=.203f;
        lit=.774f+x*.662f;shutter=.0146f;
    }else {
        // Ascend past the arches and reveal the full length. At the end of the
        // movement, pan and take back some focal length to meet the fresh wing.
        float a=ss(.651f,.997f,t),q=rolloff(t,.37f);
        static constexpr Mark run[]={
           {0,{.72f,1.44f,-2.17f}},{.25f,{-.228f,1.92f,-4.171f}},
           {.526f,{-1.364f,2.647f,-5.682f}},{.744f,{-1.97f,3.094f,-5.59f}},
           {1,{-2.9366705f,3.8749285f,-5.6104608f}}};
        eye=track(run,q);
        Camera end(w,h,run[4].p,.4543672f,-.8695827f,.2366112f,.6669153f);
        V target=mix(V(-.88f,.929f,-.337f),V(-1.133f,.176f,-1.467f),ss(.05f,.63f,q));
        look=eye+mix(un(target-eye),end.f,a)*mix(2.44f,5.19f,ss(0,.682f,q));
        lens=.579f-.224f*ss(.011f,.543f,q)+.32626f*a;
        iris=.008f;roll=mix(-.084f+.172f*q,.2366112f,a);drift=.69f*(1-a);
        lit=mix(2.45f,5.36f,ss(0,.659f,q));
    }
    V f=un(look-eye),r=un(cross(Y,f)),u=cross(f,r);
    V surge=drift*(r*(.041f*sinf(.848f*s+.224f)+.017f*sinf(1.427f*s-.883f))+
                   u*(.054f*sinf(.619f*s+1.363f)+.011f*sinf(1.778f*s))+
                   f*(.032f*sinf(.55f*s-.316f)));
    look+=surge*.54f+(r*(.0045f*sinf(s*1.174f-.611f))+u*(.0031f*cosf(s*1.35f+.452f)))*drift*len(look-eye);
    eye+=surge;roll+=.0102f*drift*sinf(1.02f*s+.639f);
    // Follow the small epibenthic visitor without displacing the glass
    // from its surveyed route between the arches.
    float nod=0.f;
    if(shot==PARISH){
        nod=ss(141.901f,143.475f,s)*ss(144.891f,143.774f,s);
        look-=Y*(.154f*len(look-eye)*nod);
        shutter-=.00447f*nod;
    }
    Camera cam(w,h,eye,look,lens,roll);cam.iris=iris;
    if(focus>0)cam.focus=focus;
    if(nod>0){
        // The focus motor follows the carapace, filtering out the
        // minute rocking of its shoulders with each footfall.
        V mark=animals::carapace(s)*.5f+.25f*(animals::carapace(s-.061f)+animals::carapace(s+.061f));
        float far=dot(mark-cam.p,cam.f);
        float follow=ss(142.15f,142.896f,s)*ss(144.621f,143.832f,s);
        cam.focus=1.f/mix(1.f/cam.focus,1.f/max(.33f,far),.903f*follow);
    }
    if(shot==PARISH&&s<142.917f){
        // We enter on a millimetric eye and give up focus as it kicks away.
        // Pull in dioptres to make the roll of the bokeh continuous.
        float close=ss(142.917f,142.085f,s);
        float cornea=dot(animals::shrimpEye(s)-cam.p,cam.f);
        cam.focus=1.f/mix(1.f/cam.focus,1.f/max(.22f,cornea),.956f*close);
        cam.iris-=.00053f*close;
    }
    return {cam,shutter,exposure,lit};
}
}
