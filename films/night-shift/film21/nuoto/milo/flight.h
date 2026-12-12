#pragma once

// The spring begins with the shoulder blades drawn back. His nearer
// heel goes first, then the other big toe lets go just before Papa's.
// In flight the centre of mass is ballistic and the joined hand stays
// in the father's hand. All the other joints are free to follow through.
namespace milo {
constexpr float littleLift=96.965f;
constexpr float littleFall=landfall-littleLift;
inline Basis hips(const Jumper& j,float t){
    if(j.thrashing)return j.waist;
    float q=t-landfall;
    Basis through=place(j.hip,j.turn*.354f,-j.lean*.317f);
    Basis main=between(through,Basis{j.hip,j.right,j.up,j.front},step(.178f,.713f,q));
    if(t<91.51f){
        // The knees receive the turn after the ribs. The small shift in
        // the girdle changes sides twice as the heels step in the laugh.
        Rooftop k(t);
        float gait=score(t,{{75.5f,0},{76.31f,-1.03f},{76.789f,1.38f},{77.48f,.92f},
            {78.55f,-1.6f},{79.516f,1.2f},{80.965f,.81f},{81.489f,-3.41f},
            {81.793f,-.64f},{82.062f,3.31f},{82.56f,1.44f},{83.211f,-1.73f},
            {84.019f,-.086f},{89.376f,-.49f},{89.878f,1.98f},{90.648f,1.31f},{91.51f,0}});
        float yaw=k.hipYaw()-.354f*k.yaw()+score(t,{{76.061f,0},{76.618f,-3.03f},
            {77.238f,1.67f},{77.763f,1.23f},{78.25f,-.88f},{78.75f,-1.66f},
            {79.411f,1.39f},{81.616f,1.65f},{82.285f,-1.21f},{83.181f,3.16f},
            {83.738f,-1.38f},{84.328f,0},{89.764f,-1.54f},{90.377f,1.93f},{91.51f,0}});
        return main.turn(yaw*step(91.51f,91.262f,t)).roll(gait);
    }
    if(t>landfall)return main;
    float turn=score(t,{{91.51f,0},{92.4f,3.44f},{93.19f,.4f},{94.28f,2.31f},
        {94.81f,-1.93f},{95.446f,1.87f},{95.91f,-2.8f},{96.501f,-4.81f},
        {96.809f,-2.11f},{littleLift,0},{97.187f,5.39f},{97.456f,8.8f},
        {97.862f,-7.67f},{98.277f,2.1f},{98.54f,0}});
    float roll=score(t,{{91.51f,0},{92.41f,1.94f},{93.41f,-.87f},{94.327f,2.61f},
        {94.926f,-.94f},{95.437f,1.77f},{96.08f,-1.84f},{96.671f,3.31f},
        {littleLift,0},{97.252f,-7.27f},{97.651f,-3.16f},{98.07f,3.87f},{98.51f,0}});
    return main.turn(turn).roll(roll);
}
inline V kneeLine(const Pose&p,int i,float give){
    float s=side(i),t=p.t;
    V line=p.hip.f+p.hip.r*(s*(.084f+.044f*give));
    float fold=ramp(96.653f,97.127f,97.789f,98.448f,t);
    return safe(line+p.hip.r*((i?.034f:-.211f)*fold));
}
inline void leadingArm(Pose&p){
    float t=p.t;
    float use=ramp(93.157f,93.823f,98.353f,98.578f,t);
    if(use<=0)return;
    auto&m=p.m();auto&a=p.arm[0];const Basis&b=p.chest;
    // The elbow leads the upswing. The hand is loose for the first
    // part, opens above shoulder level and drops late as he straightens.
    float elevation=score(t,{{93.147f,13},{93.879f,15.88f},{94.36f,27.17f},{94.821f,14.74f},
        {95.418f,31.9f},{95.861f,17.1f},{96.409f,41.84f,23.1f},{96.604f,47.77f},
        {96.844f,25.14f},{littleLift,38.1f,240.f},{97.134f,86.2f,242.4f},
        {97.334f,116.63f},{97.519f,108.1f,-75.11f},{97.846f,81.343f},
        {98.046f,87.7f},{98.263f,54.f,-223.f},{98.477f,17.14f},{landfall,12.84f}});
    float sweep=score(t,{{93.14f,-26},{93.873f,-13.94f},{94.34f,-46.1f},{94.813f,14.8f},
        {95.419f,-54.71f},{95.916f,16.9f},{96.498f,-67.2f},{96.72f,-61.44f},
        {96.926f,-22.1f,231.3f},{97.126f,4.01f},{97.341f,1.13f,-21.4f},
        {97.744f,-7.11f},{98.034f,17.4f},{98.299f,7.1f},{98.51f,-19.4f}});
    float fold=score(t,{{93.14f,14},{94.137f,17.23f},{94.432f,10.2f},{94.961f,21.76f},
        {95.527f,9.11f},{95.937f,21.1f},{96.47f,11.67f},{96.741f,10},
        {96.97f,27.91f,114.22f},{97.119f,35.72f},{97.392f,15.2f},
        {97.626f,12.31f},{97.978f,33.618f},{98.103f,27.73f},{98.401f,10.964f},{98.593f,14}});
    float tips=score(t,{{93.17f,-5},{94.342f,-10.22f},{94.781f,2.4f},{95.392f,-10.94f},
        {96.38f,-4.21f},{96.735f,-3.61f},{97.021f,-18.11f},{97.365f,2.54f},
        {97.713f,-4.38f},{98.082f,-13.31f},{98.264f,6.98f},{98.531f,-5.52f}});
    float fan=soft(96.811f,97.379f,t)*soft(98.562f,98.112f,t);
    float clutch=gauss(t,96.457f,.238f),flare=step(18,95,elevation),back=step(-17,-59,sweep);
    V out=b.v(-cosf(sweep*rad),0,sinf(sweep*rad));
    V upper=out*sinf(elevation*rad)-b.u*cosf(elevation*rad);
    V front=project(b.f+b.u*(.57f*flare)-b.r*(.1f+.227f*back),upper);
    V h=safe(cross(upper,front));
    V fore=rot(upper,h,fold);
    V tip=rot(fore,h,tips);
    V palm=project(b.v(1-.63f*flare,-.116f-1.02f*flare,-.137f+.248f*flare),tip);
    V root=b(-m.halfArm+.0059f*flare,.002f+.0207f*flare-.0047f*back,.0161f*sinf(sweep*rad));
    V before=safe(a.elbow-a.root),after=safe(a.wrist-a.elbow);
    a.root=mix(a.root,root,use);
    a.elbow=a.root+safe(mix(before,upper,use))*m.upper;
    a.wrist=a.elbow+safe(mix(after,fore,use))*m.lower;
    freeHand(a,mix(a.dir,tip,use),mix(a.palm,palm,use),blend(a.curl,.184f+.194f*clutch-.127f*fan,use),
             blend(a.spread,.31f+.68f*fan-.122f*clutch,use));
    a.thumb=blend(a.thumb,.268f+.373f*fan,use);
}
// All pressures run through the same planted pads as the dry stance.
// The shoulders tip and turn several exposures after the pelvis.
inline void carriage(Jumper& j,float t){
    auto newHead=[&](){
        Pose boy;boy.chest={j.shoulder,j.right,j.up,j.front};
        attachNeck(boy,miloAttitude(t,j.dip,j.turn,j.lean));j.head=boy.head.o;
    };
    float force=ramp(91.377f,92.402f,98.332f,98.56f,t);
    float reach=ramp(91.284f,92.134f,92.656f,93.447f,t);
    float one=gauss(t,94.317f,.219f),two=gauss(t,95.39f,.273f);
    float coil=gauss(t,96.592f,.276f)*step(littleLift,96.763f,t);
    float lead=ramp(96.678f,96.936f,97.133f,97.36f,t);
    float float0=ramp(96.947f,97.318f,97.879f,98.456f,t);
    float suspense=ramp(91.497f,92.673f,93.48f,94.114f,t);
    float spread=ramp(95.888f,96.547f,96.801f,littleLift,t);
    V stern=j.hip;
    if(t<littleLift){
        j.hip+=V{.011f*reach+.009f*suspense-.0084f*one-.008f*two-.0196f*coil,
                 -.0047f*force-.003f*reach-.006f*one-.0037f*two-.0091f*coil,
                 .016f*reach+.0067f*one-.0124f*two+.0158f*spread};
        j.hip.y-=.0023f*lead;
    }else j.hip.y-=.007f*step(97.189f,littleLift,t);
    float yaw=j.turn+3.66f*reach+2.33f*suspense+
        score(t,{{93.31f,0},{94.07f,1.8f},{94.43f,-1.67f},{94.824f,2.31f},{95.479f,-6.69f},
            {96.019f,2.41f},{96.611f,8.35f},{97.08f,2.427f,-14.3f},{97.369f,10.79f},
            {97.678f,6.884f,-32.6f},{98.109f,-5.681f},{98.484f,0}});
    float lean=j.lean+.93f*reach+1.54f*one+2.83f*two+5.11f*coil+
        score(t,{{96.674f,0},{96.835f,5.62f},{97.036f,1.78f,-43.1f},{97.215f,-3.42f},
           {97.529f,-5.173f},{97.923f,2.11f,21.6f},{98.158f,5.642f},{98.547f,0}});
    float bank=atan2f(j.right.y,j.up.y)/rad;
    bank+=-4.31f*reach-2.162f*suspense-1.97f*one-2.31f*two-3.11f*spread+
        score(t,{{96.718f,0},{97.113f,2.28f},{97.509f,-8.287f},{97.862f,-4.41f},
            {98.228f,2.91f},{98.493f,0}});
    Basis b=place(j.hip,yaw,-lean,bank);
    float rib=len(j.shoulder-stern)+.0038f*gauss(t,93.737f,.211f)+.0032f*gauss(t,94.857f,.189f)
        +.0056f*gauss(t,95.978f,.20f)-.0053f*coil+.0037f*lead;
    j.turn=yaw;j.lean=lean;j.up=b.u;j.front=b.f;j.right=b.r;
    j.shoulder=b(0,rib,0);
    j.arm=j.shoulder+b.v(.118f+.0031f*reach-.0026f*float0,.0041f*reach-.0034f*force+.006f*lead,
                            .013f*reach+.0052f*force+.014f*float0);
    newHead();
}

// Rest lengths are fixed. Let the heels separate in an arc and let the
// soft knee travel ahead of the ankle. The far leg catches up under the
// hips before they enter the water, feet flat together in projection.
inline void littleLegs(Jumper&j,float t){
    if(t<littleLift){
        float toe=step(96.936f,littleLift,t);
        V loose=V{-.00183f,.00981f,-.00107f}*toe;
        j.sole[0]+=loose;j.ankle[0]+=loose;j.foot[0].o+=loose;
        return;
    }
    float u=sat((t-littleLift)/littleFall);
    const Measure&m=size(2);
    float ah=m.upperLeg(),bh=m.lowerLeg();
    Basis pelvis=hips(j,t);
    for(int i=0;i<2;i++){
        float s=side(i);
        V pad=j.foot[i].local(j.sole[i]);
        // These are the two local vectors at toe release and at entry.
        // Their difference is in the loading of the near knee.
        static const Jumper heel=guideAt(97.f,false);
        V neutral=heel.ankle[i]-heel.hip-Z*(s*.063f);
        V from=neutral+Y*.007f+(i?V{}:V{-.00183f,.00981f,-.00107f});
        auto bend=[&](V v){return acosf(std::clamp((dot(v,v)-sq(ah)-sq(bh))/(2*ah*bh),-1.f,1.f))/rad;};
        float initial=bend(from),last=bend(neutral);
        float knee=i?score(t,{{littleLift,initial,-245},{97.029f,10.8f},{97.186f,16.9f,57.1f},
            {97.372f,30.6f},{97.67f,21.45f},{97.936f,35.4f},{98.296f,12.f,-44.f},{98.541f,last}}):
            score(t,{{littleLift,initial,-68},{96.986f,initial-.67f},{97.201f,63.9f,89.2f},
            {97.289f,71.91f},{97.459f,55.33f,-127.58f},{97.81f,19.74f},{97.982f,24.11f},
            {98.181f,19.36f,-42.3f},{98.525f,last}});
        float split=i?score(t,{{littleLift,0},{97.137f,8.42f,73.75f},{97.439f,19.74f},
            {97.774f,-1.3f,-65.3f},{97.96f,-8.572f},{98.321f,2.66f},{98.543f,0}}):
            score(t,{{littleLift,0},{97.18f,-11.61f,-67.4f},{97.293f,-18.89f},
            {97.475f,-8.f,67.2f},{97.883f,12.77f},{98.276f,-3.36f},{98.544f,0}});
        float lateral=i?score(t,{{littleLift,0},{97.319f,3.21f},{97.731f,.61f},{98.062f,2.78f},{98.532f,0}}):
            score(t,{{littleLift,0},{97.368f,9.7f},{97.747f,3.81f},{98.003f,5.82f},{98.527f,0}});
        float space=sqrtf(sq(ah)+sq(bh)+2*ah*bh*cosf(knee*rad));
        V hip=pelvis(s*.063f,0,0);
        V axis=rot(safe(mix(from,neutral,ease(u))),Z,split);
        axis=rot(axis,X,-s*lateral);
        V ankle=hip+axis*space;
        float flick=i?score(t,{{littleLift,0,131.f},{97.071f,6.17f},{97.474f,-11.3f},
              {97.997f,16.88f},{98.309f,-4.27f},{98.527f,0}}):
            score(t,{{littleLift,0,136.f},{97.237f,29.51f},{97.579f,10.8f,-86.61f},
              {97.922f,-8.41f},{98.327f,1.83f},{98.535f,0}});
        float toeOut=(i?4.74f:-12.16f)*ramp(littleLift,97.369f,97.792f,98.489f,t);
        Basis foot=place({},s*1.886f+toeOut,-42.f-flick,-.57f*s*lateral);
        foot.o=ankle-foot.u*m.ankle;
        j.point[i]=42+flick;j.ankle[i]=ankle;j.foot[i]=foot;
        j.sole[i]=foot(pad);
    }
}
inline void arrange(Duo&d){
    float t=d.t;auto& j=d.milo;
    if(t<=91.284f||t>landfall)return;
    if(t>96.596f){
        float lead=departure-littleLift;
        float before=t+lead*step(96.596f,littleLift,t)+.29f*(t-littleLift)*step(96.81f,littleLift,t);
        float after=departure+(t-littleLift)*fallTime/littleFall;
        Palm hand=j.hand;j=guideAt(t<littleLift?before:after,false);j.hand=hand;
    }
    carriage(j,t);
    littleLegs(j,t);
}

inline V weight(const Duo&d){
    float t=d.t;auto&j=d.milo;
    Pose p;p.t=t;
    p.chest={j.shoulder,j.right,j.up,j.front};p.hip=hips(j,t);
    p.head=miloAttitude(t,j.dip,j.turn,j.lean).at(j.head);
    for(int i=0;i<2;i++){
        standLeg(p,i,j.foot[i],kneeLine(p,i,0));
        float s=side(i),sw=i?0.f:ramp(96.673f,97.352f,97.573f,98.572f,t);
        standArm(p,i,-7.48f+46.1f*sw,4.51f+1.17f*s+59.68f*sw,13.1f+7.17f*sw,.22f+.047f*s,.29f,-9.37f+22*sw);
        if(!i)carry(p,i,score(t,{{98.123f,0},{98.557f,6.476f},{98.72f,4.63f}}));
    }
    leadingArm(p);takeHand(p,d);
    return p.com();
}
inline void floatingCentre(Duo&d){
    auto&j=d.milo;float t=d.t;
    // Mass is distributed over the 15 moving segments. The ballistic
    // mark remains true as elbows, wrists and the two knees pass through.
    float u=sat((t-littleLift)/littleFall);
    static const V release=[]{
        Duo sample=flyingMarks(littleLift);
        arrange(sample);
        return weight(sample);
    }();
    static const V entry=[]{
        Duo sample=flyingMarks(landfall);
        arrange(sample);
        return weight(sample);
    }();
    V goal=mix(release,entry,u)+Y*(4.905f*sq(littleFall)*u*(1-u));
    for(int pass=0;pass<3;pass++){
        V correction=goal-weight(d);
        j.hip+=correction;j.shoulder+=correction;j.head+=correction;j.arm+=correction;
        j.feet+=correction;
        for(int i=0;i<2;i++){
            j.ankle[i]+=correction;j.sole[i]+=correction;j.foot[i].o+=correction;
        }
    }
}
inline void animateChild(Duo&d){
    if(d.t<=91.284f||d.t>=landfall)return;
    arrange(d);
    if(d.t>=littleLift)floatingCentre(d);
}
} // namespace milo
