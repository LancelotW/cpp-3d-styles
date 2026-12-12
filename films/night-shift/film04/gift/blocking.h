#pragma once
#include "roll.h"
namespace gift {
inline Key firstFoot(float t){
    return path(t,{{64.f,3.6533f,-1.2871f,-.615f},{64.215f,3.73f,-1.36f,-.651f},
        {64.81f,3.166f,-2.261f,-.412f},{65.52f,2.465f,-3.269f,-.363f},
        {65.886f,2.42f,-3.337f,-.311f},{66.439f,2.211f,-4.142f,-.447f},
        {67.273f,1.43f,-5.521f,-.339f},{stop,1.208f,-5.829f,-.551f},
        {68.033f,1.233f,-5.851f,-.739f},{68.427f,1.195f,-5.791f,-1.383f},
        {68.937f,1.119f,-5.67f,-2.214f},{69.26f,1.096f,-5.642f,-2.32f},
        {69.453f,1.17f,-5.781f,-2.21f},{dive,1.144f,-5.76f,-2.394f},
        {70.101f,1.438f,-5.194f,-2.525f},{70.792f,2.136f,-2.882f,-2.381f},
        {71.089f,2.337f,-1.781f,-2.29f},{71.517f,2.145f,-.989f,-1.969f},
        {71.793f,1.951f,-.798f,-1.721f},{grip,1.768f,-.703f,-1.568f},
        {72.468f,1.681f,-.714f,-1.503f},{72.722f,1.609f,-.784f,-1.51f},
        {72.973f,1.836f,-.863f,-1.467f},{73.153f,1.835f,-.852f,-1.504f},
        {second,1.695f,-.719f,-1.531f},{74.133f,1.528f,-.741f,-1.575f},
        {74.37f,1.44f,-.763f,-1.557f},{74.491f,1.236f,-.799f,-1.568f},
        {74.696f,.656f,-.832f,-1.513f},{74.955f,.444f,-.839f,-1.39f},
        {75.23f,.28f,-.682f,-1.553f},{75.428f,.243f,-.637f,-1.611f},
        {75.563f,.517f,-.605f,-1.448f},{75.899f,.517f,-.605f,-1.448f},
        {76.442f,.474f,-.592f,-1.595f},{77.38f,.204f,-.572f,-1.531f},
        {78.047f,.245f,-.543f,-1.603f},{78.688f,.183f,-.561f,-1.426f},
        {79.453f,.119f,-.623f,-1.562f},{80.066f,.128f,-.699f,-1.417f},
        {80.681f,.159f,-.721f,-1.391f},{81.264f,.103f,-.843f,-1.348f},
        {touch,.037f,-.866f,-1.327f},{81.87f,.117f,-.859f,-1.321f},
        {brush,.083f,-.898f,-1.377f},{82.516f,.071f,-.914f,-1.432f},
        {82.924f,.141f,-.994f,-1.172f},{83.371f,.176f,-1.101f,-.397f},
        {83.829f,.213f,-1.32f,.514f},{84.193f,.482f,-1.767f,.827f},
        {85.036f,1.718f,-2.814f,.968f},{85.551f,2.425f,-3.465f,.721f},
        {wait,2.536f,-3.627f,.331f},{86.225f,2.513f,-3.669f,-.163f},
        {86.664f,2.483f,-3.638f,-.651f},{87.119f,2.444f,-3.676f,-.682f},
        {87.47f,2.46f,-3.693f,-.349f},{catchUp,2.57f,-3.863f,.207f},
        {88.068f,2.876f,-4.27f,.659f},{88.71f,3.996f,-5.319f,.812f},
        {89.361f,5.044f,-6.027f,1.026f},{90.38f,6.312f,-7.152f,.951f}});
}
inline Key smallFoot(float t){
    return path(t,{{63.963f,-8.1f,-1.878f,1.992f},{65.514f,-6.193f,-1.346f,1.548f},
        {66.095f,-4.479f,-.797f,1.415f},{66.498f,-3.74f,-.654f,1.147f},
        {66.687f,-3.731f,-.653f,1.09f},{67.31f,-2.471f,-.538f,1.495f},
        {67.862f,-1.983f,-.523f,1.83f},{68.252f,-2.179f,-.648f,1.302f},
        {68.737f,-2.169f,-.71f,.441f},{69.267f,-2.131f,-.721f,.149f},
        {69.496f,-2.286f,-.653f,-.721f},{70.035f,-3.641f,-.228f,-1.407f},
        {70.314f,-3.769f,-.044f,-1.783f},{70.629f,-3.814f,-.10f,-1.312f},
        {71.133f,-3.689f,-.351f,.575f},{71.803f,-2.591f,-.543f,1.631f},
        {72.536f,-2.018f,-.305f,1.602f},{73.084f,-2.012f,-.283f,1.226f},
        {73.424f,-2.201f,-.443f,.678f},{73.986f,-2.384f,-.426f,-.481f},
        {74.336f,-2.686f,-.348f,-1.074f},{74.875f,-3.487f,-.135f,-.896f},
        {75.174f,-3.549f,-.126f,-.476f},{75.428f,-3.55f,-.118f,-.133f},
        {75.839f,runout,-.072f,.39f}});
}
inline float effort(float s){
    return .39f*pulse(s,72.144f,72.69f,72.749f,72.951f)
              +.21f*pulse(s,second,73.951f,74.174f,74.558f)
              +.926f*pulse(s,74.15f,74.632f,74.686f,74.899f);
}
inline float tuck(float s){return pulse(s,75.379f,75.539f,75.856f,76.564f);}
inline float seek(float s){return max(pulse(s,69.185f,69.459f,69.596f,69.852f),pulse(s,74.72f,75.342f,76.065f,77.52f));}
inline void carrier(Blocking& b,float s,bool quick){
    auto& c=b.crabs[0];auto& q=b.shells[1];
    auto k=firstFoot(s);float v=ss(.078f,1.717f,measured(firstFoot,s));
    float idle=.013f*wiggle(s,2.24f);
    float step=.034f*sinf(s*13.87f+.546f)*v;
    float heave=effort(s),pull=tuck(s);
    float charge=pulse(s,71.63f,72.26f,74.57f,75.056f);
    float yawn=pulse(s,72.69f,72.941f,73.09f,73.481f);
    float check=pulse(s,67.517f,67.81f,68.035f,68.437f);
    float pay=pulse(s,80.312f,81.536f,82.223f,83.237f);
    c.id=0;c.visible=true;c.home=1;c.D=c.scale=body;
    c.yaw=k.yaw+zero+step*.83f+idle+.057f*yawn;
    // Leave room for the offside wrist. At the second attempt the planted
    // feet move just behind the section of plastic that will pivot away.
    float plant=curve(s,{{71.12f,0},{71.607f,.124f},{71.76f,.214f},{72.259f,.338f},
        {72.736f,.354f},{72.94f,.251f},{73.312f,.352f},{73.921f,.379f},
        {74.468f,.396f},{74.619f,.315f},{74.941f,.145f},{75.263f,.0f}});
    c.p=mark(k.x+plant,k.z-.031f*charge);

    c.emerge=c.extension=1-.621f*pull-.114f*seek(s);
    c.legs=1-.466f*pull;c.eyes=1-.72f*pull;
    c.feelers=1-.94f*pull-.36f*seek(s);
    c.withdrawal=1-c.emerge;
    c.aim=c.p+facing(c.yaw)*1.5f+Y*.66f;
    q.id=1;q.D=q.scale=2.75f;q.owner=0;q.visible=true;q.wet=.217f;
    q.yaw=c.yaw-.16f*charge+.074f*heave-.048f*check+.068f*pay;
    q.pitch=-.5176f+.48f*idle+.029f*v*sinf(13.656f*s)
           -.231f*pull-.062f*check-.081f*pay+.222f*heave-.032f*charge-.072f*yawn;
    q.roll=-.041f+.056f*v*sinf(13.37f*s)-.112f*charge+.152f*heave+.048f*pay-.107f*pull;
    float offset=.189f+.031f*charge+.047f*pay+.018f*heave-.094f*pull;
    q.p=flat(c.p-facing(c.yaw)*(offset*body));
    V center=shellCenter(q);
    float support=quick?.562f:spiralRest(1,q.pitch,q.roll)*q.D;
    float hop=.035f*v*sinf(27.12f*s+.675f);
    float up=max(support+.033f*body,.32f*body);
    float light=.241f*heave+.053f*yawn;
    q.p.y=ground(center.x,center.z)+max(support-.014f,mix(up,support-.007f,pull)+light+hop-.048f*check-.08f*pay);
    c.aperture=q;c.attachment=q.p;c.axis=q.f();
    float initial=pulse(s,71.864f,grip,72.736f,72.891f);
    float final=pulse(s,73.127f,second,74.606f,74.802f);
    float hit=max(initial,final);
    c.tipBig=brace(b.shells[0],s);
    if(s>74.594f){
        // As the far rim goes over the centre line the animal follows
        // through and pulls the heavy chela back down in front of him.
        float d=s-74.594f;
        float t=min(.3f,d);
        V launch=brace(capAt(74.594f),74.594f);
        c.tipBig=launch+across*(.921f*t)-away*(1.12f*t)+Y*((2.39f-19.61f*t)*t);
    }
    c.reach=c.bigWeight=c.majorWeight=c.claw=hit;c.majorTarget=c.tipBig;
    // The small chela presses higher than the gravel while the large one
    // works the ring. It must not disappear into the far wall of the cap.
    float cross=pulse(s,71.311f,71.646f,74.475f,74.844f);
    if(cross){

       float y=.247f+.138f*ss(73.37f,74.575f,s)+.062f*wiggle(s,6.9f);
       V p=mark(1.354f+.037f*sinf(8.11f*s),-.36f);
       p.y+=y;
       auto slip=ss(74.316f,74.814f,s);
       c.tipSmall=mix(p,c.p+Y*.244f+c.r()*-.234f+c.f()*.789f,slip);
       c.smallWeight=cross;
    }
    if(s<64.41f){
        Blocking original=queuework::core(s,quick);auto a=original.crabs[0];auto prev=original.shells[1];
        float r=ss(64.164f,64.41f,s);
        c.p=mix(a.p,c.p,r);c.yaw=angle(a.yaw,c.yaw,r);
        q.p=mix(prev.p,q.p,r);q.yaw=angle(prev.yaw,q.yaw,r);
        q.roll=mix(prev.roll,q.roll,r);q.pitch=mix(prev.pitch,q.pitch,r);
        c.aperture=q;c.attachment=q.p;c.axis=q.f();
    }
}

inline void guest(Blocking& b,float s){
    auto& c=b.crabs[1];
    c.id=1;c.D=c.scale=littlest;c.visible=true;
    auto k=smallFoot(s);float pace=ss(.073f,1.432f,measured(smallFoot,s));
    c.p=mark(k.x,k.z);c.yaw=zero+k.yaw+.044f*pace*sinf(16.773f*s)+.021f*wiggle(s,3.07f);
    float startle=pulse(s,69.184f,69.438f,69.506f,69.79f);
    float draw=ss(74.812f,75.276f,s);
    c.legs=1;c.eyes=1-.286f*startle-.628f*draw;
    c.feelers=1-.46f*startle-.985f*draw;
    c.home=-1;c.emerge=c.extension=1.f;
    c.attachment=c.p+Y*(.201f*c.D)-c.f()*(.098f*c.D);
    c.axis=un(c.f()*.8f-Y*.6f);c.aperture.p=c.attachment;
    c.aperture.yaw=c.yaw;c.aperture.pitch=-.602f;
    if(s>=close){
        auto&cap=b.shells[0];
        auto k=newHome(s);
        float pace=ss(.038f,1.09f,measured(newHome,s));
        float facingOn=ss(close,75.903f,s);
        c.yaw=angle(c.yaw,zero+k.yaw+.028f*pace*sinf(13.38f*s)+.014f*wiggle(s,2.72f),facingOn);
        float feel=pulse(s,signal-.069f,signal+.087f,signal+.156f,signal+.274f);
        float raise=ss(rise-.033f,rise+.649f,s);
        float neck=ss(signal-.137f,peep+.229f,s);
        float offset=.017f+.11f*ss(76.562f,signal-.241f,s)+.451f*neck+.177f*raise;
        V foot=bed(cap.p+facing(c.yaw)*offset);
        c.p=bed(mix(c.p,foot,ss(close,75.929f,s)));
        c.home=0;c.attachment=cap.p;c.axis=cap.f();c.aperture=cap;
        c.feelers=max(.738f*feel,ss(signal+.217f,respond+.048f,s));
        c.eyes=ss(peep-.162f,respond+.16f,s);
        c.legs=ss(rise-.18f,rise+.458f,s);
        c.emerge=c.extension=.051f*neck+.949f*raise;
        c.withdrawal=1-c.emerge;
        c.attachment+=facing(c.yaw)*mix(.326f,.116f,raise)-cap.f()*mix(.108f,.243f,raise);
    }
    c.aim=c.p+c.f()*1.11f+Y*.434f;
}
inline Blocking pose(float s,bool quick=false){
    if(s<64.f)return queuework::core(s,quick);
    Blocking b{};
    for(int i=0;i<6;i++)b.shells[i].id=i;
    for(int i=0;i<5;i++)b.crabs[i].id=i;
    b.shells[0]=capAt(s);
    carrier(b,s,quick);guest(b,s);
    return b;
}
inline array<float,2> gait(float s){
    constexpr int hz=72,n=hz*27;
    static const auto list=[](){
       array<array<float,2>,n+1> a{};
       a[0]={shoreBlocking(64.f).crabs[0].phase,1.38f};
       auto prev=pose(64,true);
       for(int i=1;i<=n;i++){
          float s=64+i/(float)hz;
          auto b=pose(s,true);
          for(int j=0;j<2;j++){
             auto& c=b.crabs[j];auto& d=prev.crabs[j];
             float pace=len(flat(c.p-d.p))/c.D+.128f*abs(yawDelta(c.yaw,d.yaw));
             a[i][j]=a[i-1][j]+min((j?9.6f:8.f)/hz,pace/(j?.271f:.259f))*c.legs;
          }
          prev=b;
       }
       return a;
    }();
    float f=clip((s-64)*hz,0,n-.01f);int i=int(f);
    return {mix(list[i][0],list[i+1][0],fr(f)),mix(list[i][1],list[i+1][1],fr(f))};
}
}

inline Blocking giftBlock(float s){
    if(s<64.f)return shoreBlocking(s);
    using namespace gift;
    auto b=pose(s);constexpr float dt=.0113f;
    auto d=pose(s-dt,true),e=pose(s+dt,true);auto ph=gait(s);
    for(int i=0;i<2;i++){
        auto&c=b.crabs[i];auto&l=d.crabs[i];auto&r=e.crabs[i];
        if(i&&s<64+dt)l=c;
        c.velocity=flat(r.p-l.p)*(.5f/dt);
        float omega=abs(yawDelta(r.yaw,l.yaw))*(.5f/dt);
        c.walk=c.gait=ss(.042f,.711f,len(c.velocity)/c.D+.17f*omega)*c.legs;
        c.phase=ph[i];
    }
    return b;
}
// Use this trajectory throughout the optical path. The original API, cap
// and stage sources have already been read. In particular the walking feet,
// landing depressions and indirect light must see exactly the same marks.
#define block giftBlock
#include "../thief/set.h"
#undef block
#include "../run/curl.h"
