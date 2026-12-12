#pragma once
#include "march.h"

namespace father {
struct Arm {
    V shoulder,elbow,wrist,grip,centre;
    V across,inner,forth;
    float hold=1,shrug=0,wrap=0,squeeze=0,pinch=0,smart=0;
    float spread=0,soft=0,lag=0,cradle=0,press=0;
    bool bare=false;
    V P(float x,float y,float z)const{return centre+across*x+inner*y+forth*z;}
};
struct Frame {
    Shot shot;
    float t,time;                          // frame and exposure clocks
    Axis space,pelvis,coat,head;
    V shoulder,eye,mouth,chin,crown,sight;
    Sole feet[2];
    Arm arms[2];
    hug::Chart h;
    bool ceremony=false,swim=false,wet=false;
    float strap=0,salute=0,terror=0,inhale=0,hug=0,clasp=0,point=0,sink=0;
    float breath=0,twist=0,bank=0;
    float look=0,up=0,range=24.f,blink=0,lid=0,brows[2]={},focus=0;
    float fret=0,smile=0,parted=0,kiss=0,puff=0,calm=0,exhausted=0;
    float hair=0,toss=0,loose=0,wind=0,sweat=0,shock=0;
    float spread=0,wrap=0,gather=0,carry=0;
    float run=0,walk=0,pulse=0,swing=0;
    const Arm& hand(int side)const{return arms[side>0];}
    const Sole& foot(int side)const{return feet[side>0];}
};
inline V purse(float amount){return V(-.00064f,-.07143f+.00191f*amount,.09434f+.0127f*amount);}
inline V browContact(){return V(-.061f,.060f,.082f);}
inline float blinkAt(float t,float at,float a=.062f,float b=.087f){
    return wave(at-a,at-.008f,at+.012f,at+b,t);
}
inline void gaze(Frame& p,V target,float weight=1) {
    V ray=unit(p.head.rel(target)-Z*.096f);
    if(weight>.01f)p.range=lerp(p.range,max(.212f,len(p.head.rel(target)-Z*.072f)),weight);
    p.look=lerp(p.look,clamp(horiz(ray)/26.f,-1.f,1.f),weight);
    p.up=lerp(p.up,clamp(elev(ray)/24.f,-1.f,1.f),weight);
}
inline void faceAtHome(Frame& p,float t){
    auto& h=p.h;float u=t-h.kiss;bool blue=h.child==2;
    float arrive=blue?wave(-3.74f,-3.38f,-3.30f,-2.42f,u):0;
    float knock=blue?g(u,-.63f,.19f):0;
    float mopped=blue?step(89.62f,90.69f,t):0;
    float soften=step(-1.17f,-.36f,u);
    float close=wave(-.312f,-.108f,.285f,.59f,u);
    float tired=blue?wave(89.353f,89.635f,91.10f,91.751f,t):0;
    // The eyes return to Milo before the rest of the face lets go.
    float recognition=wave(91.31f,91.736f,91.99f,92.516f,t);
    p.calm=step(91.794f,92.641f,t);
    p.blink=max({close,tired,blinkAt(u,-2.418f),blinkAt(u,.909f),blue?blinkAt(t,88.06f):0.f});
    p.lid=.219f+.21f*soften+.24f*blue-.26f*knock-.30f*arrive+.075f*mopped-.281f*recognition;
    p.brows[0]=.005f+.34f*g(u,-2.05f,.37f)+.49f*arrive+.32f*knock+.13f*h.look-.29f*tired;
    p.brows[1]=.12f+.38f*g(u,-2.18f,.42f)+.32f*arrive+.28f*knock+.31f*h.look-.41f*tired;
    p.brows[0]+=.158f*recognition-.077f*p.calm;
    p.brows[1]+=.065f*recognition-.204f*p.calm;
    p.fret=.13f+.33f*blue-.16f*soften-.23f*mopped-.071f*p.calm;
    p.kiss=wave(-.536f,-.087f,.295f,.58f,u);
    p.smile=.11f+.27f*g(u,-1.6f,.88f)+.40f*step(.365f,.948f,u)-.17f*h.look+.39f*p.calm;
    p.sweat=blue?1:0;
    p.loose=p.sweat*(.91f+.09f*arrive);
    p.exhausted=blue?(1-.51f*mopped-.218f*p.calm):0;
    p.parted=p.exhausted*clamp(.37f+.45f*p.puff+.25f*arrive-.34f*step(89.45f,90.8f,t))*(1-p.kiss);
    p.focus=.3f+.47f*soften;
    p.hair=.28f*g(u,-.12f,.31f)-.15f*g(u,.36f,.27f)+.72f*knock+.31f*arrive+.07f*p.puff;
    p.toss=.55f*knock-.35f*g(u,-.34f,.18f)*blue-.18f*arrive+.08f*p.puff;
    p.look=0;p.up=-.17f;
    // He finds his mark just off the centre of the crown.
    // His eyes go back to it as he lets the girls out of the embrace.
    float back=!blue?.89f*step(.31f,1.17f,u):0;
    gaze(p,mix(h.capCentre,h.cap,.63f)+V{.004f,0,-.044f},1-step(-1.01f,-.34f,u)+back);
    gaze(p,h.capCentre+V{.002f,.002f,-.097f},h.look);
    p.range=lerp(.83f,.249f,step(-2.23f,-.61f,u));
    p.look-=.41f*wave(88.61f,88.94f,89.09f,89.44f,t);
    p.up+=.84f*wave(89.02f,89.30f,89.43f,89.69f,t);
}
inline void atHome(Frame& p) {
    auto& h=p.h;bool blue=h.child==2;float s=h.u,t=p.t;
    float bow=step(-1.49f,-.061f,s)*(1-(blue?0.f:1.f)*step(.34f,1.663f,s));
    float wait=blue?wave(-3.81f,-3.61f,-3.30f,-2.34f,s):0;
    float shake=blue?g(s,-.651f,.204f)-.43f*g(s,-.238f,.196f):0;
    float laden=blue?step(87.42f,88.44f,t):0;
    float wiped=step(89.62f,90.69f,t);
    float settle=step(91.70f,92.61f,t);
    // Quick, asymmetrical breaths after the race. The child rests against
    // the same ribs, so the collar rises much more than either hand does.
    float breath=.16f*sinf(2.1f*s-.5f);
    if(blue){
        float pant=0;
        for(float at:{80.82f,82.01f,83.12f,84.68f,85.89f,87.11f,88.43f,90.14f}){
            float amp=1-.61f*step(86.78f,90.07f,at);
            pant+=amp*wave(at,at+.28f,at+.35f,at+.86f,t);
        }
        breath=(1-.39f*wiped)*(1.34f*pant-.37f+.12f*sinf(3.78f*t));
        breath+=.722f*wave(90.87f,91.48f,91.91f,92.72f,t)-.158f*settle;
    }
    p.puff=breath;
    p.breath=(.011f*breath+.007f*g(s,-2.05f,.25f)-.005f*bow)*(1-.85f*h.wet);
    p.spread=h.open;p.wrap=h.wrap;
    float lift=wave(-2.74f,-2.075f,-1.90f,-1.48f,s);
    p.arms[0].shrug=.018f*lift-.017f*shake-.018f*wait+.008f*blue*breath-.008f*settle;
    p.arms[1].shrug=.025f*lift+.019f*shake+.009f*wait+.010f*blue*breath-.004f*settle;
    p.bank=-6.8f*wait+9.f*shake+1.5f*bow-.79f*lift+1.8f*laden;
    float tilt=2.8f+1.3f*wait+.82f*lift+.87f*breath;
    float yaw=1.22f+3.6f*wait-5.f*shake;
    // Derive the spine from the cap. A longer child meets the father's
    // torso high up. The smallest gets a full change of supporting leg.
    float cq=lerp(4.f,blue?19.f:14.f,bow)+2.6f*shake;
    float cast=-(7.54f+4.62f*h.child)-5.4f*g(s,-1.66f,.65f);
    float release=step(.21f,.722f,s);
    float about=step(88.87f,89.624f,t)-step(90.63f,91.66f,t);
    float headPitch=lerp(cast,-47.23f-h.child*1.47f,bow)+wait*3.39f+.8f*breath+3.31f*shake;
    headPitch=lerp(headPitch,-12.04f-5.88f*about-2.31f*settle+1.51f*breath,h.look);
    float headYaw=lerp(1.7f-1.31f*lift+4.2f*wait,6.3f+1.29f*h.child,bow)-5.11f*shake;
    headYaw=lerp(headYaw,-3.6f-5.6f*about+1.7f*settle,h.look);
    float roll=lerp(-.5f-7.2f*wait+1.8f*lift,3.1f+1.69f*h.child,bow)+7.f*shake;
    roll=lerp(roll,3.11f+3.75f*about+2.2f*settle,h.look);
    Axis head(V(),headYaw,headPitch,roll);
    V base{.012f*lift-.051f*wait+.031f*shake,.949f-.025f*wait-.009f*lift,-.008f};
    Axis initial(base,yaw,-tilt,p.bank);
    V freeEye=initial(-.003f,.635f+p.breath,.029f)+head.orient({.001f,.121f,.025f});
    // The lips meet the rounded top off its centre, just towards the
    // camera. A two millimetre compression lands on the kiss exposure.
    float kiss=wave(-.536f,-.087f,.295f,.58f,s);
    V contact=h.cap+V{.026f,-.0015f-.0022f*h.press,-.006f};
    V kissEye=contact-head.orient(purse(kiss));
    kissEye+=V{-.008f,.031f,-.014f}*release;
    kissEye+=V{.058f,-.012f,-.013f}*shake;
    V goal=mix(freeEye,kissEye,bow);
    // His elder daughter's crown is 100 mm higher. Keep the chin a
    // little above it until the pursed lip can meet it as softly.
    if(!h.child)goal.y+=.0167f*g(s,-.569f,.334f)*step(-.061f,-.384f,s);
    if(blue){
        // From the embrace into a held two-shot. The upper face turns
        // into the small corner only on the last metre of its journey.
        V resting(-.008f+.005f*breath,1.2685f+.0108f*breath-.013f*settle,.079f+.015f*settle);
        V dab=V(-.061f,1.302f,.182f)-head.orient(browContact());
        resting=mix(resting,dab,about);
        goal=mix(goal,resting,h.look);
    }
    // Tilt the ribs independently, then solve backwards from the neck.
    // The shoulders and coat stay attached even through the sudden bump.
    float bend=lerp(tilt,cq,bow)+.93f*shake;
    bend=lerp(bend,17.25f+2.48f*about+1.65f*settle,h.look);
    Axis coat(V(),yaw,-bend,p.bank);
    V hip=goal-coat.orient({-.003f,.635f+p.breath,.029f})-head.orient({.001f,.121f,.025f});
    // Share a small forward extension between neck and clavicles. The
    // larger children's feet stay planted under the adult throughout.
    hip.z-=bow*(1-h.look)*(.056f-.004f*h.child);
    float high=max(0.f,hip.y-.956f);
    hip.y-=high;
    p.breath+=min(.016f,high*.47f);
    p.coat=coat.at(hip);p.head=head.at(goal);
    p.pelvis=Axis(hip,-1.9f+2.34f*shake,-bend*.21f,p.bank*.37f);
    p.shoulder=p.coat(0,.527f+p.breath,.015f);
    faceAtHome(p,t);
}
inline void inTransit(Frame& p,const Cue& c){
    float t=p.t,q=p.time; Cadence beat(t);
    bool early=t<40;
    p.run=beat.run;p.walk=beat.walk;p.pulse=beat.cycle;p.swing=beat.drive;
    float walk=p.walk,run=p.run,brake=beat.brake;
    float effort=walk+run;
    float load=wave(57.08f,57.482f,57.586f,57.969f,t);
    float pull=wave(63.405f,63.591f,63.641f,63.960f,t);
    float nod=wave(44.157f,44.42f,44.48f,44.76f,t)+wave(44.964f,45.26f,45.32f,45.63f,t);
    float wilting=wave(54.609f,55.363f,56.54f,57.08f,t);
    float inhale=wave(55.22f,55.79f,56.02f,56.47f,t)+.40f*wave(56.99f,57.369f,57.447f,57.798f,t);
    float notice=wave(60.288f,60.53f,61.20f,63.62f,t);
    float stand=wave(60.879f,61.215f,63.33f,63.71f,t);
    float then=wave(73.28f,73.731f,74.051f,74.633f,t);
    p.shock=g(t,60.455f,.158f);
    float offered=wave(43.312f,44.061f,54.77f,55.553f,q);
    p.spread=early?.064f:.32f+.67f*offered;
    p.gather=early?0.f:step(56.78f,57.384f,q);
    p.carry=step(57.28f,57.768f,q);
    p.puff=effort*(.52f*sin(7.63f*t)-.38f*cosf(5.26f*t))+.42f*stand*sinf(8.41f*t);
    p.breath=.013f*inhale+.0033f*cosf(2.85f*t)+.004f*p.puff-.005f*wilting+.002f*offered+.006f*stand;
    float heading=0;
    if(t<58.1f)heading=-90*step(57.27f,58.07f,q);
    float s=beat.drive,r=beat.up;
    float torso=early?-19.f:curve(q,{{42,-22},{44.51f,-35},{54.41f,-35},{55.78f,-38},{56.655f,-31},
        {57.31f,-38},{57.819f,-88},{58.08f,-90}});
    if(q<58.1f)torso-=heading;else torso=0;
    float hips=early?-8.f:curve(q,{{42,-11},{54.41f,-12},{56.76f,-11},{57.479f,-32},{58.04f,-90}});
    if(q<58.1f)hips-=heading;else hips=0;
    hips-=effort*(walk?10.61f:7.2f)*cosf(beat.cycle-.27f)+7.6f*notice;
    torso+=effort*(walk?16.84f:18.5f)*cosf(beat.cycle+.09f)-15.3f*notice+3.2f*then;
    p.twist=torso-hips;
    float bend=1.9f+2.22f*wilting-2.31f*inhale+14.4f*load+16.88f*run+1.59f*walk
             -18.3f*brake-3.54f*stand+2.1f*pull;
    bend+=effort*(1.43f*cosf(2*beat.cycle-.78f)-.61f*sinf(beat.cycle+.1f));
    p.bank=.85f-1.5f*offered-2.1f*wilting-.41f*inhale+5.2f*load-3.82f*brake+
           effort*((5.32f+1.19f*walk)*sinf(beat.cycle-.3f)+1.19f*cosf(2*beat.cycle-.24f))+6.4f*then;
    V hip{-.014f*wilting+.026f*load+effort*.023f*r-.036f*then,
      .949f-.022f*load-.052f*brake-.035f*run-.002f*walk-
          .035f*run*sinf(beat.cycle*2+.075f)+.010f*walk*beat.beat,
          -.008f+.027f*load+.031f*run+.006f*walk-.045f*brake-.017f*stand};
    p.pelvis=Axis(hip,hips,-.17f*bend,.22f*p.bank+3.1f*walk*s);
    p.coat=Axis(hip,torso,-bend,p.bank);
    p.shoulder=p.coat(0,.527f+p.breath,.015f);
    for(int side:{-1,1}){
        float a=side;
        p.arms[side>0].shrug=.016f*offered-.014f*wilting+.015f*inhale+
          (.018f-.007f*a)*p.shock+.026f*pull+.012f*effort*sinf(beat.cycle+.73f)*a;
    }
    // Eye, then chin, then the rest of him. A look at the empty platform,
    // a very long look down the ladder, and a glance across to the camera.
    float yaw=curve(q,{{0,-53},{43.69f,-52.34f},{44.71f,-54.48f},{45.48f,-52.2f},
       {54.32f,-52.16f},{54.93f,-54.61f},{55.41f,-55.59f},{56.028f,-64.33f},
       {56.254f,-66.03f},{56.786f,-78.37f},{57.191f,-79.22f},{57.50f,-80.94f},{57.84f,-84.f},{58.07f,-90}});
    if(q<58.1f)yaw-=heading;else yaw=0;
    float pitch=curve(q,{{0,14},{43.75f,14.65f},{45.61f,15.70f},{54.55f,15.18f},{55.125f,13.68f},
       {55.52f,14.36f},{56.078f,-31.71f},{56.327f,-32.09f},{56.889f,-2.05f},{57.34f,2.71f},
       {57.71f,-4.96f},{58.24f,-.23f}});
    yaw-=notice*34.f+brake*4.8f;
    yaw+=effort*(2.92f*cosf(beat.cycle-.85f)-1.13f*sinf(2*beat.cycle-.94f))+then*45.5f;
    pitch+=-8.74f*nod+5.62f*brake+2.84f*stand-2.8f*pull+1.4f*walk+then*28.75f
             +effort*(1.7f*cosf(beat.cycle*2-.88f)+.89f*sinf(beat.cycle-.15f));
    float roll=.7f+.27f*p.bank+3.8f*wilting+2.61f*notice-3.4f*inhale+2.68f*walk*r;
    Axis head(V(),yaw,pitch,roll);
    V eyes=p.coat(-.003f,.635f+p.breath,.029f)+head.orient({.001f,.121f,.025f});
    eyes+=Z*(.027f*walk+.021f*run-.008f*stand);
    p.head=head.at(eyes);
    p.focus=.21f+.40f*wilting-.09f*effort;
    p.blink=max({blinkAt(t,44.831f),blinkAt(t,54.857f,.078f,.10f),blinkAt(t,56.442f),
        blinkAt(t,57.447f),blinkAt(t,60.364f),blinkAt(t,61.062f),blinkAt(t,63.596f),
        blinkAt(t,65.562f),blinkAt(t,70.144f),blinkAt(t,74.24f),blinkAt(t,76.668f)});
    float expectation=wave(43.53f,44.283f,54.446f,55.006f,t);
    float thought=wave(55.281f,55.678f,56.453f,56.842f,t);
    float gotIt=wave(56.491f,56.739f,57.119f,57.442f,t);
    p.brows[0]=.08f+.47f*expectation-.12f*wilting+.34f*thought+.44f*gotIt+.45f*p.shock-.14f*walk;
    p.brows[1]=.12f+.52f*expectation-.14f*wilting-.06f*thought+.21f*gotIt+.49f*p.shock-.11f*walk;
    p.lid=.347f+.238f*wilting-.21f*gotIt-.14f*p.shock+.08f*walk+.10f*stand;
    p.fret=.11f+.16f*thought+.44f*effort+.36f*brake+.13f*stand+.16f*inhale;
    p.smile=.694f*wave(43.19f,43.74f,54.987f,55.401f,t)+.17f*nod+.111f*gotIt;
    p.parted=.07f*gotIt+.381f*inhale+.094f*wave(56.02f,56.23f,56.394f,56.52f,t)+.35f*p.shock+run*(.15f+.11f*sin(15.24f*t))
        +walk*clamp((t-67)*.031f)*(.61f+.38f*p.puff);
    p.sweat=step(63.68f,76.16f,t);
    p.loose=step(58.514f,61.19f,q)*.22f+.70f*step(63.505f,74.19f,q);
    p.exhausted=.23f*run+.51f*walk+.33f*stand;
    p.hair=effort*(.63f*sinf(2*beat.cycle-1.03f)+.22f*cosf(beat.cycle-.57f))+
        .25f*nod+.26f*g(t,57.69f,.15f)-.71f*g(t,60.501f,.172f)+.33f*g(t,60.763f,.155f);
    p.toss=effort*.61f*sinf(beat.cycle-.94f)-.21f*thought+.32f*brake;
    p.wind=effort+.12f*offered+.12f*stand;
    if(t<57.99f){
        float eyePan=curve(t,{{0,-66.3f},{54.645f,-66.3f},{54.82f,-71.4f},{55.44f,-71.2f},
            {55.66f,-71.36f},{56.293f,-71.3f},{56.487f,-30.52f},{57.062f,-29.52f},{57.241f,-72.f},
            {57.551f,-88.f},{57.9f,-90}});
        float eyeTilt=curve(t,{{0,23.54f},{54.69f,23.54f},{54.89f,19.22f},{55.438f,19.23f},
             {55.68f,-3.82f},{56.34f,-3.82f},{56.523f,-2.29f},{57.137f,-2.29f},{57.269f,-.57f},{57.68f,.2f}});
        p.range=lerp(24.f,2.81f,wave(56.303f,56.524f,57.093f,57.263f,t));
        p.look=clamp((eyePan-heading-yaw)/26,-1,1);p.up=clamp((eyeTilt-pitch)/24,-1,1);
    }else{
        float guard=wave(60.273f,60.405f,61.396f,63.577f,t);
        p.range=lerp(20.f,2.05f,guard);
        p.look=clamp((-46.7f*guard+57.9f*then-yaw)/26.f,-1,1);
        p.up=clamp((-4.8f*guard+then*32.1f-pitch-2)/24.f,-1,1);
    }
}

// The towel's upper selvedge is also the rail along which his grip slips.
// Contact migrates from the corner in the open pose towards the shoulder
// as he folds the spare fabric behind each child.
inline float gripStation(const Frame& f,int side){
    if(!f.ceremony)return .887f;
    float w=side>0?f.h.farWing:f.h.nearWing;
    float station=f.h.child==2?(side>0?.438f:.569f):(side>0?.635f:.628f);
    return lerp(.887f,station,step(.18f,1.f,w));
}
inline V openingPin(const Frame& f,int side) {
    float s=side;
    float open=f.spread;
    float snap=f.ceremony?g(f.h.u,-2.049f,.131f):g(f.t,44.485f,.169f);
    float width=.162f+.467f*open+.017f*snap;
    float y=.316f+.122f*open+.033f*snap;
    float z=.338f+.041f*open-.046f*snap;
    if(f.ceremony){
        float j=f.h.child;
        y-=.022f*j+.071f*step(-2.06f,-1.226f,f.h.u);
        if(j==2)y-=.043f*g(f.h.u,-3.2f,.578f)*(s+.67f);
        y+=.014f*s+.011f*f.puff;
    }else{
        y+=.027f*s-.143f*wave(54.79f,55.447f,56.81f,57.37f,f.t);
        z-=.054f*step(54.68f,55.29f,f.t);
    }
    V g=f.coat(s*width,y,z);
    if(!f.ceremony){
        V bunch=f.coat(.182f+.054f*s,.217f+.012f*s,.304f+.011f*s);
        g=mix(g,bunch,f.gather);
    }
    return g;
}
inline float angleOfFold(const Frame& f,int side){
    if(f.h.child==2)return side>0?5.317f:4.21f;
    return (side>0?3.71f:3.89f)+.14f*f.h.child;
}
inline V curvedEdge(const Frame& f,int side,float u,float v) {
    auto& h=f.h;float s=side;
    bool far=side>0;
    float layer=far?0.f:step(.01f,.23f,u);
    float width=h.width*.5f+.017f+(.008f+.007f*v)*layer;
    width+=.010f*g(v,.32f,.19f)+.006f*step(.5f,0,v);
    float depth=.128f-.006f*h.child+.019f*layer;
    float a=angleOfFold(f,side)*u;
    float ca=cosf(a),sa=sinf(a);
    auto cowl=[&](float a,float u){
        return .032f+.044f*sq(sinf(a))+.011f*cosf(a)-.011f*layer-
                    .029f*step(.72f,1.f,u)+.006f*sinf(3.57f*a)*s;
    };
    float y=cowl(a,u);
    V point=h.shoulder+V{s*width*sa,y,-depth*ca};
    // The very end of the flap remains on the near shoulder. When the
    // child lifts it, the displacement dies away on a bias through cloth.
    if(far&&h.child==2){
        V tip=h.shoulder+V{width*sinf(angleOfFold(f,1)),cowl(angleOfFold(f,1),1),-depth*cosf(angleOfFold(f,1))};
        float influence=step(.699f,1.f,u)*step(.36f,0.f,v);
        point+=(h.corner-tip)*influence;
        float tent=clamp(1.f-1.38f*(1-u)-1.53f*v);
        float draw=step(.49f,1.f,tent);
        point+=(h.pinch-h.corner)*draw;
        point+=V{-.051f,.003f,-.027f}*(h.lift*sinf(draw*pi));
    }
    return point;
}
inline V edgeOfTowel(const Frame& f,int side,float u,float v=0) {
    V pin=openingPin(f,side);
    V seam=(pin+openingPin(f,-side))*.5f;
    float d=clamp(u/.887f,0,1.2f);
    float span=1.f-clamp(d);
    V q=mix(seam,pin,d);
    float open=f.spread;
    q.y-=span*(2.f-span)*lerp(.133f,.049f,open);
    q+=f.coat.z*((.029f-.096f*open)*(1-d*d));
    if(f.ceremony){
        float w=side>0?f.h.farWing:f.h.nearWing;
        float centre=f.h.wrap;
        float pull=lerp(centre,w,step(0,.34f,u));
        V end=curvedEdge(f,side,u,v);
        // Centre rests on the chest, ends accelerate out round the back.
        // Give the far fold a lead so the two palms never collide.
        float strength=4*pull*(1-pull)*step(.08f,.86f,u);
        V from=q;
        q=mix(q,end,pull);
        q.z+=strength*(.138f+.107f*step(.56f,.98f,u));
        q.x+=strength*(side*.036f)*(1-step(.55f,1.f,u));
        q.y+=.032f*strength;
        if(u>.267f&&pull>.001f&&pull<1.f){
            // The tips travel the long way round a shoulder. A straight
            // chord here would briefly run through Milo's raised elbow.
            V o=f.h.shoulder,a=from-o,b=end-o;
            float rx=.5f*f.h.width+.019f,rz=.146f-.007f*f.h.child;
            float aa=atan2f(side*a.x/rx,-a.z/rz);
            float ab=atan2f(side*b.x/rx,-b.z/rz);
            if(ab<0)ab+=tau;
            float ra=sqrtf(sq(a.x/rx)+sq(a.z/rz)),rb=sqrtf(sq(b.x/rx)+sq(b.z/rz));
            float r=lerp(ra,rb,pull+.34f*pull*(1-pull))+.114f*sinf(pi*pull);
            float angle=lerp(aa,ab,pull);
            float sweep=step(.267f,.624f,u)*step(.003f,.238f,pull);
            q.x=lerp(q.x,o.x+side*rx*r*sinf(angle),sweep);
            q.z=lerp(q.z,o.z-rz*r*cosf(angle),sweep);
        }
    }
    return q;
}
inline void poseArm(Frame& f,int side){
    bool right=side>0;float s=side;
    Arm& a=f.arms[right];
    a.shoulder=f.shoulder+f.coat.orient({s*.205f,a.shrug-.019f,-.010f});
    float w=f.ceremony?(right?f.h.farWing:f.h.nearWing):0;
    float slide=gripStation(f,side);
    V front=unit(mix(f.coat.z+f.coat.x*(s*(.12f+.38f*f.spread)),Z*.24f-X*(.95f*s),w));
    V inward=normalTo(-Y-Z*(.91f*w)-X*(.16f*s),front);
    V g=edgeOfTowel(f,side,slide);
    V wrist=g-front*.111f-inward*.033f;
    V pole=f.coat.orient({s*(.80f+1.67f*w),-.97f-.27f*f.spread,-.36f});
    V elbow=solve(a.shoulder,wrist,pole,.321f,.292f);
    if(!f.ceremony){
        float v=f.run+f.walk;
        float br=wave(60.295f,60.482f,60.573f,61.04f,f.t);
        float prime=wave(63.426f,63.586f,63.614f,63.805f,f.t);
        float inwardAngle=s*cosf(f.pulse-.071f);
        // A long, loose sagittal swing on the run. On the whistle he
        // checks his stride with both palms. The resumption is a pair
        // of sharply raised elbows, then a rigorously square piston.
        float alpha=-9.f-(51.f*f.run+41.5f*f.walk)*inwardAngle-6.1f*f.run-2.7f*f.walk;
        float beta=14.f+v*(alpha+87.f)+v*5.6f*sinf(2*f.pulse-.81f);
        alpha=lerp(alpha,-24.f+19.f*s,br);
        beta=lerp(beta,83.5f+11.f*s,br);
        alpha=lerp(alpha,-60.f+5.5f*s,prime);
        beta=lerp(beta,65.8f-1.2f*s,prime);
        float cross=.211f+.067f*v+.14f*prime;
        V arm=unit(f.coat.orient({s*cross,-cosf(alpha*deg),sinf(alpha*deg)}));
        V fore=unit(f.coat.orient({(right?.065f:.103f)-.136f*prime*s,-cosf(beta*deg),sinf(beta*deg)}));
        // The right hand must keep the folded towel outside the thigh
        // and the elbow. The unladen left may cross in front of his tie.
        if(right){
            float yaw=horiz(f.coat.z);
            arm=spin(arm,Y,-.66f*yaw);
            fore=spin(fore,Y,-.93f*yaw);
        }
        V armElbow=a.shoulder+arm*.327f;
        V armWrist=armElbow+fore*.292f;
        V toward=unit(fore+f.coat.z*.115f-f.coat.x*(.057f*s));
        V curl=normalTo(f.coat.orient({-s*.87f,-.20f,.014f}),toward);
        float take=f.carry;
        if(take>0) {
            wrist=mix(wrist,armWrist,take);
            front=unit(mix(front,toward,take));
            inward=normalTo(mix(inward,curl,take),front);
            pole=mix(pole,armElbow-mix(wrist,a.shoulder,.5f),take);
            elbow=solve(a.shoulder,wrist,pole,.321f+.006f*take,.292f);
            g=wrist+front*.111f+inward*.033f;
        }
        if(!right)a.hold=1-.61f*wave(57.29f,57.521f,57.784f,58.12f,f.t)
                              -.44f*wave(60.351f,60.65f,63.224f,63.657f,f.t);
    }else{
        a.hold=1-w*(right?.714f:.577f);
        if(f.h.child==2)a.hold=clamp(a.hold-(right?.12f:.21f)*f.h.look);
    }
    // Relax the elbow with a small slip in the material rather than
    // pulling the forearm away from the cuff.
    float reach=len(wrist-a.shoulder);
    if(reach>.622f){
        V correction=(wrist-a.shoulder)*(.622f/reach-1);
        wrist+=correction;g+=correction;
        elbow=solve(a.shoulder,wrist,pole,.327f,.297f);
    }
    a.grip=g;a.elbow=elbow;a.wrist=wrist;
    a.inner=inward;a.forth=front;a.across=unit(cross(front,inward))*s;
    a.centre=wrist+front*.052f;
}
} // namespace father
#include "armature.h"
namespace father {
inline Frame pose(const Cue& c){
    Frame f{};f.shot=c.shot;f.t=c.t;
    if(bathing(c.shot)){swimPose(f,c);return f;}
    bool race=c.t>=57.25f&&c.t<73;
    f.ceremony=c.shot==ROSSO||c.shot==ORO;
    f.time=(race||c.shot==READY||c.shot==ARITHMETIC)?c.t:c.pose;
    f.h=hug::chart(f.time);f.space=deck(f.time);
    if(f.ceremony)atHome(f);else inTransit(f,c);
    for(int side:{-1,1}){
        auto& leg=f.feet[side>0];
        leg=footAt(f.space,side,f.time,f.h,f.ceremony);
        leg.hip=f.pelvis(.090f*side,.005f,-.002f);
        float kneel=f.ceremony&&f.h.child==2?step(-1.90f,-.551f,f.h.u):0;
        V pole=unit(mix(f.pelvis.z,leg.boot.z,.33f)+f.pelvis.x*(side*(.073f+.28f*kneel)));
        if(side>0)pole=unit(mix(pole,V(.107f,-.83f,.68f),kneel));
        leg.knee=solve(leg.hip,leg.ankle,pole,.444f,.444f);
        poseArm(f,side);
    }
    // One fixation in space. Both pupils see it from different sockets.
    // At sea distance the visual axes are, to all purposes, parallel.
    f.sight=f.head(V(0,0,.071f)+polar(f.look*26.f,f.up*24.f)*f.range);
    if(c.shot==READY||c.shot==ARITHMETIC){
        V tower=f.space.rel({-9.336f,11.17f,-.24f});
        V flower=f.coat(-.122f,.439f+f.breath,.183f);
        V cabin=f.space.rel({-14.062f,1.87f,13.936f});
        float study=step(55.59f,55.93f,c.t),plan=step(56.343f,56.626f,c.t);
        V rightWay=f.head.p+unit(cabin-f.head.p)*1.26f;
        V down=f.head.p+unit(flower-f.head.p)*1.26f;
        f.sight=mix(f.head.p+unit(tower-f.head.p)*1.26f,down,study);
        f.sight=mix(f.sight,rightWay,plan);
        f.sight=mix(f.sight,tower,1-step(55.21f,55.59f,c.t));
        f.sight=mix(f.sight,cabin,step(56.68f,57.12f,c.t));
    }
    if(f.ceremony&&f.h.look>.413f){
        // The child's near iris on his tilted mask, in the shared chart.
        // The last five exposures of the returning glance travel from
        // the lowering corner to one precise point just inside the lid.
        float sn=sinf(f.h.headPitch),cs=cosf(f.h.headPitch);
        V child=f.h.capCentre+V{-.0392f,.08751f*sn-.01065f*cs,-.08751f*cs-.01065f*sn+.00112f};
        V last=mix(V{-.0389f,1.1815f,.3150f},V{-.0393f,1.1794f,.3144f},step(91.95f,92.62f,c.t));
        child=mix(child,last,step(91.41f,91.76f,c.t));
        float follow=wave(88.78f,89.20f,91.014f,91.76f,c.t);
        f.sight=mix(f.sight,mix(child,f.h.pinch,follow),step(.413f,.939f,f.h.look));
    }
    f.mouth=f.head(purse(f.kiss));f.chin=f.head(.001f,-.1174f,.066f);
    f.eye=f.head(0,0,.0804f);f.crown=f.head(0,.124f,-.006f);
    return f;
}
} // namespace father
