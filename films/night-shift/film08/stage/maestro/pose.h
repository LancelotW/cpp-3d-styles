#pragma once
#include "partitura.h"
namespace maestro {
constexpr V balcony{6.60f,4.35f,-8.25f};
struct Frame {
    // Landmarks for a camera at any point in the performance.
    V eye,chin,crown,shoulder,rhand,lhand,tip,ear;
    V baton,elbowR,elbowL,jointR,jointL,hip;
    Axis pelvis,coat,head,footR,footL;
    float t=0,turn=0,hips=0,yaw=0,bend=0,tilt=0;
    float look=0,up=0,blink=0,brow=0,doubt=0,disdain=0,droop=0;
    float hair=0,twirl=0,tuft=0,breath=0,shrugR=0,shrugL=0;
    float handRoll=0,open=0,spread=0,show=0,run=0,whip=0;
};
// The same last defines the silhouette and the support point for each
// rocking step. Measure the heel block and the ball of the foot separately.
inline float soleDepth(float v){
    return .010f*(1-step(.38f,.63f,v))+.009f*g(v,.392f,.108f)+.016f*step(.768f,1.f,v);
}
inline float shoeWidth(float v){
    return curve(v,{{0,.002f},{.053f,.040f},{.16f,.051f},{.45f,.054f},{.62f,.064f},
                    {.76f,.067f},{.88f,.056f},{.974f,.027f},{1,.001f}});
}
inline float support(const Axis& boot,int side) {
    float lowest=min(-.077f*boot.z.y,.005f*boot.z.y)-abs(.043f*boot.x.y);
    for(int i=0;i<=40;i++){
        float v=i/40.f;
        float z=lerp(-.085f,.203f,v),centre=.0077f*side*sinf(pi*v);
        float y=soleDepth(v)*boot.y.y+centre*boot.x.y+z*boot.z.y;
        lowest=min(lowest,y-abs(shoeWidth(v)*1.051f*boot.x.y));
    }
    return lowest;
}
inline Axis heel(float t,int side,float beat,float music) {
    float a=side>0?step(27.940f,28.540f,t):step(28.598f,29.294f,t);
    float b=side>0?step(29.390f,29.922f,t):0;
    float lift=max(0.f,sinf(a*pi)+sinf(b*pi));
    float roll=side>0?76*a+60*b:133*a;
    float bow=wave(57.1f,57.61f,58.09f,58.81f,t);
    float x=.111f*side,z=side>0?-.029f:.045f;
    V anchor=Axis(V(),roll)(x,.044f*lift,z);
    float toe=side*11+roll+side*6*lift;
    Axis boot(anchor,toe,8*lift+2.5f*music*g(sinf(beat*pi/3),.57f,.34f)*(side>0)-2.f*bow,side*lift*4);
    boot.p.y-=support(boot,side);
    return boot;
}
inline Frame pose(float t) {
    Frame m;m.t=t;
    float waltz=1-step(5.45f,5.907f,t)+wave(13.59f,13.978f,16.062f,16.417f,t)+wave(39.73f,40.f,45.58f,46.f,t);
    float fast=wave(45.69f,46.14f,53.51f,54.f,t);
    float beat=t<46?2*t:(t-46)*3;
    float cycle=beat*tau/3,accent=cosf(cycle+.15f);
    float music=waltz+.97f*fast;
    m.whip=fast;m.run=music;
    float bow=wave(57.076f,57.687f,58.090f,58.948f,t);
    float shrug=wave(10.079f,11.108f,12.519f,13.39f,t);
    float flung=wave(18.55f,19.345f,21.884f,25.453f,t);
    float brio=wave(46.55f,47.27f,47.37f,48.40f,t);
    float inhale=wave(26.981f,27.639f,27.877f,28.550f,t);
    float bored=step(66.183f,66.905f,t);
    float headTurn=curve(t,{{0,-10},{4.40f,9},{5.68f,-3},{6,-2},{10.07f,-2},{10.55f,2},{11.53f,22},{12.26f,23},
                 {13.33f,10},{13.78f,0},{16.5f,-2},{18.18f,-2},{18.354f,7},{18.502f,3},{19.26f,131},{19.473f,135},
                 {19.754f,130},{20.28f,132},{21.61f,132},{22.199f,129},{25.40f,4},
                 {26.08f,3.1f},{26.39f,.5f},{26.88f,-3.f},{27.48f,-3.f},{27.87f,1.f},
                 {28.495f,63.f},{29.391f,131.f},{30.239f,143.75f},{30.5f,143.f},{31.75f,142.62f},
                 {36.38f,142.62f},{36.66f,141.7f},{37.f,143.2f},{39.37f,139.f},{40,142},{46.49f,138},
                 {47.16f,37},{47.33f,41},{48.18f,137},{49.24f,143},{49.8f,132},{53.71f,138},
                 {54.14f,141.8f},{55.32f,142},{56.29f,138},{57.07f,141.7f},{57.66f,139.4f},{58.52f,141},{58.97f,143},
                 {59.65f,142},{60.389f,149},{64.999f,145.1f},{65.38f,145},{65.7f,135.06f},{66.26f,135},{66.77f,137.5f},{67.295f,137.5f},{67.69f,139.1f}});
    m.show=step(30.432f,30.8333f,t)*step(36.913f,36.464f,t);
    m.hips=curve(t,{{0,-3},{18,-3},{19.5f,13},{22,13},{25.4f,1},{28.03f,1},{28.61f,38},{29.338f,106},{29.96f,134},{45.f,134},{47.239f,94},{48.80f,122},{54.f,134}});
    m.turn=curve(t,{{0,-4},{2.25f,3},{5.9166f,1},{10.4f,1},{11.71f,6.8f},{13.636f,2},{16.417f,-1},
            {18.405f,-1},{19.216f,63},{19.51f,60.35f},{21.95f,59.5f},{25.67f,1},{26.91f,1},{27.918f,-2},
            {28.881f,51},{29.716f,117},{30.25f,137.5f},{31.34f,136.3f},{36.508f,136},{37.603f,139},{45.98f,135},
            {46.5f,138},{47.229f,63},{47.49f,66},{48.497f,118},{50.f,116},{53.4f,127},{54,137},{55.5f,136},
            {56.62f,139},{57.49f,140},{58.94f,137},{60.224f,142},{65.291f,141},{66.57f,136}});
    m.turn+=music*(5.81f*sinf(cycle-.79f)+fast*4.3f*sinf(cycle+.2f));
    m.yaw=headTurn+music*(5.8f*sinf(cycle-.28f)+fast*4.7f*sinf(cycle+.7f));
    m.bend=curve(t,{{0,3.2f},{5.54f,4.1f},{5.916f,1.4f},{10.81f,1.4f},{11.71f,-.9f},{13.32f,-.9f},{14,4.2f},
             {16.46f,1.f},{18.5f,1.f},{19.2f,-1.7f},{21.92f,-1.7f},{25.9f,0},{26.40f,4.6f},{26.96f,5.2f},{28.01f,-1.6f},
             {29.9f,.7f},{30.31f,-1.5f},{30.839f,1.61f},{31.67f,1.1f},{36.59f,1.1f},{37.9f,-3.f},{40.0f,2.48f},
             {46.03f,2.9f},{49.87f,4.0f},{54,-4.1f},{55.45f,-3.5f},{56.41f,0.5f},{57,0},{59.01f,-1.5f},{60.45f,-2.4f},{65.98f,-2.43f},{66.86f,3.3f}});
    m.bend+=bow*42.8f+music*(4.72f*accent+1.2f*sinf(2*cycle-.5f))+fast*3.4f*accent;
    float nod=wave(36.325f,36.597f,36.668f,37.071f,t);
    float halt=wave(26.22f,26.46f,26.526f,26.84f,t);
    float pitch=curve(t,{{0,-2},{5.8f,0},{6,.8f},{10.35f,.8f},{11.41f,3.8f},{12.92f,3.2f},{13.77f,5.f},{14,-3.f},
          {16.42f,0},{18.367f,0},{19.013f,2},{19.437f,12.36f},{19.618f,9.5f},{21.947f,9.5f},
          {25.544f,-1.f},{26.42f,-5.f},{26.59f,-5.f},{27.1f,-27.4f},{27.429f,-26.2f},{27.97f,-2.3f},
          {28.592f,1.4f},{29.782f,13.93f},{30.385f,12.7f},{30.906f,11.93f},{31.605f,14.22f},{36.21f,14.2f},
          {37.412f,14.46f},{38.50f,9.03f},{39.5f,11.9f},{40.08f,8.1f},{46.5f,11.5f},{47.19f,0.6f},{48.31f,13.9f},
          {50.2f,10.7f},{54.05f,18.06f},{55.301f,17.85f},{56.399f,11.34f},{57.051f,13.8f},{57.643f,-47.1f},
          {58.09f,-47.1f},{58.99f,11.7f},{59.39f,14.5f},{61.f,15.5f},{65.53f,15.5f},{66.16f,14.3f},{66.85f,6.05f},{67.28f,6.05f},{67.52f,4.8f}});
    pitch+=-nod*20.87f-3.1f*music*accent-2.7f*fast*cosf(cycle-.83f)-2.1f*halt;
    float bank=-4.4f*shrug-3.25f*flung+music*(3.27f*sinf(cycle-.57f))+3.79f*bored+1.49f*g(t,28.624f,.46f);
    float cant=-5.3f*shrug-3.43f*flung+1.7f*nod+2.34f*m.show+3.4f*bored+music*3.82f*sinf(cycle-.21f)-3.9f*brio;
    m.tilt=bank;
    m.breath=.014f*inhale+.009f*wave(13.43f,13.75f,13.78f,14.03f,t)+.012f*wave(36.85f,37.49f,37.77f,38.31f,t);
    m.shrugR=.054f*shrug+.024f*flung+.012f*halt-.024f*bored+.017f*music*sinf(cycle-1.33f);
    m.shrugL=-.013f*shrug-.013f*flung+.005f*m.show-.011f*bored-.011f*music*sinf(cycle-1.41f);
    m.footR=heel(t,1,beat,music);m.footL=heel(t,-1,beat,music);
    V base=(m.footR.p+m.footL.p)*.5f;
    V lean=polar(m.hips+90)*(music*.033f*sinf(cycle-1.46f)-.025f*shrug-.04f*g(t,28.19f,.27f)+.046f*g(t,28.921f,.38f)-.016f*g(t,29.671f,.26f));
    m.hip=V(base.x,.882f,base.z)+lean+Y*(-music*.015f*accent-.015f*bow-.009f*g(t,29.6f,.32f))-polar(m.hips)*(.068f*bow);
    m.pelvis=Axis(m.hip,m.hips,-m.bend*.14f,bank*.25f);
    m.coat=Axis(m.hip,m.turn,-m.bend,bank);
    m.shoulder=m.coat(0,.477f+m.breath,.013f);
    m.jointR=m.shoulder+m.coat.orient({.203f,m.shrugR,-.011f});
    m.jointL=m.shoulder+m.coat.orient({-.203f,m.shrugL,-.011f});
    Axis head(V(),m.yaw,pitch,cant);
    V neck=m.shoulder+m.coat.orient({-.006f,.131f,.014f})+Y*((m.shrugL+m.shrugR)*.14f);
    m.head=head.at(neck+head.orient({.003f,.129f,.029f}));
    m.eye=m.head(0,0,.108f);m.chin=m.head(.002f,-.171f,.082f);
    m.crown=m.head(0,.199f,-.034f);m.ear=m.head(.151f,-.026f,-.014f);
    Gesture h=score(t);m.handRoll=h.roll;m.open=h.open;m.spread=h.spread;
    m.rhand=m.shoulder+m.coat.orient(h.r);
    m.lhand=m.shoulder+m.coat.orient(h.l);
    m.rhand=m.jointR+limit(m.rhand-m.jointR,.650f);
    m.lhand=m.jointL+limit(m.lhand-m.jointL,.632f);
    m.baton=unit(m.coat.orient(polar(h.az,h.el)));
    m.baton=unit(mix(m.baton,unit(balcony-m.rhand),m.show));
    m.tip=m.rhand+m.baton*.461f;
    V down=m.coat.orient({0,-1,-.22f});
    V pr=unit(down+m.coat.x*(.71f+.29f*shrug)),pl=unit(down-m.coat.x*(.81f+.41f*m.show));
    m.elbowR=iq(m.jointR,m.rhand,pr,.302f,.375f);
    m.elbowL=iq(m.jointL,m.lhand,pl,.304f,.330f);
    // The eye moves first. The lids, shoulder girdle and finally the hair
    // catch up in separate exposures, with only one movement at a time.
    m.look=curve(t,{{0,-.13f},{5.9f,.02f},{10.27f,.03f},{10.44f,.83f},{11.7f,.5f},{13.34f,0},
          {18.00f,.07f},{18.23f,.99f},{19.14f,.88f},{19.39f,.37f},{20.26f,.30f},{25.56f,.02f},
          {26.41f,.08f},{26.68f,-.24f},{27.577f,-.21f},{27.74f,.85f},{28.95f,.87f},{29.83f,.10f},{30.74f,.02f},
          {36.91f,.04f},{46.39f,.04f},{46.614f,-.57f},{47.19f,-.39f},{47.5f,.97f},{48.51f,.18f},
          {54,.02f},{60.05f,-.02f},{65.08f,-.01f},{65.241f,-.89f},{65.758f,-.094f},{67.03f,-.21f},{67.334f,-.16f},{67.51f,-.085f}});
    m.up=curve(t,{{0,0},{10.2f,0},{11.5f,.83f},{13.34f,0},{18.2f,0},{18.42f,.83f},{19.54f,.15f},
         {26.32f,0},{26.674f,-.79f},{27.499f,-.72f},{27.75f,.80f},{29.872f,.14f},{36.39f,.1f},{36.61f,.81f},{37.1f,.12f},
         {46.41f,.08f},{47.05f,-.16f},{47.63f,.75f},{48.41f,.12f},{57.14f,.11f},{57.53f,-.58f},{58.76f,.12f},{66.28f,.05f},{66.64f,.68f}});
    m.brow=curve(t,{{0,.08f},{10.19f,.07f},{10.6f,.34f},{12.5f,.41f},{13.5f,.04f},{18.172f,.13f},{18.345f,.52f},
      {19.31f,.55f},{19.552f,.96f},{20.941f,.96f},{22,.79f},{26,.31f},{26.485f,.52f},{27.327f,-.22f},{27.846f,.41f},
      {29.31f,.28f},{30.548f,.21f},{30.924f,.83f},{31.438f,1},{36.231f,.98f},{36.579f,.085f},{37.1f,.33f},
      {39.441f,.22f},{46,.33f},{48.725f,.65f},{54.1f,.37f},{55.2f,.11f},{56.51f,.38f},{57.34f,.08f},{59.44f,.19f},
      {65.1f,.2f},{65.35f,.75f},{66.20f,.76f},{66.72f,-.24f},{67.215f,-.24f},{67.333f,.044f},{67.64f,-.018f}});
    m.doubt=wave(18.435f,19.362f,24.f,25.99f,t)+.61f*wave(26.26f,26.421f,27.21f,27.741f,t);
    m.disdain=clamp(.18f+.68f*m.doubt+.37f*shrug+.29f*halt+.39f*bored-.26f*m.show-.24f*fast);
    m.droop=clamp(.17f+.39f*m.doubt+.22f*g(t,27.3f,.42f)+.41f*bored-.13f*m.show-.12f*fast);
    m.blink=max({g(t,2.834f,.059f),g(t,13.42f,.052f),g(t,18.755f,.054f),g(t,27.580f,.068f),
                g(t,29.08f,.049f),g(t,36.66f,.060f),g(t,47.08f,.040f),g(t,57.833f,.38f),g(t,66.5f,.115f)});
    m.tuft=curve(t,{{0,0},{10.25f,0},{10.591f,1},{10.811f,.75f},{11.43f,.87f},{12.49f,.84f},{13.55f,.21f},{14,0}})+.33f*flung;
    m.hair=music*(.55f*sinf(cycle-1.14f)+.24f*sinf(2*cycle-.41f))+.58f*g(t,19.19f,.24f)-.18f*g(t,19.505f,.19f)
         +.48f*g(t,28.81f,.51f)+.36f*g(t,29.41f,.31f)+.31f*nod-.22f*g(t,36.97f,.15f)+.44f*g(t,57.54f,.26f)-.24f*g(t,58.681f,.31f);
    m.twirl=step(46.103f,47.164f,t)*step(56.39f,55.29f,t);
    if(t>5.87f&&t<6.74f)m.hair+=.53f*cosf((t-5.87f)*22)*expf(-(t-5.87f)*5.12f);
    return m;
}
} // namespace maestro
