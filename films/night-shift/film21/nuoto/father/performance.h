#pragma once
#include "sole.h"
#include "../milo/together.h"
#include "../sisters/ceremony.h"
#include "ballast.h"
#include "current.h"

namespace father {
inline bool bathing(Shot s){
    return s==RUNG||s==COMPANY||s==COSTUME||s==GIGGLES||s==COURAGE||s==KNOCK||s==EXCHANGE||
           s==FINGERS||s==COUNT||s==TANDEM||s==TWO||s==FOAM||s==AIR||s==MATCH||s==TUCK||s==FAMILY;
}
inline Axis fromWorld(const Axis& space,const milo::Basis& b){
    return {space.rel(b.o),localDirection(space,b.r),localDirection(space,b.u),localDirection(space,b.f)};
}
inline void finish(Frame& f){
    f.mouth=f.head(purse(f.kiss));f.chin=f.head(.001f,-.1174f,.066f);
    f.eye=f.head(0,0,.0804f);f.crown=f.head(-.0009f,.124f,-.0066f);
}
inline void setWrist(Arm& h,float side,V wrist,V front,V palm,V pole){
    h.forth=unit(front);
    h.inner=normalTo(palm,h.forth);
    h.across=unit(cross(h.forth,h.inner))*side;
    h.wrist=wrist;
    h.elbow=solve(h.shoulder,h.wrist,pole,.325f,.285f);
    h.centre=h.wrist+h.forth*.052f;
    h.grip=h.P(-.03f,.042f,.047f);
}
inline void barefoot(Sole& s,Axis boot){
    s.boot=boot;s.ankle=boot(0,.077f,0);
}
// A bare foot turns over a toe pad, the heel of a shoe over a block of
// leather. This is the equivalent of the rocking shoe sole on the tiles.
inline Axis settle(V ground,float yaw,float pitch,float roll=0){
    Axis sole({},yaw,pitch,roll);
    float pivot=pitch>0?-.0461f:.1897f;
    Axis rest({},yaw);
    V shift=rest.z*pivot-sole.z*pivot;
    shift.y=-SoleForm{sole,yaw<0?-1.f:1.f}.support();
    sole.p=ground+shift;
    return sole;
}
inline void runner(Frame& f){
    float t=f.t;
    f.space=Axis({-15.3f,.16f,0},Z,Y,X);
    float phase=(t-73.25f)*3;
    float y=(21+phase)*.3075f;
    float transfer=cosf(pi*(phase-.263f)),pull=sinf(2*pi*phase-1.09f);
    V hip{-.0357f*transfer,y+.558f+.0221f*pull-.0034f*sinf(pi*phase+.65f),
          -.4921f+.0197f*cosf(2*pi*phase-1.04f)-.0041f*transfer};
    f.pelvis=Axis(hip,-9.3f*sinf(pi*phase-.227f),-11+1.64f*pull,-3.1f*transfer);
    f.coat=Axis(hip,3.31f*sinf(pi*phase),-13.8f);
    f.shoulder=f.coat(0,.531f,.012f);
    f.head=Axis(f.coat(0,.76f,.087f),0,23,2);
    f.sight={0,11,0};
    for(int side:{-1,1}){
        int j=side>0;float s=side;
        float hit=2*floorf((phase-j)/2)+j,u=phase-hit;
        float stride=clamp((u-(1.024f+.011f*s))/(.969f-.011f*s));
        float leap=follow(stride,{{0,0},{.273f,.174f,1.29f},{.67f,.798f,1.26f},{.931f,.995f,.13f},{1,1}});
        float free=sinf(pi*(.34f*stride+.66f*ease(stride)));
        float fold=wave(.513f,1.167f,1.291f,1.838f,u);
        float pitch=-1.72f-(22.7f+2.23f*s)*fold+(8.3f-.81f*s)*g(u,1.777f,.135f)*step(2.f,1.877f,u);
        float height=(21+hit+2*leap)*.3075f+.018f+(.069f+.006f*s)*free
                       +.018f*(1/cosf(pitch*deg)-1)+.00061f*step(4,19,-pitch);
        float z=-(.167f+.004f*s)*powf(max(0.f,free),1.09f)-.022f*wave(1.192f,1.47f,1.752f,1.993f,u);
        Axis sole({},s*(3.37f+(5.371f+.6f*s)*free),pitch,s*(3.1f+.76f*s)*free);
        sole.p=V(s*(.117f+.014f*free)+.0032f*sinf((hit+2*leap)*1.3f),height,z)-sole.orient({-.011f*s,.00006f,.151f});
        Sole& leg=f.feet[j];barefoot(leg,sole);
        leg.hip=f.pelvis(.103f*s,0,0);
        leg.knee=solve(leg.hip,leg.ankle,V(s*(.291f+.292f*wave(1.167f,1.589f,1.81f,1.99f,u)),.051f,1),.450f,.434f);
        leg.air=free;leg.planted=free<.003f;
    }
}
// Before the boy notices him, he is still hurrying. The right foot checks
// itself and he brings it level a fraction later, in a conscious imitation.
inline void arrival(Sole& leg,const Axis& space,int side,float t){
    const float s=side;
    struct Step {float start,end,x,pitch,height;};
    constexpr Step left[]={{74.8333f,75.222f,-11.743f,3.f,.13f},
        {75.708333f,76.109f,-10.238f,9.3f,.098f},{76.50f,83.054f,-9.624f,5.27f,.057f},
        {83.33333f,84.f,-9.422f,2.0f,0}};
    constexpr Step right[]={{75.2916667f,75.734f,-10.866f,8.f,.117f},
        {76.083333f,76.535f,-9.802f,7.f,.051f},{76.7916667f,82.811f,-9.682f,3.86f,.062f},
        {83.0416667f,84.f,-9.422f,1.3f,0}};
    auto steps=side<0?left:right;
    int i=0;while(i<3&&t>=steps[i+1].start)++i;
    auto a=steps[i];
    float lift=0;
    Axis shared=leg.boot;
    V exact=space(shared.p);
    auto xAt=[&](int k){return k==3?exact.x:steps[k].x;};
    auto wAt=[&](int k){return k==3?s*(exact.z-.343f):(k==2?.121f:.110f);};
    auto yawAt=[&](int k){return k==3?3.2f:(k==2?11.03f:6.9f);};
    float x=xAt(i),spread=wAt(i),toe=yawAt(i);
    float off=i==0?-32.f:i==1?-21.f:i==2?-12.f:0;
    float pitch=a.pitch*(1-step(a.start,a.start+.095f,t))+off*step(a.end-.12f,a.end,t);
    if(i<3&&t>a.end){
        auto b=steps[i+1];
        float u=clamp((t-a.end)/(b.start-a.end));
        float progress=ease(u)+.31f*sq(u)*sq(1-u);
        float phase=ease(u)+.14f*(u-ease(u));
        float clear=sinf(pi*phase);
        lift=clear*a.height*(1.16f-.274f*u);
        pitch=lerp(off,b.pitch,step(.178f,.921f,u))-(i==0?8.71f:5.1f)*clear;
        x=lerp(x,xAt(i+1),progress);
        spread=lerp(spread,wAt(i+1),progress)+(.016f+.002f*s)*clear;
        toe=lerp(toe,yawAt(i+1),progress)+(2.71f+.59f*s)*clear;
    }
    Axis boot=settle(space.rel({x,10+lift,.343f+s*spread}),s*toe,pitch);
    barefoot(leg,boot);leg.air=lift;leg.planted=(i==3||t<=a.end);
}
inline float knock(float t){
    return wave(86.998f,87.2916667f,87.320f,87.486f,t)+wave(87.514f,87.7083333f,87.739f,87.964f,t);
}
inline void knees(Frame& f,const milo::Duo& d){
    float t=f.t;auto& j=d.dad;
    float fright=wave(85.949f,86.594f,88.765f,91.611f,t);
    for(int side:{-1,1}){
        int i=side>0;float s=side;Sole& leg=f.feet[i];
        barefoot(leg,fromWorld(f.space,j.foot[i]));
        leg.planted=t<96.963f;
        if(t<83.501f)arrival(leg,f.space,side,t);
        leg.hip=f.pelvis(.101f*s,0,-.003f);
        flightFoot(f,leg,side);
        float flutter=wave(96.193f,96.821f,97.651f,98.523f,t);
        V pole=unit(f.pelvis.z+f.coat.x*(s*(.122f-.121f*d.kick)+(.088f+.117f*s)*flutter));
        if(t>98.64f){
            pole=unit(mix(pole,unit(leg.boot.z+f.coat.z+f.coat.x*(s*.09f)),d.kick));
            // Drag starts at the feet. As the pelvis changes its direction
            // their old ballistic marks can lie beyond a straight leg.
            V travel=leg.ankle-leg.hip;
            V slip=limit(travel,.8832f)-travel;
            leg.boot.p+=slip;leg.ankle+=slip;
        }
        frogKick(f,leg,side,pole);
        constexpr float thigh=.45f,tibia=.434f;
        leg.knee=solve(leg.hip,leg.ankle,pole,thigh,tibia);
        if(fright>.0001f){
            V axis=unit(leg.ankle-leg.hip),lat=normalTo(X,axis),fore=unit(cross(axis,lat));
            V root=leg.hip+axis*dot(leg.knee-leg.hip,axis);
            float radius=max(.0001f,len(leg.knee-root));
            // One knee starts the first knock. The other then takes
            // over, with a smaller recoil on the second contact. The two
            // impacts retain the original precisely scored exposures.
            float first=wave(side<0?86.954f:87.067f,87.2916667f,87.313f,side<0?87.469f:87.525f,t);
            float second=wave(side<0?87.551f:87.497f,87.708333f,87.732f,side<0?87.964f:87.901f,t);
            float impact=clamp(first+second);
            float rhythm=(.77f+.18f*sinf(8.34f*t+.92f*s)+.17f*sinf(4.72f*t));
            float terror=(.011f+.0028f*s)*sinf(32.27f*t+.73f*s+1.44f*sinf(4.41f*t+.23f*s))*rhythm
                         +.0047f*cosf(45.9f*t-.44f*s)+.0047f*sinf(12.3f*t+.43f*s);
            terror+=.0137f*g(t,87.466f+.024f*s,.067f)+.0091f*g(t,87.916f-.023f*s,.098f);
            terror+=.0064f*s*g(t,88.359f,.143f);
            float x=s*lerp(.1157f+terror,.0496f,impact);
            float k=clamp((x-root.x)/(lat.x*radius),-.929f,.929f);
            V contact=root+(lat*k+fore*sqrtf(1.f-k*k))*radius;
            leg.knee=mix(leg.knee,contact,fright);
        }
    }
}
inline void towerAct(Frame& f,const milo::Duo& d){
    float t=f.t,flight=step(96.7f,97.32f,t),land=step(98.272f,98.59f,t);
    float greet=wave(76.972f,77.341f,82.22f,83.11f,t);
    float cheers=wave(78.4f,79.41f,84.47f,84.98f,t);
    float respect=wave(78.698f,79.3333f,80.51f,80.923f,t);
    float snap=g(t,78.281f,.111f);
    float peek=wave(83.992f,84.848f,88.839f,89.794f,t);
    float drop=wave(84.426f,85.01f,89.14f,90.19f,t);
    float fright=wave(84.513f,85.132f,90.47f,91.471f,t);
    float answer=wave(89.393f,90.847f,94.51f,95.663f,t);
    float water=step(98.58f,98.83f,t),breach=step(102.32f,102.717f,t);
    float relief=step(103.257f,103.786f,t);
    float laugh=g(t,103.75f,.091f)+.71f*g(t,104.04f,.092f);
    float quiet=wave(91.429f,92.538f,95.391f,96.928f,t);
    float tremble=(.58f*sinf(44.17f*t)+.42f*sinf(31.41f*t+.41f))*fright;
    auto& j=d.dad;
    f.space=Axis({-9.422f,10,.343f},Z,Y,X);
    V hip=f.space.rel(j.hip);
    float walk=wave(75.24f,75.52f,76.132f,76.611f,t);
    float next=wave(82.79f,82.917f,83.28f,83.486f,t);
    float flutter=wave(85.711f,86.59f,88.887f,91.36f,t);
    hip+=V(.012f*cosf(6.93f*t)*walk,-walk*(.049f+.017f*cosf((t-75.70833f)*15.59f))-.0146f*next,-.089f*walk);
    hip+=V(.0027f*tremble,-.0203f*flutter-.0073f*knock(t),-.024f*flutter);
    // The last foot to arrive is light. The pelvis settles on the other
    // leg before his free hand goes to the strap. The rib cage trails it.
    auto loadAt=[](float u){return follow(u,{
        {75.595f,0},{75.863f,-.022f},{76.229f,.024f},{76.612f,-.029f},
        {76.924f,-.009f,.061f},{77.514f,.037f},{78.161f,.027f,-.044f},
        {78.615f,-.026f,-.097f},{79.276f,-.047f},{79.933f,-.039f,.018f},
        {80.683f,-.018f,.033f},{81.408f,.019f},{82.409f,-.011f,-.053f},
        {82.873f,-.045f},{83.066f,.003f,.338f},{83.252f,.039f},
        {83.547f,.011f,-.086f},{83.74f,-.004f},{84.299f,.018f},
        {84.956f,-.012f},{85.419f,.006f},{86.47f,.002f},{87.13f,0},
        {88.144f,-.003f},{89.481f,.017f},{90.906f,-.007f},{91.6f,0}
    });};
    float balance=loadAt(t),bank=loadAt(t-.073f),settle=follow(t,{
        {76.284f,0},{76.498f,.009f},{76.733f,.002f},{76.849f,.011f},
        {77.227f,.005f},{77.787f,.012f},{78.052f,.009f},{78.361f,.017f},
        {78.629f,.011f,-.025f},{79.245f,.0032f},{79.836f,.0064f},
        {80.278f,.0046f},{80.97f,.012f},{81.413f,.0063f},
        {82.31f,.009f},{82.836f,.015f},{83.103f,.0031f},{83.406f,.0074f},
        {83.67f,.0027f},{84.59f,.009f},{85.186f,.003f},{86.669f,.001f},{87.26f,0},
        {89.81f,.0049f},{91.31f,0}});
    float inspect=wave(77.097f,77.729f,78.041f,78.497f,t);
    float ready=wave(78.27f,78.62f,78.71f,79.232f,t);
    float aloft=wave(78.819f,79.264f,80.206f,80.946f,t);
    float light=.0173f*inspect-.0082f*ready-.0074f*aloft+.0093f*g(t,80.981f,.231f)
               +.017f*g(t,84.519f,.357f)-.0131f*g(t,85.171f,.199f);
    hip+=V(balance,-settle-.0057f*aloft,light);
    f.bank=clamp((balance-loadAt(t-.15f))*22.f,-1.f,1.f);
    f.twist=.56f*g(t,76.897f,.143f)-.53f*g(t,77.062f,.145f)
            -.72f*g(t,78.24f,.071f)+.62f*g(t,78.354f,.079f)-.27f*g(t,78.487f,.113f)
            -.36f*g(t,79.071f,.192f)+.56f*g(t,79.333f,.134f)-.22f*g(t,79.497f,.164f)
            +.47f*g(t,80.88f,.171f)-.41f*g(t,81.096f,.204f)+.40f*g(t,83.146f,.112f);
    float shift=step(89.581f,91.414f,t);
    float posture=1-step(91.458f,91.632f,t);
    float chestYaw=-13.4f*greet-12.3f*cheers+8.1f*respect-8.9f*answer-8.3f*wave(83.27f,83.49f,84.321f,84.712f,t);
    float extraBend=-2.7f*respect+8.3f*drop-2.51f*answer+.261f*tremble;
    Axis raw(hip,localDirection(f.space,j.right),localDirection(f.space,j.up),localDirection(f.space,j.front));
    chestYaw+=-6.87f*inspect+4.69f*ready+2.46f*aloft-3.77f*g(t,80.863f,.187f)
              -4.61f*g(t,83.119f,.179f)+3.39f*g(t,83.387f,.14f);
    extraBend+=3.91f*inspect+2.89f*ready-2.67f*aloft-1.11f*g(t,79.381f,.127f)
              +2.79f*g(t,80.991f,.21f)-1.21f*g(t,81.471f,.241f);
    float cant=1.41f*respect-2.61f*answer+.31f*tremble+bank*39.f
              -3.13f*inspect+1.71f*ready+2.19f*aloft+1.931f*g(t,83.201f,.202f);
    Axis ribs=raw.sub(Axis({},chestYaw*posture,-extraBend*posture,cant*posture));
    Axis pelvis=raw.sub(Axis({},-3.2f*greet+2.61f*peek+balance*81.f-2.38f*inspect,
                                     j.lean*(.77f-.58f*water),.36f*tremble+balance*88.f));
    f.coat=ribs;f.pelvis=pelvis;
    f.strap=wave(77.712f,78.141f,78.197f,78.25f,t)-.103f*g(t,78.303f,.041f);
    f.salute=respect;f.terror=fright;
    f.clasp=d.close;f.point=j.point[0];f.sink=d.kick;
    f.puff=.16f*sinf(5.24f*t)-.43f*peek+.71f*fright+.52f*quiet;
    f.breath=.0027f*sinf(4.28f*t+.73f)+.0087f*respect+.0107f*fright+.0033f*tremble
        +.0092f*g(t,94.284f,.196f)+.0125f*g(t,95.383f,.203f)+.0154f*g(t,96.351f,.291f);
    f.puff+=-.33f*inspect+.57f*aloft-.113f*ready+.30f*g(t,79.844f,.207f)
           +.19f*g(t,81.312f,.087f)+.27f*g(t,81.685f,.146f);
    f.breath+=-.003f*inspect+.0031f*aloft-.0031f*ready+.0017f*g(t,79.844f,.207f);
    float anchored=step(91.311f,91.582f,t);
    V shoulder=f.coat(0,.531f+f.breath,0);
    f.shoulder=mix(shoulder,f.space.rel(j.shoulder),anchored);
    // His head does not instantly follow his eyes. He keeps the smile for
    // another six frames while he takes in the ten metres below him.
    float grinToBoy=wave(80.254f,80.996f,82.571f,83.386f,t);
    float nod=wave(79.57f,79.848f,79.91f,80.263f,t);
    float show=wave(76.431f,77.233f,83.831f,84.495f,t);
    float chin=wave(84.042f,84.902f,88.893f,89.807f,t);
    float eye=wave(83.918f,84.183f,88.917f,89.687f,t);
    float part=wave(84.571f,85.129f,89.448f,90.37f,t);
    float look=wave(89.814f,90.673f,94.576f,95.772f,t);
    float grin=wave(78.313f,79.091f,84.267f,84.709f,t);
    float alarm=wave(84.47f,84.987f,86.813f,88.87f,t);
    float shiver=wave(86.39f,86.67f,88.992f,90.12f,t);
    float twitch=.47f*sinf(53.31f*t)+.53f*sinf(33.37f*t);
    float braced=wave(90.971f,91.413f,94.102f,94.373f,t);
    float squeeze=wave(96.146f,96.714f,98.734f,99.621f,t);
    float spit=wave(102.519f,102.755f,102.888f,103.125f,t);
    float spray=wave(102.749f,102.928f,103.139f,103.37f,t);
    float wind=wave(96.938f,97.329f,98.174f,98.527f,t);
    float upset=wave(85.129f,85.387f,89.359f,90.158f,t);
    float swallow=wave(90.527f,90.686f,90.799f,91.431f,t);
    float wavelet=step(102.36f,102.78f,t);
    float yaw=-13.1f*show-17.4f*cheers+4.7f*respect+8.71f*nod-63.06f*look-15.73f*grinToBoy
        -.61f*chin+.58f*tremble+3.32f*walk-6.6f*wind;
    float pitch=3.1f-11.22f*show-2.41f*cheers+5.01f*respect-6.51f*nod-28.71f*chin
        -4.79f*part-36.37f*look-18.41f*grinToBoy-2.12f*braced+7.7f*upset+6.41f*wind-.94f*tremble;
    float roll=.283f-5.68f*show+5.81f*respect+2.7f*chin-6.3f*look+
        5.61f*wind-.92f*tremble+1.27f*nod;
    yaw+=11.6f*wave(77.25f,77.724f,78.101f,78.576f,t);
    pitch-=13.52f*wave(77.25f,77.697f,78.102f,78.518f,t);
    // The elastic lets go before the head lifts. He chooses to turn
    // the slight embarrassment into a grand military acknowledgement.
    pitch+=-3.14f*inspect+1.32f*g(t,78.258f,.059f)-1.41f*g(t,78.419f,.112f)
           +3.47f*aloft-1.72f*ready-1.26f*g(t,80.88f,.182f)+1.34f*g(t,81.537f,.167f);
    yaw+=3.67f*inspect-3.21f*ready+2.04f*aloft-4.41f*g(t,80.754f,.309f);
    roll+=4.37f*inspect-.84f*ready-1.84f*aloft-3.17f*g(t,80.827f,.322f)
          +1.71f*g(t,81.468f,.266f)-1.27f*g(t,82.38f,.216f);
    if(t>=97.7f){
        float k=step(97.71f,98.531f,t);
        auto shakeOut=[](float u){return follow(u,{{102.631f,0},{102.786f,-4.21f},{102.927f,8.17f},
                          {103.082f,-5.13f},{103.223f,2.17f},{103.39f,0}});};
        yaw=lerp(yaw,j.turn-6.21f*d.swim-16.4f*relief+shakeOut(t),k);
        pitch=lerp(pitch,-18.3f+34.f*wave(99.84f,100.922f,102.867f,103.42f,t)+13.11f*spit+
                     7.6f*relief+3.19f*laugh-.37f*shakeOut(t-.056f),k);
        roll=lerp(roll,-5.91f*d.swim-.751f*shakeOut(t-.041f)-1.3f*laugh,k);
    }
    Axis skull({},yaw,pitch,roll);
    V mid=f.shoulder+ribs.orient({.001f,.122f,.015f})+skull.orient({-.001f,.111f,.029f});
    mid+=V(.0023f*tremble,.0023f*shiver*twitch-.007f*nod,.013f*drop);
    // The proud chin stays up until he sees the drop. A short recoil
    // nests the skull between the shoulders while he shuts his eyes.
    float tuck=wave(83.292f,83.684f,90.631f,91.594f,t);
    mid+=ribs.orient({0,-.0128f*tuck-.0094f*fright,
                            .0047f*tuck-.0104f*fright+.0036f*swallow});
    V head=f.space.rel(j.head)+V(.0027f*twitch*spray,.0071f*spit+.0041f*laugh,.0037f*spit);
    mid=mix(mid,head,step(96.46f,96.91f,t));
    f.head=skull.at(mid);
    f.sweat=clamp(.13f+.87f*step(84.869f,89.813f,t));
    f.wet=t>=milo::landfall+.07f;
    f.blink=max({blinkAt(t,77.581f),blinkAt(t,78.27f),blinkAt(t,80.361f),blinkAt(t,82.072f),
        blinkAt(t,83.222f),blinkAt(t,84.23f,.057f,.088f),
        wave(87.792f,88.624f,89.478f,90.139f,t),blinkAt(t,90.414f),
        blinkAt(t,91.387f),blinkAt(t,93.568f),blinkAt(t,94.62f),blinkAt(t,95.666f),
        wave(96.531f,96.814f,97.264f,97.591f,t),wave(98.072f,98.357f,100.411f,100.756f,t),
        wave(101.96f,102.232f,103.126f,103.43f,t),blinkAt(t,104.102f)});
    f.lid=.243f+.13f*show+.136f*respect-.63f*alarm+.21f*fright+.097f*look+
           .53f*squeeze+.75f*water-.61f*wavelet+.23f*spit+.28f*relief;
    f.brows[0]=.111f+.24f*show+.14f*respect+.61f*alarm+.24f*fright+.46f*look+.16f*quiet
              -.26f*squeeze+.11f*wind+.14f*water+.1f*relief;
    f.brows[1]=.23f+.29f*show+.07f*respect+.47f*alarm+.51f*fright+.58f*look-.05f*quiet
              -.29f*squeeze+.141f*wind-.05f*water+.21f*relief;
    f.fret=.139f+.13f*respect-.147f*show+.33f*alarm+.85f*fright+.41f*braced+.42f*squeeze+.19f*spray;
    f.smile=.209f+.27f*show+.212f*cheers+.411f*grin-.34f*drop-.253f*fright-.19f*braced
          +.29f*wave(93.22f,93.71f,94.15f,94.591f,t)-.18f*water+.87f*relief+.124f*laugh;
    f.calm=.21f*look+.39f*wave(93.06f,93.802f,94.39f,95.294f,t)+.74f*relief;
    f.parted=.046f+.047f*cheers+.245f*grin+.76f*part+.071f*shiver*twitch+.21f*look-.14f*swallow+.217f*wind
                +.47f*wave(99.31f,99.584f,100.01f,100.328f,t)+.81f*spit+.394f*relief+.423f*laugh;
    f.parted=clamp(f.parted);f.exhausted=.16f*walk+.29f*fright+.48f*water-.16f*relief;
    float soften=wave(90.29f,90.84f,91.184f,91.57f,t);
    f.smile+=.196f*soften;
    f.brows[1]+=.131f*soften;f.lid-=.104f*soften;
    f.hair=.44f*snap+.79f*tremble+.069f*sinf(t*17.7f)+spray*twitch;
    f.wind=.54f+.43f*wind;f.toss=.67f*shiver*twitch;
    // The eye line is in metres, so the two inlays converge on the boy
    // instead of merely moving the same distance across their sockets.
    const auto& m=d.milo;
    auto skullMark=milo::miloAttitude(t,m.dip,m.turn,m.lean).at(m.head);
    float downcast=wave(90.959f,91.246f,92.657f,93.04f,t);
    V target=mix(j.head+milo::parentDot(t),j.hand.wrist+j.hand.F*.034f,downcast);
    V axis=unit(skullMark.local(target)-V{-.02877f,-.01184f,.0598f});
    V iris{-.02877f+.01393f*clamp(axis.x,-.61f,.61f),
            -.01184f+.01393f*clamp(axis.y,-.471f,.494f),.07351f};
    V boy=f.space.rel(skullMark(iris));
    V pool=f.space.rel({-7.1f,-.16f,.346f});
    V lookAt=f.head.p+polar(-46,-21)*.95f;
    V far=f.head.p+polar(-6,3)*1.16f;
    V low=f.head.p+unit(pool-f.head.p)*1.16f;
    V strap=f.coat(.124f,.461f,.166f);
    V audience=f.head.p+polar(-22.f,-4.3f)*2.7f;
    V tease=mix(lookAt,audience,step(78.151f,78.541f,t));
    tease=mix(tease,strap,wave(77.19f,77.411f,78.001f,78.29f,t));
    tease=mix(tease,boy,step(80.201f,80.733f,t));
    float address=wave(82.87f,83.362f,83.916f,84.234f,t);
    tease=mix(tease,f.head.p+polar(-33.f,-13.f)*1.34f,address);
    f.sight=mix(tease,low,eye);
    f.sight=mix(f.sight,boy,step(89.579f,90.377f,t));
    f.sight=mix(f.sight,far,step(94.983f,95.823f,t));
    if(t>98.12f)f.sight=mix(f.head.p+f.head.z*1.41f,boy,step(103.012f,103.452f,t));
#ifdef BELLINI_EXCHANGE
    // His chin is still up as the lids part. Find the boy in two beats.
    // First bring both pupils into the opening, then let the head turn
    // catch up and follow the true sight line down to Milo's face.
    float waking=wave(89.428f,89.642f,90.012f,90.514f,t);
    if(f.shot==stage::EXCHANGE&&waking>0){
        V pivot{0,0,.0672f},sight=f.head.rel(f.sight)-pivot;
        V direction=unit(sight);
        V first=unit(V(.405f*direction.x,-.124f,1));
        f.sight=f.head(pivot+unit(mix(direction,first,.927f*waking))*len(sight));
        f.lid-=.26f*waking;
    }
#endif
}
} // namespace father
