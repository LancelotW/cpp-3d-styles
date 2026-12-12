#pragma once
// Timing for the elder jumper, independent of the boy. The two palm
// frames, departure and water entry all remain at the common marks.
namespace father {
inline float paddle(float t,float peak,float rise,float settle){
    return wave(peak-rise,peak,peak,peak+settle,t);
}
inline void followSon(Frame& f){
    float t=f.t;
    if(t<93.752f||t>=98.58334f)return;
    float one=paddle(t,94.45833f,.432f,.461f);
    float two=paddle(t,95.5f,.493f,.426f);
    float deep=wave(95.938f,96.54167f,96.599f,96.989f,t);
    float first=paddle(t,94.506f,.347f,.409f),second=paddle(t,95.571f,.477f,.359f);
    float stand=g(t,94.979f,.193f)+.59f*g(t,95.933f,.203f);
    float through=wave(96.352f,96.829f,96.902f,97.241f,t);
    float air=wave(96.953f,97.413f,97.522f,98.558f,t);
    float draw=g(t,97.146f,.151f)*step(96.802f,97.015f,t);
    float check=g(t,97.678f,.291f);
    float returnToAxis=step(98.567f,98.23f,t);
    float bank=follow(t,{{93.76f,0},{94.465f,-.017f},{94.958f,.002f},{95.571f,.014f},
             {95.987f,-.003f},{96.603f,-.027f},{96.962f,-.001f,.026f},{97.3f,.006f},
             {97.756f,-.009f},{98.512f,0}});
    V drift{bank,-.0147f*one-.026f*two-.0095f*deep-.0027f*stand,
            -.011f*first-.016f*second+.0051f*stand-.014f*deep+.027f*through-.019f*draw};
    // His knees still have a few degrees to give at the toe mark.
    // They spend the last two centimetres of travel extending in the air.
    drift.y-=.0109f*wave(96.881f,96.998f,97.026f,97.148f,t);
    // Keep the hips behind the knees. His upper body takes a moment
    // longer to catch the boy's rhythm on each successive count.
    float turn=-1.7f*first+3.43f*second-4.33f*deep-1.96f*through
              +5.67f*draw+6.19f*air-6.94f*check;
    float bow=-1.7f*first-2.73f*second-1.89f*deep-2.51f*through+1.12f*stand
              +3.41f*draw+2.71f*air-3.72f*check;
    float roll=-2.16f*one+2.31f*two+2.34f*deep-2.9f*through
              +2.51f*draw+3.77f*air-5.37f*check;
    Axis old=f.coat;
    f.pelvis=f.pelvis.sub(Axis({},-turn*.63f,.26f*bow,bank*75.f-2.77f*air+.96f*draw));
    f.pelvis.p+=drift;
    f.coat=f.coat.sub(Axis({},turn*returnToAxis,bow*returnToAxis,roll*returnToAxis));
    f.coat.p+=drift;
    V delta=f.coat(0,.531f,0)-old(0,.531f,0);
    float load=.0043f*first+.0059f*second+.0083f*deep;
    delta+=f.coat.y*(-load+.005f*draw-.0041f*check);
    f.shoulder+=delta;
    f.breath=dot(f.shoulder-f.coat.p,f.coat.y)-.531f;
    // Shoulders up first, the cap just behind them. His head tips back
    // to gather air, then dips to keep water out of his nose.
    V lag=f.coat.y*(.005f*first+.0051f*second-.0121f*through+.012f*draw)
          -f.coat.z*(.017f*through+.0091f*draw-.0127f*check);
    f.head.p+=delta+lag;
    f.head=f.head.sub(Axis({},-.31f*turn,
       -2.73f*first-3.87f*second-6.33f*deep+7.91f*draw+2.93f*air-3.17f*check,
        .54f*roll+.57f*first+1.2f*second));
    if(t>95.822f)f.sight+=delta;
    f.puff+=.23f*first+.313f*second-.41f*deep+.37f*draw-.44f*check;
    f.bank=1.67f*roll/9.17f;
    f.twist=follow(t,{{94.f,0},{94.393f,.33f},{94.606f,-.367f},{94.933f,.137f},
       {95.409f,.46f},{95.627f,-.524f},{95.988f,.07f},{96.517f,.79f},
       {96.781f,-.61f,-2.1f},{96.964f,-.89f},{97.18f,.837f},{97.43f,-.36f},
       {97.77f,.17f},{98.155f,-.13f},{98.58f,0}});
}
inline void flightFoot(Frame&f,Sole& leg,int side){
    float t=f.t,s=side;
    if(t<97.f||t>=milo::landfall)return;

    // From the last instant of toe pressure the heavy knee is still
    // straightening. Only after the instep unrolls does the trailing
    // right heel go up behind him. Each calf comes down separately.
    float bend=side>0?
        follow(t,{{97,0},{97.064f,.089f,2.4f},{97.282f,.718f,2.21f},{97.474f,1},
                 {97.835f,.49f,-2.046f},{98.241f,.084f,-.51f},{98.544f,0}}):
        follow(t,{{97,0},{97.093f,.023f,.57f},{97.339f,.19f},{97.519f,.149f},
                 {97.804f,.364f},{98.039f,.241f,-.88f},{98.49f,0}});
    float drift=side>0?
        follow(t,{{97,0,-.397f},{97.079f,-.089f,-1.276f},{97.382f,-.218f},
                {97.731f,-.091f,.561f},{98.178f,.047f},{98.569f,0}}):
        follow(t,{{97,0,-.422f},{97.07f,-.028f},{97.466f,.062f},
                {97.74f,.041f,-.236f},{98.127f,-.027f},{98.551f,0}});
    float flick=follow(t,{{97,0,249.f},{97.068f,10.47f},{97.294f,3.19f,-27.11f},
               {97.753f,-7.52f},{98.317f,2.11f},{98.572f,0}});
    float fan=wave(97,97.31f,97.609f,98.471f,t);
    float seat=wave(97,97.063f,97.104f,97.311f,t);
    float carry=follow(t,{{97,0,-.839f},{97.022f,-.00873f},{97.067f,-.0037f,.132f},{97.161f,0}});
    V wanted=leg.ankle+V((s*.026f-.006f)*fan+.008f*s*bend,
              .125f*bend+.0051f*seat+.0021f*s*fan+carry,drift);
    V chord=wanted-leg.hip;
    // A smooth reach limit keeps the back of the knee supple.
    float length=len(chord);
    float limit=.8817f;
    float diff=length-limit;
    float correction=.5f*(diff+sqrtf(diff*diff+.0000021f*seat));
    leg.ankle=wanted-unit(chord)*correction;
    Axis angle=leg.boot.sub(Axis({},s*(5.8f*fan+4.3f*bend),
                -flick+(side>0?14.7f:-9.7f)*bend,s*(6.61f*bend+2.43f*fan)));
    angle.p=leg.ankle-angle.y*.077f;
    leg.boot=angle;
    leg.air=1;leg.planted=false;
}
inline V parentMass(const Frame&f){
    // Segment mass fractions sum to 1. The torso and the front of the
    // suit are counted as one and have a slightly anterior centre.
    V m=f.head.p*.078f+(mix(f.pelvis.p,f.shoulder,.437f)+f.coat.z*.038f)*.536f;
    for(int side:{-1,1}){
        auto&l=f.foot(side);auto&a=f.hand(side);
        m+=mix(l.hip,l.knee,.437f)*.087f+mix(l.knee,l.ankle,.436f)*.043f+l.boot(0,.037f,.061f)*.014f;
        m+=mix(a.shoulder,a.elbow,.436f)*.027f+mix(a.elbow,a.wrist,.431f)*.016f+a.P(0,.001f,.021f)*.006f;
    }
    return m;
}
} // namespace father
