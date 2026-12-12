#pragma once
namespace milo {
// He has learnt the preparation perfectly. During the first breath
// there is something wrong with the distance to the water. The second
// gets all the way to the spring before he stops it.
inline float blinkAt(float t,float at,float down=.058f,float up=.091f){
    return ramp(at-down,at-.009f,at+.007f,at+up,t);
}
inline float gasp(float t){
    return score(t,{{32,.39f},{33.52f,.56f},{34.14f,.31f},{34.7f,.51f},{35.44f,.19f},
        {36.51f,.603f},{37.12f,.38f},{38.39f,.62f},{39.52f,.21f},{40.375f,.794f},
        {41.204f,.794f},{41.49f,.738f},{42.01f,.39f},{42.6f,.309f},{43.71f,.721f},
        {44.8f,.33f},{46.16f,.55f},{46.69f,.22f},{47.13f,.975f},{47.56f,.983f},
        {47.72f,.61f,-3.28f},{47.986f,.23f},{48.37f,.64f},{48.947f,.34f},
        {49.29f,.72f},{49.58f,.92f},{50.16f,.927f},{50.36f,.75f},{50.623f,.79f},
        {51.14f,.699f},{51.59f,.19f},{51.91f,.38f},{52.16f,.235f},
        {52.28f,.496f},{52.44f,.44f},{53.03f,.553f},{53.87f,.17f},{54.27f,.201f}});
}
inline float tremble(float t){
    float s=t-47.75f;
    float intensity=ramp(47.747f,47.99f,48.812f,49.715f,t);
    return intensity*(.63f*sinf(34.17f*s-2.61f*s*s+.39f)+.33f*sinf(49.43f*s+.21f));
}
inline float stopEar(float t){return ramp(49.266f,49.846f,51.082f,51.729f,t);}
inline void lookingDown(Pose&p,float t,float grip){
    auto&a=p.act;
    float scan=step(35.69f,36.17f,t);
    float afraid=step(38.448f,40.71f,t),knock=step(47.53f,47.706f,t);
    float crush=ramp(47.08f,47.42f,47.59f,47.91f,t);
    float trying=ramp(46.556f,46.969f,47.58f,47.89f,t);
    float caught=ramp(47.497f,47.723f,48.326f,49.392f,t);
    float salty=ramp(49.27f,49.798f,50.49f,51.347f,t);
    float open=step(50.291f,50.636f,t);
    float apologise=step(51.613f,52.793f,t);
    float quiver=step(50.89f,51.46f,t)*step(54.27f,53.16f,t);
    float firstLook=ramp(41.173f,41.293f,46.706f,46.867f,t);
    float lastLook=step(52.073f,52.202f,t);
    float alarm=gauss(t,40.14f,.237f)+.65f*gauss(t,41.396f,.271f)+gauss(t,47.72f,.221f);
    a.breath=gasp(t);a.hold=ramp(40.23f,40.39f,41.16f,41.47f,t)+crush+.68f*salty;
    a.inhale=.44f*arc(39.664f,40.43f,t)+.87f*arc(46.689f,47.186f,t)
                +.52f*arc(49.191f,49.735f,t)+.3f*gauss(t,52.28f,.122f);
    a.sweat=score(t,{{33,0},{37.38f,.17f},{39.75f,.59f},{40.56f,.944f},{42.7f,.98f},{49.62f,1}});
    a.drop=score(t,{{39.79f,0},{40.494f,.052f,.032f},{40.711f,.068f,.087f},{41.066f,.281f,.416f},
         {41.413f,.347f,.021f},{41.778f,.429f,.729f},{42.112f,.634f,.281f},
         {42.476f,.689f,.082f},{43.112f,.89f,.25f},{43.604f,.993f},{45.5f,.999f},{46.5f,0}});
    a.tension=sat(.17f*scan+.47f*afraid+.23f*alarm+.41f*trying-.44f*apologise);
    a.across=score(t,{{32,0},{36.05f,0},{36.25f,-.22f},{37.36f,.027f},{39.58f,-.067f},
         {40.08f,-.261f},{40.49f,-.224f},{40.748f,-.039f},{41.13f,-.036f},{41.28f,.778f},
         {41.84f,.07f},{46.68f,.11f},{46.86f,-.47f},{47.15f,.04f},{47.47f,.022f},
         {47.71f,-.23f},{48.32f,-.13f},{48.491f,.26f},{49.13f,.13f},
         {49.62f,-.21f},{50.29f,-.11f},{50.621f,.031f},{51.12f,.011f},
         {51.216f,-.599f},{51.61f,-.302f},{52.068f,-.209f},{52.181f,.78f}});
    a.rise=score(t,{{32,.07f},{35.72f,.094f},{36.15f,-.51f},{36.69f,-.36f},
         {37.25f,-.84f},{38.71f,-.91f},{39.723f,-.871f},{40.093f,-.547f},{40.534f,-.979f},
         {41.17f,-.926f},{41.29f,.53f},{41.86f,-.14f},{46.695f,-.143f},{46.861f,-.69f},
         {47.151f,-.41f},{47.316f,-.33f},{47.589f,-.671f},{47.704f,-.981f},
         {48.438f,-.93f},{48.68f,-.76f},{49.62f,-.62f},{50.297f,-.737f},{50.73f,-.881f},
         {51.17f,-.89f},{51.56f,-.73f},{52.04f,-.62f},{52.24f,.46f}});
    // The eyes make the first journey in three exposures, the head
    // follows them through the longer turn. Keep fixing his father's
    // eyes all the way through the shake of the head.
    V dad{10.f,1.715f,8.532f};
    dad.y-=.067f*gauss(t,44.42f,.162f)+.071f*gauss(t,45.26f,.165f);
    dad+=V{0,.033f*sinf(6.07f*t),.099f*sinf(7.6f*t+.2f)};
    a.mark=p.head.local(dad);
    a.fix=firstLook+lastLook;
    a.blink=max({blinkAt(t,33.65f),blinkAt(t,36.72f),blinkAt(t,38.936f),
        blinkAt(t,40.712f,.049f,.086f),blinkAt(t,42.81f,.061f,.107f),blinkAt(t,46.72f),
        ramp(47.226f,47.336f,47.468f,47.618f,t),blinkAt(t,47.986f,.064f,.084f),
        blinkAt(t,48.824f,.056f,.093f),ramp(49.582f,49.812f,50.296f,50.637f,t),
        blinkAt(t,51.353f,.092f,.133f),blinkAt(t,52.807f,.053f,.097f)});
    a.blinkSide=.31f*sinf(t*4.78f)+.471f*salty+.32f*open;
    a.ask=score(t,{{32,.141f},{36.04f,.05f},{36.459f,.31f},{37.281f,.18f},{39.78f,.31f},
         {40.134f,.41f},{40.436f,.718f},{41.041f,.39f},{41.552f,.654f},
         {42.49f,.34f},{43.72f,.507f},{46.685f,.406f},{47.207f,.13f},{47.538f,.07f},
         {47.742f,.813f},{48.2f,.63f},{49.541f,.404f},{49.91f,.086f},{50.359f,.22f},
         {50.741f,.77f},{51.298f,.461f},{51.971f,.219f},{52.328f,.61f},
         {52.812f,.227f},{53.369f,.18f},{54.263f,.142f}});
    a.worry=sat(.16f+.198f*scan+.46f*afraid-.34f*trying+.12f*caught+.17f*apologise);
    a.lower=.31f*(1-scan)+.08f*scan+.47f*crush+.21f*salty+.24f*apologise;
    a.squint=.51f*crush+.51f*salty+.27f*gauss(t,51.26f,.27f)+.131f*apologise;
    a.aperture=1-.046f*scan+.052f*afraid+.068f*alarm-.17f*apologise;
    a.uneven=.18f+.39f*scan+.21f*firstLook+.15f*salty;
    a.browSide=.69f*gauss(t,40.311f,.369f)-.27f*firstLook+.64f*open-.64f*apologise;
    a.smile=.096f*(1-scan)-.073f*afraid-.089f*knock-.152f*apologise;
    a.grinSide=-.136f*afraid+.16f*apologise;
    a.swallow=.96f*gauss(t,41.083f,.128f)+gauss(t,50.208f,.127f)+.52f*gauss(t,52.284f,.103f);
    a.quiver=quiver*(.57f*sinf(36.76f*t+.86f)+.38f*sinf(51.83f*t+1.42f));
    a.part=score(t,{{32,.04f},{36.161f,.024f},{38.8f,.111f},{39.93f,.21f},
          {40.378f,.632f},{40.689f,.397f},{41.023f,.072f},{41.392f,.101f},
          {42.16f,.29f},{42.736f,.17f},{43.493f,.336f},{46.71f,.211f},
          {47.076f,.65f},{47.316f,.11f},{47.56f,.019f},{47.797f,.73f},
          {48.223f,.64f},{48.517f,.42f},{48.75f,.683f},{49.34f,.316f},
          {49.802f,.087f},{50.244f,.01f},{50.54f,.09f},{51.162f,.36f},
          {51.48f,.484f},{51.89f,.186f},{52.076f,.111f},{52.314f,.42f},
          {52.83f,.107f},{53.349f,.086f},{53.847f,.023f},{54.29f,.107f}});
    a.jaw=.084f*scan+.12f*caught+.064f*a.part-.066f*apologise;
    a.bite=.31f*gauss(t,41.03f,.23f)+.47f*crush+.46f*salty+.67f*apologise;
    a.purse=.101f*scan+.284f*a.swallow+.46f*grip+.172f*apologise;
    a.nostril=.22f*scan+.43f*alarm+.71f*a.inhale-.09f*grip;
    a.pinched=grip;
}
// Registration for the two fingertips at the bridge of his nose. The
// metacarpals move first. The fingers settle only on the last three frames.
inline Basis noseHand(const Basis&head){
    V f=safe(head.v(.17f,.83f,.536f));
    V inward=project(head.v(.79f,-.07f,-.61f),f);
    V thumb=-safe(cross(f,inward));
    return {head(-.0267f,-.0956f,.0994f),thumb,inward,f};
}
inline void saltHand(Pose&p,float t,float amount){
    if(amount<=0)return;
    auto&arm=p.arm[0];auto &m=p.m();
    auto pose=noseHand(p.head);
    float q=amount,arc=hump(q);
    V w=mix(arm.wrist,pose.o,q)+p.chest.v(-.021f,-.036f,.123f)*arc;
    V f=mix(arm.dir,pose.f,q)+p.chest.v(.25f,.01f,1.063f)*arc;
    V inn=mix(arm.palm,pose.u,q)+p.chest.v(.34f,-.29f,-.036f)*arc;
    V pole=p.chest.v(-.58f,-.81f,-.476f);
    V hold=arm.elbow-arm.root;
    arm.root+=p.chest.v(.002f,.0068f,.0121f)*q;
    elbow(arm,m,w,mix(hold,pole,step(0,.39f,q)),f,inn,blend(arm.curl,.761f,q),blend(arm.spread,.26f,q));
    arm.nose=step(.287f,.988f,q);
}
inline Pose onBoard(float t){
    Pose p;p.t=t;auto&m=p.m();float f=t*24;
    Plant shoe[]={deckFoot(min(887.f,f),0),deckFoot(min(887.f,f),1)};
    Tempo walk=travel(min(887.f,f));
    float stare=ramp(37.09f,38.54f,41.437f,42.265f,t);
    float watch=ramp(41.39f,42.116f,46.773f,47.012f,t);
    float prepare=ramp(46.613f,47.094f,47.455f,47.724f,t);
    float try0=ramp(46.914f,47.334f,47.357f,47.595f,t);
    float knock=ramp(47.601f,47.902f,47.941f,48.713f,t);
    float quail=ramp(47.628f,48.286f,49.188f,49.817f,t);
    float pinch=stopEar(t);
    float shame=step(51.148f,51.799f,t);
    float last=step(52.013f,52.624f,t);
    float flutter=tremble(t);
    float seize=ramp(40.026f,40.408f,41.21f,41.651f,t);
    float nod=gauss(t,41.09f,.138f)+.62f*gauss(t,50.224f,.128f);
    float breath=gasp(t);
    float no=score(t,{{52.82f,0},{52.958f,-1.2f},{53.102f,9.77f},{53.307f,-11.076f},
                   {53.479f,5.27f},{53.643f,-3.38f},{53.823f,.43f},{54.13f,0}});
    float purse=step(48.016f,48.632f,t);
    float dip=score(t,{{36.946f,0},{38.50f,.016f},{41.421f,.016f},{42.464f,.0011f},
         {46.72f,.0021f},{46.966f,.009f,.113f},{47.162f,.104f,.71f},{47.333f,.177f},
         {47.403f,.161f,-.482f},{47.571f,.006f,-.483f},{47.625f,-.011f},
         {47.784f,.049f,.442f},{47.95f,.089f},{48.34f,.033f,-.082f},{48.693f,.021f},
         {49.287f,.018f},{49.927f,.0076f},{51.247f,.011f},{51.683f,.024f},{52.381f,.0091f},
         {53.78f,.016f}})+.0071f*flutter;
    float rock=score(t,{{36.9f,0},{38.54f,-.034f},{41.452f,-.034f},{42.393f,.005f},
         {46.78f,.005f},{47.193f,-.076f,-.248f},{47.329f,-.104f},
         {47.522f,.012f,.574f},{47.618f,.042f},{47.738f,.002f,-.549f},
         {47.975f,-.084f},{48.492f,-.057f},{49.093f,-.053f},{49.89f,-.015f},
         {51.191f,-.01f},{51.787f,-.039f},{52.539f,-.018f},{54.27f,-.031f}});
    float lean=score(t,{{32,0},{36.9f,0},{38.54f,14.42f},{40.431f,14.77f},{41.407f,14.68f},
         {42.314f,3.82f},{43.71f,3.41f},{46.654f,3.62f},{46.944f,1.11f},{47.336f,31.06f},
         {47.601f,9.33f},{47.852f,17.76f},{48.146f,13.12f},{48.609f,7.41f},
         {49.296f,8.79f},{49.961f,5.93f},{51.211f,7.19f},{51.795f,13.16f},
         {52.566f,5.86f},{53.74f,7.62f},{54.29f,8.89f}})+4.28f*walk.amount+.86f*flutter;
    float roll=-1.37f*walk.weight-.84f*watch-.82f*seize-2.81f*quail+3.27f*pinch-2.31f*shame+.86f*last;
    float centre=walk.weight*.016f+.007f*watch+.019f*knock+.032f*quail-.0102f*pinch+.014f*shame;
    float height=10+m.hip-walk.amount*(.013f+.026f*sq(cosf(pi*walk.phase)))-dip;
    p.hip=place({walk.x+rock,height,centre},-8.1f*walk.twist+2.2f*watch-4.3f*quail+3.31f*last,-.191f*lean,roll*.36f);
    for(int i=0;i<2;i++){
        float s=side(i);
        float angle=score(t,{{47.373f,0},{47.5f,i?5.31f:7.13f,78},{47.591f,i?12.7f:15.7f},
              {i?47.75f:47.666667f,0}});
        auto&shoe0=shoe[i];
        if(t>=37){
            float draw=i?0:step(48.121f,48.627f,t);
            float turn=i?4.f:-5.f+5.09f*draw;
            auto orig=shoe0.foot;
            V pivot=orig(0,0,-.022f);
            V under=pivot-place({},turn).f*(-.022f);
            shoe0.foot=rollFoot(under,turn,-angle);
            shoe0.foot.o.y-=angle*(i?.00025f:.00033f);
            shoe0.load=(1-.62f*draw)*(1-.36f*step(0,15,angle));
        }
    }
    fitLegs(p,shoe,.00081f+.00192f*walk.amount);
    for(int i=0;i<2;i++){
        auto&l=p.leg[i];float s=side(i);
        float vibration=tremble(t+.051f*i);
        V knee=safe(mix(p.hip.f,shoe[i].foot.f,.49f)+p.hip.r*(s*(.071f-.18f*quail+.214f*vibration)));
        l.knee=hinge(l.root,l.ankle,knee,m.upperLeg(),m.lowerLeg());
        l.grip=sat(step(36.88f,37.29f,t)*(.171f+.66f*ramp(38.11f,38.453f,39.67f,41.38f,t)
              +.59f*try0+.38f*knock+.341f*purse+.24f*(i==0)*purse));
        l.fan=.42f*stare-.253f*purse;
    }
    float body=7.81f*walk.twist+7.32f*watch+4.16f*try0-6.23f*quail+4.81f*pinch+10.84f*last;
    p.chest=place(p.hip.o,body,-lean,roll+.71f*walk.twist);
    p.chest.o+=p.chest.u*(m.shoulder-m.hip+.0046f*(breath-.37f)+.0041f*seize+.0067f*prepare-.0038f*shame);
    float yaw=score(t,{{32.22f,-2},{33.4f,.6f},{36.25f,0},{37.56f,-3.25f},{39.57f,-3.25f},
         {40.333f,-1.63f},{41.355f,-1.22f},{41.912f,17.21f,12},{42.294f,20.23f},{43.728f,20.8f},
         {46.78f,20.42f},{47.164f,3.8f},{47.567f,2.96f},{47.876f,-5.69f},{48.335f,-6.6f},
         {48.795f,-2.24f},{49.467f,1.61f},{50.2f,2.84f},{51.147f,2.1f},{51.793f,-2.21f},
         {52.157f,-.76f},{52.59f,20.13f},{52.901f,21.21f},{54.25f,20.51f}})+no-1.66f*walk.twist;
    float pitch=score(t,{{31,-4},{33.1f,4.2f},{34.6f,3.4f},{35.9f,1.74f},{36.9f,-4.5f},
         {37.71f,-32,-26},{38.48f,-48.4f},{39.73f,-36.1f},{40.374f,-31.4f},{40.93f,-34.37f},
         {41.33f,-33.69f},{42.103f,-19.1f},{42.41f,-20.74f},{43.73f,-20.18f},{46.697f,-20.16f},
         {47.073f,-8.4f},{47.331f,-19.37f},{47.607f,-6.38f},{47.826f,-29.41f},{48.082f,-35.91f},
         {48.91f,-30.69f},{49.33f,-29.48f},{49.787f,-13.67f},{50.161f,-10.83f},{50.612f,-16.3f},
         {51.132f,-18.88f},{51.74f,-29.09f},{52.164f,-26.73f},{52.614f,-17.64f},{52.83f,-18.76f},
         {53.716f,-22.43f},{54.267f,-23.1f}})+.83f*walk.weight+1.57f*nod-.087f*abs(no);
    float bank=-.8f-1.51f*stare-1.11f*seize+2.84f*watch-3.88f*quail+2.47f*pinch+
                3.47f*shame-1.14f*last+.102f*no+.44f*flutter-.67f*walk.twist;
    attachNeck(p,place({},yaw,pitch,bank));
    for(int i=0;i<2;i++){
        float s=side(i),u=t+(i?-.017f:.014f);
        float rattle=tremble(u);
        float swing=score(u,{{32,-8},{36.71f,-8.1f},{37.884f,-3.88f},{39.87f,-4.91f},
             {41.04f,-5.066f},{42.461f,-5.46f},{46.67f,-5.41f},{46.961f,18.47f},
             {47.169f,-23.1f,-221},{47.331f,-48.21f},{47.423f,-32.74f,343},
             {47.606f,62.31f,486},{47.689f,79.37f},{47.925f,27.66f,-217},
             {48.157f,6.87f},{48.41f,11.36f},{48.739f,-1.61f},{49.269f,-5.7f},
             {50.541f,-5.4f},{51.614f,-10.67f},{51.953f,-6.13f},{52.27f,-8.31f},{54.27f,-7.8f}});
        swing+=-22.48f*s*walk.twist-3.7f*s*walk.weight+3.07f*rattle+3.38f*s*knock;
        float spread=5.11f+1.026f*s+3.4f*walk.amount+2.817f*stare+
          (13.31f+4.28f*s)*ramp(47.17f,47.411f,47.676f,47.941f,u)+
          (23.71f-7.29f*s)*ramp(47.667f,47.994f,48.119f,48.7f,u)+1.24f*rattle;
        float fist=(i?1.f:.074f)*ramp(48.104f,48.699f,50.768f,51.628f,u);
        float curl=.288f+.039f*s+.05f*walk.weight*s+.136f*stare-.201f*prepare+.724f*fist+.073f*shame;
        float fold=13.26f+6.f*walk.amount-6.64f*try0+9.6f*knock+5.041f*fist-1.03f*s;
        standArm(p,i,swing,spread,fold,curl,.31f+.15f*prepare+.26f*knock-.24f*fist,-9.6f+21*prepare-14*fist);
        Arm&arm=p.arm[i];
        V d=p.chest.v(.0009f*s,.0021f*breath+.008f*seize+.0059f*prepare-.0053f*shame,.0041f*knock);
        arm.root+=d;arm.elbow+=d;arm.wrist+=d;
        arm.thumb=.24f+.347f*prepare-.089f*fist;
        float hang=i?score(t,{{36.382f,0},{36.811f,2.036f},{37.234f,1.931f},
              {38.364f,.32f},{41.413f,.32f},{42.143f,2.04f},{46.841f,1.87f},
              {47.221f,0},{48.228f,0},{48.691f,4.91f},{49.178f,4.67f},{49.931f,3.99f},
              {51.068f,4.08f},{51.756f,2.026f},{52.174f,1.95f},{53.641f,1.26f}}):
             score(t,{{36.021f,0},{36.47f,1.69f},{36.881f,4.32f},{37.205f,3.97f},
              {38.539f,1.93f},{41.43f,1.98f},{42.022f,3.46f},{46.874f,3.31f},
              {47.086f,2.36f},{47.26f,0},{48.202f,0},{48.728f,4.67f},
              {49.329f,4.68f},{49.596f,0},{51.267f,0},{51.587f,5.137f},
              {52.269f,4.81f},{53.273f,5.17f},{54.262f,4.83f}});
        carry(p,i,hang);
    }
    saltHand(p,t,pinch);
    lookingDown(p,t,step(.904f,1.f,pinch));
    return p;
}
} // namespace milo
