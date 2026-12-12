#pragma once
// Included in namespace father, after the flight and the normal swimming
// rig. Times here are seconds from the cut below the water, at 99.5.
inline Axis steer(Axis a,Axis b,float weight){
    V z=unit(mix(a.z,b.z,weight));
    V x=normalTo(mix(a.x,b.x,weight),z);
    return {mix(a.p,b.p,weight),x,cross(z,x),z};
}

inline void drawHeel(Frame& f,int side,float t,float w){
    // Water folds the outside leg first. His other foot is still pointing
    // down as that heel comes up. Catch on the instep, finish on the toe.
    float s=side,u=t+.081f*s;
    float take=wave(-.11f,.51f,1.041f,1.471f,u);
    float prised=wave(.336f,.946f,1.087f,1.489f,u);
    float thigh=follow(u,{{-.57f,6},{.01f,16,26},{.531f,38,56},
        {.873f,52},{1.149f,33,-144},{1.436f,-4.7f},{1.886f,16}});
    float flex=follow(u,{{-.57f,8},{-.01f,28,56},{.49f,71,90},
        {.953f,105},{1.176f,77,-252},{1.491f,11},{1.846f,32}});
    thigh+=9.f*s*take;
    flex+=8.f*s*take;
    float fan=follow(u,{{-.41f,2},{.433f,6,9},{.945f,12.7f},
        {1.22f,9,-36},{1.53f,1.2f},{1.93f,5}});
    float wheel=follow(u,{{-.46f,2},{.346f,5},{.876f,-5.7f},
        {1.183f,14.3f},{1.372f,9,-53},{1.564f,.7f},{1.921f,3}});
    float point=follow(u,{{-.4f,45},{.083f,36,-19},{.487f,19,-34},
        {.94f,-6},{1.153f,1,95},{1.51f,51},{1.907f,34}});
    float open=side<0?.68f:1.f;
    float dir=horiz(f.pelvis.z)+s*(4.f+prised*8.f)*open;
    Axis femur({},dir,thigh,s*fan*open);
    Axis tibia({},dir,thigh-flex,s*wheel*open);
    Axis foot=tibia.sub(Axis({},s*(6+prised*22),-point,s*(3+prised*9)));

    auto& leg=f.feet[side>0];
    V upper=unit(mix(unit(leg.knee-leg.hip),-femur.y,w));
    V lower=unit(mix(unit(leg.ankle-leg.knee),-tibia.y,w));
    leg.hip=f.pelvis(.101f*s,0,-.003f);
    leg.knee=leg.hip+upper*.45f;
    leg.ankle=leg.knee+lower*.434f;
    leg.boot=steer(leg.boot,foot,w);
    leg.boot.p=leg.ankle-leg.boot.y*.077f;
}

inline void sweepWater(Frame& f,int side,float t,float w){
    // The hand nearer Milo comes up close to his ribs. Lead the catch
    // with the free elbow, then press on a broad arc past the hip.
    float s=side,u=t+.078f*s;
    float lift=wave(-.221f,.554f,.748f,1.254f,u);
    float pull=wave(.45f,.869f,1.079f,1.447f,u);
    float wind=follow(u,{{-.51f,.183f},{0,.338f,.16f},{.153f,.351f},
        {.597f,.15f},{.815f,.279f,1.06f},{1.075f,.481f},{1.397f,.179f,-.87f},
        {1.542f,.117f},{1.869f,.229f}});
    float high=follow(u,{{-.49f,-.536f},{0,-.234f,.81f},{.31f,.091f,1.11f},
        {.651f,.414f},{.842f,.292f,-1.27f},{1.086f,-.075f,-1.65f},
        {1.403f,-.517f,-.67f},{1.524f,-.55f},{1.906f,-.276f}});
    float front=follow(u,{{-.47f,.094f},{.073f,.25f,.39f},{.437f,.399f},
        {.731f,.35f,-.189f},{1.016f,.249f,-.46f},{1.45f,.046f},
        {1.883f,.216f}});
    if(side<0){
        wind*=.52f;
        front+=.072f*lift+.107f*pull;
        high-=.056f*lift;
    }
    V intent{s*wind,high,front};
    float extra=len(intent)-.578f;
    intent-=unit(intent)*(.5f*(extra+sqrtf(extra*extra+.00041f)));
    V pole=unit(V{s*(.91f-.18f*pull),-.34f-.42f*lift+.43f*pull,-.68f+.19f*lift});
    V fore=unit(intent-solve({},intent,pole,.325f,.285f));
    float tip=follow(u,{{-.32f,2},{.192f,-19},{.513f,-8},{.921f,17},
        {1.286f,10},{1.621f,-16},{1.831f,4}});
    V guide=unit(fore+normalTo(Z,fore)*tanf(tip*deg));
    V palm=normalTo(V{-s*(.92f-.61f*pull),-.33f-1.26f*pull,-.32f+.28f*lift},guide);
    auto& h=f.arms[side>0];
    V from=h.shoulder;
    Gesture old{h.wrist,h.forth,h.inner,h.elbow-mix(from,h.wrist,.5f),h.hold};
    h.shrug=lerp(h.shrug,.032f*lift-.018f*pull,w);
    h.shoulder=mix(from,f.shoulder+f.coat.orient({s*.1954f,h.shrug,.007f+.014f*lift}),w);
    old.wrist+=h.shoulder-from;
    Axis level({},horiz(f.coat.z),0,0);
    Gesture scoop{h.shoulder+level.orient(intent),level.orient(guide),
        level.orient(palm),level.orient(pole),.139f+.142f*pull};
    h.spread=lerp(h.spread,.487f-.207f*pull+.16f*lift,w);
    h.soft=lerp(h.soft,.377f+.31f*lift,w);
    h.lag=lerp(h.lag,-.031f*tip,w);
    perform(h,s,pass(old,scoop,w));
}

inline void recover(Frame& f){
    float t=f.t-99.5f;
    float w=wave(-.801f,-.431f,1.523f,1.991f,t);
    if(w<=0)return;
    V was=parentMass(f);
    // Chin up first, then the shoulders lengthen through the stroke.
    // The pelvis still turns into the dive while the upper body opens.
    float bend=follow(t,{{-.53f,-5},{0,-16,-25},{.359f,-25.3f},
        {.733f,-20.9f,26},{1.212f,-4.6f,19},{1.397f,-2.9f},{1.903f,-10.4f}});
    float turn=follow(t,{{-.512f,6},{.19f,15},{.598f,6.2f,-39},
        {.977f,-15.6f,-38},{1.254f,-21.f},{1.637f,-14.f},{1.959f,-19.f}});
    float roll=follow(t,{{-.48f,1},{.074f,-5.3f},{.668f,8.2f},
        {1.291f,-6.7f},{1.83f,2.8f}});
    float set=wave(-.27f,.457f,.641f,1.21f,t);
    float reach=wave(.43f,1.17f,1.339f,1.766f,t);
    f.coat=steer(f.coat,Axis(f.coat.p,turn,bend,roll),w);
    f.pelvis=steer(f.pelvis,Axis(f.pelvis.p,turn*.56f+6.f*set,
        3.91f*set-6.71f*reach-3.6f,-.57f*roll),w);
    f.twist=lerp(f.twist,(turn-horiz(f.pelvis.z))*.074f,w);
    f.bank=lerp(f.bank,roll*.116f,w);
    f.breath=lerp(f.breath,-.014f*set+.016f*reach,w);
    f.shoulder=mix(f.shoulder,f.coat(0,.531f+f.breath,0),w);
    float chin=follow(t,{{-.51f,-19},{.176f,-29},{.443f,-21,56},
        {.81f,7.4f,67},{1.238f,24},{1.668f,18.4f},{1.973f,16}});
    Axis skull({},turn-.47f*set-4.7f*reach,chin,.62f*roll-3.9f);
    V neck=f.shoulder+f.coat.orient({0,.117f-.012f*set,.015f});
    f.head=steer(f.head,skull.at(neck+skull.orient({0,.107f,.027f})),w);
    f.sight=mix(f.sight,f.head.p+f.head.z*1.41f,w);
    for(int side:{-1,1}){
        drawHeel(f,side,t,w);
        sweepWater(f,side,t,w);
    }
    // Preserve one path for the whole mass as the limbs fold. At the
    // bottom, the first hand is already going down. The kick finishes
    // the acceleration. Carry the glide through the cut to the surface.
    float y=follow(t,{{-.81f,-.267f,-11.6f},{-.61f,-1.42f,-2.423f},{0,-2.332f,-1.154f},
        {.344f,-2.638f,-.603f},{.747f,-2.764f},
        {.995f,-2.663f,.81f},{1.327f,-2.252f,1.51f},
        {1.593f,-1.956f,.651f},{1.892f,-1.77f,.547f},{2.051f,-1.672f,.692f}});
    float x=follow(t,{{-.81f,-6.55f,1.719f},{-.591f,-6.224f,.747f},{0,-5.85f,.574f},
        {.779f,-5.496f,.299f},{1.413f,-5.321f,.312f},{2.013f,-5.129f,.289f}});
    float z=follow(t,{{-.81f,.345f,.012f},{-.591f,.373f,.187f},{.188f,.468f,.089f},
        {1.137f,.514f,.048f},{1.851f,.572f,.063f},{2.079f,.561f,-.144f}});
    V by=mix(was,f.space.rel({x,y,z}),w)-parentMass(f);
    f.pelvis.p+=by;f.coat.p+=by;f.shoulder+=by;f.head.p+=by;f.sight+=by;
    for(auto& l:f.feet){l.hip+=by;l.knee+=by;l.ankle+=by;l.boot.p+=by;}
    for(auto& a:f.arms){a.shoulder+=by;a.elbow+=by;a.wrist+=by;a.centre+=by;a.grip+=by;}
}
