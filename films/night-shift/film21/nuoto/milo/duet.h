#pragma once
#include "link.h"
#include "board.h"
namespace milo {
// Before the salute he looks at the old stripes, catches a breath, then
// gives in. Two quite different laughs, a hitch, and just the tail of it
// left when he looks back at the water.
inline void voice(Pose&p,const Duo&d,const Rooftop&k){
    float t=p.t;auto&a=p.act;
    float w=t-departure;
    float tick=gauss(t,81.754f,.093f);
    float laugh=.94f*k.burst+.874f*k.after+.357f*k.last;
    float bright=ramp(80.838f,81.391f,82.407f,83.287f,t);
    float smile=ramp(78.61f,79.239f,83.17f,84.31f,t);
    float edge=ramp(82.597f,83.429f,88.763f,89.551f,t);
    float getIt=ramp(89.31f,90.337f,91.434f,93.371f,t);
    float resolve=ramp(90.618f,91.412f,95.409f,96.478f,t);
    float concern=ramp(89.23f,89.862f,90.762f,91.477f,t);
    float follow=ramp(92.917f,93.29f,95.156f,95.563f,t);
    float down=ramp(90.959f,91.246f,92.657f,93.04f,t);
    float regard=ramp(76.106f,76.447f,82.527f,82.742f,t)+ramp(89.046f,89.289f,95.147f,95.52f,t);
    float admire=ramp(77.663f,77.818f,78.735f,78.966f,t);
    float recognise=ramp(78.161f,78.341f,78.659f,78.881f,t);
    float count=step(93.838f,94.427f,t)*step(97.087f,96.811f,t);
    float aloft=ramp(96.956f,97.278f,98.112f,98.497f,t);
    float grit=ramp(96.316f,96.823f,97.126f,97.554f,t);
    float exhilaration=arc(.01f,1.57f,w);
    float enter=ramp(98.13f,98.465f,99.12f,100.19f,t);
    float wet=step(98.563f,98.723f,t);
    float bubbles=ramp(100.448f,100.719f,101.413f,101.669f,t);
    float air=ramp(101.948f,102.152f,102.271f,102.641f,t);
    float see=step(102.402f,102.812f,t);
    float wait=ramp(102.491f,102.856f,103.107f,103.632f,t);
    float together=step(103.096f,103.613f,t);
    float chuckle=.47f*gauss(t,103.737f,.131f)+.26f*gauss(t,104.08f,.112f);
    V eyes=d.dad.head+parentDot(t);
    V stripes=d.dad.shoulder+d.dad.front*.088f-d.dad.up*.321f;
    V wrist=d.dad.hand.wrist+d.dad.hand.F*.034f;
    V mark=mix(mix(eyes,stripes,admire),wrist,down);
    mark=mix(mark,p.arm[0].wrist+p.arm[0].dir*.097f,recognise);
    float seek=ramp(97.09f,97.264f,97.579f,97.936f,t);
    if(t>=101.f)mark=mix(eyes-Y*.173f,eyes,step(102.495f,102.893f,t));
    a.fix=sat(regard+see+seek);
    a.mark=p.head.local(mark);
    a.across=score(t,{{75.5f,.131f},{75.942f,.11f},{76.127f,.827f},{77,.8f},{82.5f,.08f},
          {82.82f,-.766f},{83.35f,-.014f},{86.734f,-.171f},{87.41f,.071f},{88.932f,.281f},
          {89.152f,.911f},{89.397f,.72f},{95.02f,.41f},{95.43f,-.781f},{95.938f,-.031f},
          {96.638f,.067f},{97.26f,.781f},{97.689f,.58f},{98.176f,-.018f},
          {99.381f,-.18f},{100.367f,.31f},{101.84f,.03f},{102.11f,-.144f},{102.322f,.697f}});
    a.rise=score(t,{{75.5f,-.363f},{76.048f,-.462f},{76.36f,.738f},{77,.31f},
          {82.426f,.13f},{82.718f,-.802f},{83.28f,-.746f},{85.521f,-.68f},
          {88.866f,-.743f},{89.225f,.69f},{95.1f,.448f},{95.51f,-.47f},{96.511f,-.174f},
          {97.273f,.317f},{97.831f,.382f},{98.31f,-.541f},{99.553f,.471f},{101.75f,.39f},
          {102.156f,-.36f},{102.369f,-.171f},{102.7f,.1f}});
    a.blink=max({blinkAt(t,76.51f),blinkAt(t,77.815f),blinkAt(t,78.873f),blinkAt(t,80.186f),
          .83f*blinkAt(t,81.564f,.081f,.09f),ramp(81.763f,81.837f,82.115f,82.197f,t),
          .274f*blinkAt(t,82.438f),blinkAt(t,82.836f),blinkAt(t,84.015f),blinkAt(t,87.814f),
          blinkAt(t,89.516f,.051f,.07f),blinkAt(t,90.837f,.049f,.103f),blinkAt(t,91.346f),
          blinkAt(t,92.86f,.051f,.089f),blinkAt(t,94.631f),blinkAt(t,95.503f),
          .938f*ramp(96.632f,96.929f,97.006f,97.261f,t),
          ramp(98.238f,98.463f,99.91f,100.391f,t),ramp(101.665f,101.867f,102.019f,102.178f,t),
          .73f*blinkAt(t,102.271f,.046f,.054f),blinkAt(t,103.854f,.057f,.089f)});
    a.blinkSide=.26f*sinf(4.74f*t)+.17f*bright+.42f*air;
    a.ask=score(t,{{75.5f,.24f},{76.093f,.11f},{76.295f,.71f},{77.42f,.34f},
        {78.19f,.58f},{78.749f,.421f},{79.113f,.64f},{80.23f,.43f},{80.895f,.31f},
        {81.089f,.79f},{81.316f,.44f},{81.587f,.31f},{82.01f,.26f},{82.34f,.47f},
        {82.76f,.211f},{83.224f,.369f},{85.64f,.259f},{88.847f,.126f},
        {89.311f,.499f},{89.976f,.747f},{90.293f,.482f},{90.83f,.276f},
        {91.174f,.2f},{91.831f,.117f},{92.861f,.197f},{93.42f,.414f},
        {94.43f,.274f},{95.991f,.087f},{96.74f,.087f},{97.328f,.48f},
        {98.29f,.11f},{100.41f,.18f},{101.83f,.28f},{102.174f,.58f},
        {102.55f,.315f},{103.083f,.561f},{103.549f,.24f},{104.47f,.193f}});
    a.worry=sat(.67f*(1-step(76.327f,77.217f,t))+.216f*edge+.64f*concern+
        .217f*getIt+.121f*resolve+.334f*grit+.27f*enter+.211f*wait);
    a.uneven=.284f+.47f*k.welcome+.367f*concern+.192f*wait;
    a.browSide=-.3f+.91f*smile+.48f*concern-.33f*resolve+.54f*wait;
    a.lower=.131f+.214f*resolve+.32f*count+.48f*enter+.11f*together;
    a.tension=.18f+.531f*grit+.29f*enter+.19f*wait+.21f*concern+.25f*edge;
    a.aperture=.99f+.126f*k.catching+.091f*concern+.07f*wait-.052f*together;
    a.squint=.107f*recognise+.137f*bright+.39f*laugh+.086f*edge+.251f*grit+.22f*enter+.274f*air+.18f*together;
    a.laugh=laugh+chuckle;
    a.smile=score(t,{{75.5f,-.137f},{76.29f,-.131f},{77.154f,.04f},{78.387f,.161f},{79.537f,.392f},
       {80.365f,.249f},{80.934f,.332f},{81.229f,.46f},{81.48f,.877f},{81.749f,.7f},{81.96f,.96f},
       {82.298f,.779f},{82.421f,.838f},{82.978f,.593f},{83.428f,.41f},{85.61f,.461f},
       {88.926f,.392f},{89.378f,.491f},{89.79f,.24f},{90.168f,.024f},{90.477f,-.113f},
       {90.933f,-.042f},{91.338f,.091f},{92.057f,.151f},{93.218f,.324f},
       {93.636f,.561f},{94.227f,.381f},{94.77f,.411f},{95.786f,.161f},
       {96.642f,.119f},{97.183f,.357f},{97.627f,.64f},{98.41f,.033f},
       {99.847f,.011f},{101.87f,.02f},{102.527f,.287f},{103.143f,.22f},{103.624f,.86f},{104.459f,.756f}});
    a.part=score(t,{{75.5f,.142f},{76.141f,.098f},{76.49f,.436f},{77.377f,.339f},{78.192f,.183f},
       {79.33f,.091f},{80.58f,.047f},{81.016f,.324f},{81.245f,.043f},{81.467f,.822f},
       {81.709f,.278f},{81.929f,.894f},{82.15f,.431f},{82.287f,.188f},{82.422f,.475f},
       {82.696f,.267f},{83.37f,.091f},{88.912f,.154f},{89.271f,.264f},
       {89.703f,.381f},{90.111f,.263f},{90.597f,.063f},{91.41f,.036f},
       {93.061f,.103f},{93.863f,.217f},{94.387f,.097f},{95.27f,.246f},
       {96.013f,.18f},{96.647f,.068f},{97.139f,.343f},{97.682f,.77f},{98.32f,.1f},
       {98.642f,.02f},{100.41f,.09f},{100.628f,.226f},{101.63f,.283f},
       {101.923f,.103f},{102.143f,.849f},{102.376f,.541f},{102.716f,.236f},
       {103.164f,.212f},{103.642f,.59f},{104.023f,.531f},{104.467f,.418f}});
    a.jaw=.043f+.951f*laugh+.376f*chuckle+.22f*exhilaration+.314f*air-.033f*concern;
    a.grinSide=-.51f*smile+.73f*k.catching-.36f*getIt+.21f*follow+.431f*together;
    a.bite=.607f*k.catching+.418f*grit+.31f*enter+.46f*gauss(t,90.831f,.206f);
    a.purse=.66f*bubbles+.24f*enter+.15f*grit+.23f*tick+.217f*wait;
    a.swallow=.62f*gauss(t,76.257f,.132f)+.51f*gauss(t,90.893f,.127f)+.31f*tick;
    a.inhale=.52f*k.catching+.36f*tick+.221f*gauss(t,82.313f,.107f)+.411f*count+.838f*air;
    a.breath=.458f+.181f*sinf(4.79f*t)+.214f*k.catching-.287f*laugh+.153f*tick+.19f*grit+.38f*air;
    a.sweat=step(98.693f,98.353f,t)*(.53f+.19f*edge+.12f*concern);
    a.nostril=.18f+.49f*laugh+.171f*exhilaration+.45f*air+.38f*chuckle;
    a.wet=wet;a.relief=.17f*resolve+.418f*aloft+.62f*together;
}
// His left hand remembers the stripe he has just seen on Daddy. The
// forearm comes up with the laugh and the fingertips land on his ribs.
inline void sleeve(Pose&p,const Rooftop&k,int i){
    float t=p.t,s=side(i);
    auto&a=p.arm[i];const Measure&m=p.m();
    float bright=ramp(80.91f,81.45f,82.466f,83.194f,t);
    float fuss=ramp(76.12f,76.642f,76.904f,77.723f,t);
    float find=ramp(88.91f,89.513f,90.684f,91.514f,t);
    float rise=k.catching*.0081f+.0116f*k.burst+.0089f*k.after-.006f*k.last;
    V d=p.chest.v(.0017f*s*step(91.601f,91.026f,t),rise+.0013f*k.welcome+.0024f*fuss-.0016f*find,.006f*bright);
    a.root+=d;a.elbow+=d;a.wrist+=d;
    if(i==1)return;
    float hand=ramp(81.207f,81.789f,82.324f,83.277f,t);
    if(hand<=0)return;
    V wrist=p.chest(-.0941f,-.126f+.011f*k.after+.004f*k.last,.1014f-.002273f*k.after);
    V aim=mix(a.wrist,wrist,hand)+p.chest.v(-.019f,-.031f,.097f)*hump(hand);
    V dir=mix(a.dir,p.chest.v(.761f,.637f,-.202f),hand)+p.chest.f*.71f*hump(hand);
    V in=mix(a.palm,p.chest.v(.113f,-.291f,-.957f),hand);
    V pole=p.chest.v(-.62f,-1.f,.032f);
    pole=mix(a.elbow-a.root,pole,step(.01f,.41f,hand));
    elbow(a,m,aim,pole,dir,in,blend(a.curl,.034f,hand),.33f+.29f*hand);
    a.palmFlat=.873f*hand;
}
// At first entry the soft drag carries his hands just outside the thighs.
// He flares them to brake, reaches up into clear water, and pulls once
// hard. At the surface the wrists scull more quickly, out of phase.
inline void swimArms(Pose&p,int i){
    float t=p.t,s=side(i);
    if(t<98.528f)return;
    Arm&a=p.arm[i];const Measure&m=p.m();
    float q=t-98.583333f;
    float settle=step(-.046f,.538f,q);
    float brake=ramp(.024f,.664f,1.04f,1.756f,q);
    float up=ramp(.793f,1.483f,1.608f,2.193f,q-.076f*s);
    float pull=ramp(1.667f,2.12f,2.281f,2.835f,q-.079f*s);
    float scoop=step(2.198f,2.691f,q);
    float bob=step(3.112f,3.793f,q);
    float e=11.94f*(q-2.569f)+.649f*s+.672f*sinf(2.49f*q);
    float pulse=sinf(e),swing=cosf(e);
    float lift=.03f*brake+.024f*up+.007f*scoop*pulse;
    a.root+=p.chest.v(.002f*s,lift,.005f*up);
    V brakeW=p.chest.v(s*(.091f+.128f*brake),-.364f+.173f*brake,.081f+.156f*brake);
    V reach=p.chest.v(s*.126f,.317f,.201f);
    V pullW=p.chest.v(s*.231f,-.249f,.102f);
    V paddle=p.chest.v(s*(.192f+.076f*swing*(1-.22f*bob)),-.157f+.137f*pulse-.073f*bob,
                       .151f+.116f*swing+.041f*bob);
    V u=mix(mix(mix(brakeW,reach,up),pullW,pull),paddle,scoop);
    // On the inside of the pair he makes a shorter pull. His outer
    // hand can bring the whole column round, the inner one feathers.
    float inside=i?ramp(.316f,.778f,1.718f,2.11f,q):0;
    u+=p.chest.v(-.138f+.041f*up,-.047f*(1-up),.008f)*inside;
    V palm=mix(p.chest.v(-.49f*s,-.81f,-.55f),p.chest.v(-.24f*s,-1,.52f),up);
    palm=mix(palm,p.chest.v(-s*.241f,-1.f,-.24f+.61f*pulse),scoop);
    V pole=p.chest.v(s*(.91f+.31f*up)*(1-.831f*inside),-.316f,-.682f);
    pole=mix(a.elbow-a.root,pole,step(0,.171f,settle));
    V mark=mix(a.wrist,a.root+u,settle);
    V natural=mark-hinge(a.root,mark,pole,m.upper,m.lower);
    V dir=safe(mix(safe(natural),p.chest.v(.54f*s,.18f*pulse,.891f),.36f*scoop));
    V f=mix(a.dir,dir,settle),in=mix(a.palm,palm,settle);
    elbow(a,m,mark,pole,f,in,.081f+.054f*pulse*scoop,.67f+.17f*swing*scoop);
    a.thumb=.36f+.17f*brake;
}
// Palm-first sculling. The two wrists draw different arcs, pick up the
// water at different depths, then press against it. In the first long
// catch the inside elbow stays near the ribs to make room for Father.
inline void pullWater(Pose&p,int i){
    float t=p.t,q=t-landfall;
    if(q<=.142f)return;
    float s=side(i);
    float phase=q-.051f*s;const Basis&b=p.chest;
    const Measure&m=p.m();auto&a=p.arm[i];
    const float w=step(.142f,.539f,q);
    float brace=ramp(.18f,.652f,.737f,1.079f,phase);
    float reach=ramp(.991f,1.435f,1.538f,2.039f,phase);
    float drive=ramp(1.367f,1.816f,1.951f,2.28f,phase);
    float feather=ramp(1.938f,2.224f,2.326f,2.68f,phase);
    float paddle=step(2.21f,2.835f,phase);
    float breath=step(2.897f,3.66f,q);
    float high=step(3.042f,3.45f,q)*step(3.96f,3.52f,q);
    float around=step(3.703f,4.625f,q);
    float laugh=gauss(t,103.731f,.13f)+.54f*gauss(t,104.082f,.147f);
    float e=(q-2.57f)*8.41f+.973f*s+.49f*sinf(2.92f*q-.032f)+.319f*around;
    float stroke=sinf(e),cover=cosf(e);
    float outside=i?-.81f:1;
    float wing=score(phase,{{.142f,.095f},{.63f,.191f},{.977f,.054f},{1.207f,.023f},
        {1.481f,.068f,.427f},{1.731f,.264f},{1.961f,.212f,-.31f},
        {2.203f,.101f},{2.362f,.118f},{2.697f,.14f}});
    float height=score(phase,{{.142f,-.346f},{.661f,-.151f,.35f},{1.013f,.062f,.664f},
        {1.475f,.351f},{1.658f,.275f,-.801f},{1.914f,-.046f,-1.449f},
        {2.2f,-.338f},{2.513f,-.177f,.783f},{2.783f,-.088f}});
    float thrust=score(phase,{{.142f,.073f},{.657f,.244f},{.913f,.222f},
        {1.248f,.267f},{1.533f,.133f},{1.873f,.222f},{2.247f,.077f},
        {2.52f,.245f},{2.731f,.169f}});
    float inside=i?ramp(.198f,.629f,1.688f,2.286f,q):0;
    float shortStroke=i?ramp(.487f,.872f,1.415f,1.753f,q):0;
    wing-=inside*(.144f-.054f*reach);
    height-=.058f*shortStroke;
    V pull=b.v(s*wing,height,thrust);
    float across=.162f+.105f*cover-.026f*breath+.041f*high;
    float altitude=-.124f+.081f*stroke-.043f*breath-.042f*high;
    float along=.189f-.062f*stroke+.042f*cover-.051f*high;
    across+=.013f*outside*around;altitude+=.017f*around*outside;
    V fin=b.v(s*across,altitude,along);
    V offset=mix(pull,fin,paddle);
    V root=b(s*(m.halfArm-.0031f*reach),.011f*brace+.0217f*reach+.009f*drive
                 +paddle*(.003f+.007f*stroke+.003f*outside*around+.0061f*laugh),
                 .008f*brace+.016f*reach+.008f*paddle*cover);
    V target=root+offset;
    V aim=mix(a.wrist,target,w);
    V steer=b.v(s*(1.073f-.69f*inside),-.623f+.311f*drive+.122f*cover*paddle,
                        -.692f+.212f*reach-.243f*drive+.16f*high);
    V pole=mix(safe(a.elbow-a.root),steer,step(.15f,.424f,q));
    a.root=mix(a.root,root,w);
    V wrist=a.root+limit(aim-a.root,m.reach()-.0015f);
    V upper=hinge(a.root,wrist,pole,m.upper,m.lower);
    V fore=safe(wrist-upper);
    V finger=safe(fore+b.v(s*(.08f+.179f*paddle),.111f*reach-.17f*drive-.122f*feather,
                                  .184f*drive+.215f*paddle-.151f*brace));
    V scoop=b.v(-s*(.618f-.312f*drive),-.781f+.412f*reach,-.573f+.882f*brace-.137f*drive);
    V flutter=b.v(-s*(.59f+.196f*stroke),-.828f-.148f*cover,-.021f-.512f*stroke);
    V normal=mix(scoop,flutter,paddle);
    // As the wrists pass the crown the palm would be edge-on to the
    // water. Carry the hand in the plane of the elbow through this part
    // of the stroke, then pronate into the downward pull.
    if(q>.654f&&q<2.37f){
        V forward=project(cross(safe(cross(upper-a.root,fore)),fore),finger);
        float angle=i?score(q,{{.65f,-119},{.893f,-128.3f},{1.162f,-91.4f,147.f},
             {1.516f,-17.4f},{1.712f,-51.1f,-239.f},{2.123f,-114.11f},{2.357f,-99.11f}}):
             score(q,{{.65f,-83},{.861f,-79},{1.121f,-68.92f},{1.401f,-73.327f},
             {1.811f,-90.47f,-31.33f},{2.048f,-107.1f},{2.36f,-96.73f}});
        normal=mix(normal,rot(forward,finger,s*angle),ramp(.654f,.846f,2.17f,2.37f,q));
    }
    V dir=mix(a.dir,finger,w),palm=mix(a.palm,normal,w);
    elbow(a,m,wrist,pole,dir,palm,.065f+.076f*drive+.047f*feather+.038f*paddle*cover,
          .57f-.24f*drive+.117f*paddle*stroke);
    a.thumb=.34f+.197f*brace-.163f*drive;
}
// A tell, before his laugh. He looks at Papa's stripe and checks the
// same bit of knitting on himself. His fingertip rocks on the welt for
// twelve exposures. His shoulder lets go only after he has looked up.
inline void sameStripe(Pose&p){
    float t=p.t;
    float h=ramp(77.739f,78.416f,78.958f,79.854f,t);
    if(h<=0)return;
    float press=step(78.388f,78.834f,t);
    float arc=hump(h);
    auto&a=p.arm[0];
    Basis band=between(p.hip,p.chest,.369f);
    band.o=mix(p.hip.o,p.chest.o,.392f);
    V at=band(-.122f+.007f*press,.012f-.018f*press,.0941f+.0051f*press);
    V wrist=mix(a.wrist,at,h)+band.v(-.017f,-.014f,.050f)*arc;
    V pole=mix(project(a.elbow-a.root,safe(a.wrist-a.root)),
               band.v(-.839f,-.309f,-.712f),h);
    V aim=mix(a.dir,band.v(.9f,-.134f+.122f*press,.171f+.012f*press),h)+band.f*(.543f*arc);
    V in=mix(a.palm,band.v(.305f,-.148f,-.934f),h);
    a.root+=p.chest.v(.0007f,.0048f,.0087f)*h;
    elbow(a,p.m(),wrist,pole,aim,in,blend(a.curl,.069f,h),.29f+.242f*h);
    a.palmFlat=.985f*h;
    a.thumb=.28f+.076f*h;
}
// The two preparatory dips are his. Father follows three exposures
// late, then two, then just one. They arrive at the edge together.
inline Pose held(float t){
    const Duo d=jumpAt(t);const Jumper&j=d.milo;
    Pose p;p.t=t;auto&m=p.m();Rooftop k(t);
    float q=t-landfall;
    float turn=step(.178f,.713f,q);
    p.chest={j.shoulder,j.right,j.up,j.front};
    p.hip=hips(j,t);
    Plant feet[2];float give=j.dip/.164f;
    for(int i=0;i<2;i++){
        float place0=step(littleLift-(1-i)*.029f,96.812f,t),l=i?81.883f:81.281f,h=i?82.318f:81.772f;
        feet[i]={j.foot[i],place0*(1-.98f*arc(l,h,t)),0};
        V knee=j.thrashing?j.legPole[i]:kneeLine(p,i,give);
        standLeg(p,i,j.foot[i],knee,feet[i].load,(.134f+.412f*give)*place0);
    }
    if(t<=91.66f){
        fitLegs(p,feet,.00043f);
        if(t>90.743f){
            float u=step(90.743f,91.66f,t);
            for(int i=0;i<2;i++){
                V calm=p.hip.f*.55f+feet[i].foot.f*.45f+p.hip.r*(side(i)*.058f);
                standLeg(p,i,j.foot[i],mix(calm,kneeLine(p,i,give),u),feet[i].load,.134f*u);
            }
        }
    }
    p.head=miloAttitude(t,j.dip,j.turn,j.lean).at(j.head);
    // The jaw lifts on the laugh, but the back of his head rolls into
    // the nape. A little of the weight stays down on the second breath.
    float chuckle=ramp(80.793f,81.172f,82.671f,83.261f,t);
    p.head.o+=p.chest.v(.0034f*(k.after-k.burst),
                  -.0071f*chuckle-.0048f*k.burst-.0032f*k.after,.0034f*chuckle);
    for(int i=0;i<2;i++){
        float s=side(i);
        float rise=k.burst+.69f*k.after+.27f*k.last;
        float sweep=i?0:step(96.673f,97.352f,t)*step(98.572f,97.573f,t);
        float meet=i?ramp(91.133f,91.623f,91.694f,92.023f,t):0;
        float swing=-7.48f-29.1f*give+46.1f*sweep+4.71f*k.welcome+9.2f*rise+3.7f*k.watch+11.74f*meet;
        float lateral=4.51f+1.17f*s+59.68f*sweep+6.41f*rise+2.43f*k.human+3.76f*meet;
        float curl=.22f+.047f*s+.13f*k.welcome-.079f*meet-.124f*sweep;
        float fold=13.1f+7.17f*sweep+14.77f*rise+13.95f*meet+5.51f*k.human;
        float roll=-9.37f+22*sweep+29*meet,spread=.29f+sweep*.537f;
        if(t<91.6f){
            // His far shoulder is the one the turn sets moving first.
            // The fingers open a little at the look between the two
            // of them, then curl back before he offers his own hand.
            float wheel=gauss(t,76.649f,.282f)-.49f*gauss(t,77.191f,.264f)
                       -.76f*gauss(t,83.107f,.227f)+.43f*gauss(t,83.588f,.315f);
            float answer=ramp(89.561f,90.141f,90.546f,91.441f,t);
            float notice=gauss(t,89.568f,.232f);
            float soften=ramp(90.131f,90.827f,91.033f,91.592f,t);
            swing+=s*(6.38f*wheel+4.48f*notice)+1.69f*k.shirt
                  +(i?2.18f:-2.77f)*answer+(i?-4.33f:1.44f)*k.after;
            fold+=i?(3.14f*k.shirt+5.20f*soften+3.62f*k.last):2.02f*answer;
            roll+=(i?11.6f:-6.1f)*answer+(i?16.28f:3.91f)*soften+6.11f*wheel;
            curl+=(i?.125f:-.053f)*k.shirt+.102f*notice+(i?-.145f:.134f)*answer;
            spread+=(i?.33f:.019f)*answer+.124f*k.catching;
            lateral+=i?(1.47f*notice+1.71f*soften):.62f*wheel;
        }
        standArm(p,i,swing,lateral,fold,curl,spread,roll);
        if(t<91.616f)sleeve(p,k,i);
        if(q>-.067f&&q<.539f)swimArms(p,i);
        if(q>.142f)pullWater(p,i);
        // His left hand passes the hem twice, on seeing his father
        // and coming down from the laugh. The right is quite still
        // by the time he reaches across.
        float giveWay=i?score(t,{{75.5f,1.95f},{76.401f,1.83f},{76.891f,0},
             {82.56f,0},{83.31f,1.86f},{84.17f,2.06f},{86.644f,2.34f},
             {89.397f,2.12f},{90.13f,0}}):
            score(t,{{75.5f,5.36f},{76.33f,5.43f},{76.937f,6.283f},{77.427f,5.31f},
             {78.114f,6.99f},{78.827f,6.971f},{79.478f,5.628f},{80.391f,5.95f},
             {81.148f,6.89f},{81.316f,5.67f},{81.59f,0},{82.82f,0},
             {83.202f,5.33f},{84.274f,4.73f},{85.593f,5.271f},{87.788f,4.92f},
             {89.322f,5.261f},{89.907f,3.857f,-5.71f},{90.515f,0},{93.61f,0},
             {94.167f,4.98f},{94.991f,5.33f},
             {96.013f,5.17f},{96.444f,0},{98.123f,0},{98.557f,6.476f},
             {98.72f,4.63f},{98.98f,0}});
        carry(p,i,giveWay);
    }
    sameStripe(p);
    leadingArm(p);
    takeHand(p,d);
    carry(p,1,.77f*ramp(98.538f,98.587f,98.717f,98.829f,t));
    voice(p,d,k);
    return p;
}
} // namespace milo
