#include "peel.h"
namespace pompeii {
// World axes in centimetres. Film time, including the exterior cuts, never
// jumps in the mechanics. The peel and the loaf ride the same transform.
static Camera shoot(V eye,V aim,V sharp,float angle,float fstop,float roll=0,float x=.5f,float y=.5f){
    return {eye,aim,angle,dot(sharp-eye,norm(aim-eye)),fstop,roll,x,y};
}
static V motion(float t){
    return {sinf(27.4f*t)+.43f*sinf(53.6f*t+.3f),.75f*sinf(32*t+.212f)+.39f*cosf(57*t),cosf(21.2f*t)-.45f*sinf(41*t)};
}
static void emblem(Beat&a) {
    float t=a.t;
    V up=norm(cross(a.mark.down,a.mark.right));
    T head(a.mark.p,a.mark.right,up,a.mark.down);
    float torque=-.014f*pulse(t,2.24f,.135f)+.041f*pulse(t,2.51f,.189f)-.021f*pulse(t,2.79f,.123f);
    float breakaway=.096f*smooth(2.275f,2.543f,t)-.034f*smooth(2.56f,2.65f,t)+.21f*smooth(2.627f,2.983f,t);
    float upstroke=lerpAt(2.67f,5.79f,t-.191f*smooth(3.047f,4.49f,t));
    float snap=.122f*fall(t-2.84f,.159f);
    a.press=head*at({2.31f*upstroke*upstroke-.048f*pulse(t,2.75f,.25f),breakaway+5.174f*upstroke+snap,-.185f*upstroke})*
            ry(torque+.162f*upstroke)*rz(.014f*torque-.142f*upstroke+.029f*pulse(t,2.79f,.19f))*rx(.119f*upstroke);
    float f=smooth(.08f,6.84f,t),q=smooth(1.74f,6.68f,t);
    V eye=a.mark.p+V(5.36f-6.18f*f,5.76f+6.62f*q,17.61f-6.05f*q);
    V aim=a.mark.p+V(-.109f*q,.574f*(1-f)+.217f*pulse(t,3.75f,.883f),-.013f-.117f*f);
    V focus=mix(a.press({-.75f,.347f,.94f}),a.mark.p+a.mark.right*(-.884f)+a.mark.down*(-.353f),smooth(2.52f,4.14f,t));
    a.cam=shoot(eye,aim,focus,lerp(23.881f,22.411f,q),.355f-.067f*f,.019f-.026f*f);
    a.light=norm(V(-.746f,.494f,-.354f));a.keyColour={2.61,1.817,.985};
    a.kicker=norm(V(.593f,.46f,-.773f));a.gain=1.02f;
}
static void bake(Beat&a){
    float t=a.t,u=a.u,v=smooth(0,1,u);
    a.fire=.918f+.087f*sinf(t*5.9f)+.069f*sinf(t*13.15f-1)+.04f*cosf(t*25.7f);
    if(a.shot==OVEN){
        V eye{-12.39f+21.495f*u,4.881f+7.416f*v+.19f*sinf(u*5),33.2f-5.243f*v};
        V aim{1.67f-2.04f*v,3.79f-.999f*v,-.72f+1.97f*v};
        V sharp=mix(V(2.1,2.3,6.33),V(-.61,5.17,5.68),smooth(.12f,.72f,u));
        a.cam=shoot(eye,aim,sharp,58.19f-2.781f*v,.318f-.049f*v,.016f*cosf(u*4.36f));
    }else{
        float draw=lerpAt(34.53f,39.9f,t),lift=smooth(34.68f,36.5f,t);
        float catchUp=smooth(34.04f,34.59f,t);
        float z=71.77f*draw+.22f*catchUp;
        float jolt=pulse(t,34.155f,.086f)+.48f*pulse(t,34.365f,.081f);
        float k=smooth(34.04f,34.23f,t)*expf(-max(0.f,t-34.15f)*5.83f);
        float rock=(.022f*sinf(38*t)+.017f*cosf(t*23))*k;
        float yaw=-.017f+.009f*sin(6*t)*lift+.042f*draw;
        float roll=lift*(.026f*sin(5*t)+.041f*draw);
        float scrape=smooth(30.62f,32.747f,t),pull=smooth(32.748f,34.143f,t);
        float nose=lerp(37.8f,8.914f,scrape)-21.913f*pull;
        float jump=.125f*jolt*.62f;
        float x=-.176f*(1-pull)+.517f*lift*sinf(t*3.132f);
        T platform=at({x,lift*(3.64f+1.427f*draw+.397f*sinf(4.17f*t))+jump,z})*
                   ry(yaw)*rz(roll)*rx((-.091f*draw+.030f*sinf(3.91f*t))*lift);
        a.paddle=platform*at({0,0,nose});
        // Upper surface of the blade is a single shallow, load-bearing ramp.
        // In the insertion its far and near contact points tip the base.
        float early=max(0.f,upperDeck(8.674f-nose)),far=max(0.f,upperDeck(-8.674f-nose));
        float rise=.5f*(early+far),pitch=-atanf((early-far)/17.348f);
        float engage=smooth(9.3f,-.317f,nose);
        T carry=platform*at({0,rise,0})*rx(pitch+rock);
        a.loaf=at(mix(V(),carry.p,engage))*ry(yaw*engage)*rz(roll+rock*.68f)*rx(pitch+rock+(-.091f*draw+.030f*sinf(3.91f*t))*lift);
        a.jolt=jolt;
        float orbit=smooth(31.06f,38.9f,t);
        float riseOut=smooth(36.537f,39.976f,t);
        V eye{18.132f-40.7f*orbit+9.281f*riseOut,6.15f+9.842f*orbit+12.873f*riseOut,29.06f+z+3.52f*orbit};
        V aim=mix(V(.783f,2.29f,1.627f),a.loaf({-.54f,3.053f+.891f*draw,.615f+1.62f*draw}),smooth(33.2f,35.1f,t));
        float knock=.116f*pulse(t,39.56f,.193f)+.076f*jolt;
        a.cam=shoot(eye+motion(t)*knock,aim+motion(t*.91f)*knock*.499f,
                    mix(a.loaf({.59f,1.81f+3.31f*lift,6.932f}),a.loaf(a.mark.p+V(-.537f,0,-.412f)),riseOut),54.437f-.579f*orbit,.382f+.043f*orbit-.071f*riseOut,.023f*(-1+2*orbit)+.0043f*sinf(t*3.57f)*lift);
        a.crossing=smooth(13.2f,38.8f,z);
        a.fire*=.609f+.057f*noise(11*t,2);
    }
    a.light=norm(mix(V(.76,.39,-.55),V(-.811,.517,-.271),a.crossing));
    a.kicker=norm(mix(V(-.64,.53,.481),V(.569,.302,-.665),a.crossing));
    a.keyColour=mix(V(3.412,.865,.173)*a.fire,V(3.127,2.041,1.01),a.crossing);
    a.gain=1.065f;
}
static void breadAndWine(Beat&a){
    float t=a.t,u=a.u;
    bool eveningLight=evening(a.shot);
    float quake=0,slide=0,jerk=0;
    if(a.shot==TABLE)quake=.031f*pulse(t,43.37f,.287f);
    if(a.shot==TREMOR){
        quake=.052f+.12f*pulse(t,66.3f,.32f)+.268f*pulse(t,67.648f,.485f)+.291f*pulse(t,69.291f,.144f);
        slide=smooth(67.09f,68.37f,t)+.371f*smooth(69.27f,70.f,t);
    }
    if(a.shot==BLAST){
        quake=.035f+.157f*smooth(80.46f,81.5f,t)+.52f*smooth(81.714f,82.426f,t);
        slide=1.37f+3.786f*smooth(81.61f,83.42f,t);
        jerk=smooth(81.78f,83.58f,t);
    }
    a.jolt=quake;
    a.desk=at(motion(t)*quake)*rz(quake*.012f*sinf(29*t))*rx(-.008f*quake*cosf(23*t));
    a.loaf=a.desk*at({2.01f+.646f*jerk,0,.79f+1.17f*jerk})*ry(-.121f+.145f*jerk);
    a.cupShake=quake*sqrt(abs(sinf(17.13f*t)));
    a.cup=a.desk*at({-14.446f-.362f*slide,0,7.834f+slide*.597f})*ry(-.108f-.186f*slide);
    a.lamp=a.desk*at({-16.59f-.629f*jerk,0,-7.651f+1.72f*jerk})*ry(.91f-.251f*jerk);
    a.lampTip=a.lamp({0,7.238f,5.127f});
    a.tray=a.desk*at({20.13f+.784f*slide,.079f,2.52f+1.87f*jerk})*ry(-.508f+.218f*jerk);
    a.fire=(!eveningLight||t>=82.05f)?0:1+.105f*sinf(6.282f*t)+.063f*sinf(24*t)+.037f*cosf(39.61f*t);
    a.order=t>=80?smooth(81.26f,82.109f,t):0;
    if(a.shot==BLAST)a.fire*=1+.792f*pulse(t,81.908f,.153f);
    if(a.shot==TREMOR){
        float q=smooth(.027f,.95f,u);
        V eye{-20.639f+9.541f*q,17.89f+2.824f*q,38.541f-.53f*q};
        V aim=mix(V(-12.97,3.821,3.79),V(-13.42,3.621,4.1),q);
        float shift=smooth(65.08f,66.8f,t)-smooth(68.23f,69.517f,t);
        V target=mix(a.lampTip,a.cup({-.477f,4.117f,1.53f}),shift);
        eye.z+=2.841f*shift;aim.y+=.522f*smooth(68.27f,69.124f,t)-.974f*shift;
        a.cam=shoot(eye+motion(t*.842f)*quake*.637f,aim+motion(t*1.051f)*quake*.316f,target,
                     45.57f-.926f*q+2.37f*shift,.276f,.056f+.039f*quake*sinf(21*t));
    }else{
        float p=smooth(-.147f,1.176f,u);
        V eye{9.317f-17.756f*p,14.01f+7.3f*p,53.011f-6.251f*p};
        V aim{1.324f-2.972f*p,3.774f-.319f*p,.531f};
        V focus=mix(V(2.2,5.6,4.75),a.cup({1.33,4.431,1.14}),.842f*smooth(41,43,t)*(1-smooth(44.7f,46.8f,t)));
        a.cam=shoot(eye+motion(.71f*t)*quake*.834f,aim+motion(.83f*t)*quake*.857f,
                    focus,57.39f-.482f*p,.456f-.044f*p,.007f-.019f*p+.052f*jerk*sinf(t*11));
    }
    a.light=norm(eveningLight?V(-.81,.43,-.45):V(-.672,.54,-.457));
    a.kicker=norm(V(.67,.316,-.69));
    a.keyColour=eveningLight?V(.347,.391,.593)*(.387f+1.878f*a.order):V(3.311,2.212,1.026);
    a.gain=eveningLight?1.2f:1.186f;
}
static void years(Beat&a){
    float t=a.t,u=a.u,v=smooth(-.18f,1.09f,u);
    if(a.shot==COAL||a.shot==NAME){
        V n=norm(cross(a.mark.down,a.mark.right)),p=a.mark.p;
        T h(p,a.mark.right,n,a.mark.down);
        if(a.shot==COAL){
            V q=h({lerp(-2.136f,.447f,v),-.025f,-.291f+.159f*sinf(4.56f*u)});
            V eye=q+h.vec({-3.46f+1.7f*v,2.672f+2.987f*v,9.763f-.982f*v});
            a.cam=shoot(eye,q,q,10.27f+3.02f*v,.473f,.127f-.108f*v,.509f,.501f);
            a.cam.focus-=1.43f*(1-smooth(85.573f,88.864f,t));
            a.light=norm(h.vec({.824f,.208f+.169f*v,-.521f}));
            a.keyColour=V(2.485,2.796,3.091)*(1+.673f*fall(t-90,.073f));
            a.gain=.415f+1.16f*smooth(85.27f,89.218f,t);
        }else{
            V eye=h({-1.424f+2.317f*v,16.024f-.711f*v,6.508f-.926f*v});
            V target=h({0,0,-.039f});
            float w=lerp(1.403f,1.191f,v)*a.mark.width;
            float angle=2*atanf(.5f*w/length(eye-target))/deg;
            a.cam=shoot(eye,target,h({-.592f,-.054f,-.404f+.292f*v}),angle,.187f,.017f-.021f*v,.481f,.39f);
            float slew=smooth(118.13f,130.59f,t);
            a.light=norm(h.vec({-.918f+.692f*slew,.319f+.167f*sinf(v*pi),-.271f-.617f*slew}));
            a.keyColour=V(2.79,2.89,3.013);
            a.gain=1.719f;
        }
    }else if(a.shot==CASE){
        // The macro surviving in the first frame is in the glass already.
        // A true move backwards uncovers the room and the next generation.
        float pull=lerpAt(95.02f,104.672f,t);
        V eye=mix(V(-7.83f,7.151f,33.391f),V(6.481f,12.775f,94.4f),pull);
        V target=mix(V(.583f,3.345f,.914f),V(-3.074f,8.108f,0),pull);
        float width=19.33f+44.71f*pull;
        float field=2*atanf(.5f*width/length(eye-target))/deg;
        V sharp=mix(V(0,3.672f,5.268f),V(-.027f,3.74f,-.326f),pull);
        a.cam=shoot(eye,target,sharp,field, .417f+1.46f*pull+.78f*smooth(100.14f,102.42f,t),-.0114f+.015f*pull);
        a.light=norm(V(-.724,.647,-.389));a.keyColour={3.85,3.743,3.28};a.gain=1.731f;
    }else{
        // Across the acrylic lip. Focus rests on a small card long enough
        // to read it, hands the eye to the loaf, and then the actual mark.
        float g=lerpAt(103.45f,114.78f,t),move=lerpAt(110.74f,114.76f,t);
        V target=V(-6.71f+.39f*g,2.756f+.34f*g,2.896f-.73f*g)+V(4.08f,1.281f,-.12f)*move;
        V eye=V(-11.748f+6.577f*g,29.351f+3.621f*g,49.803f-.927f*g)+V(2.911f,.576f,-1.574f)*move;
        V look=mix(V(-17.7f,3.491f,5.71f),V(0,4.017f,2.38f),smooth(110.7f,113.51f,t));
        float width=42.36f-1.256f*g-4.067f*move;
        a.cam=shoot(eye,target,look,2*atanf(.5f*width/length(eye-target))/deg,
                    .079f+.244f*move,.006f-.0104f*g);
        a.light=norm(V(-.717f+.283f*g,.63f,-.517f));a.keyColour={3.379,3.254,2.873};a.gain=1.79f;
    }
    a.kicker=norm(V(.81f,.157f,+.568f));
}
Beat cues(Shot shot,double t){
    Beat a{};a.t=t;a.shot=shot;
    const auto&s=info(shot);a.u=sat(float((t-s.start)/(s.count/24.)));
    a.recipe={shot,t,shot==STAMP?0.f:shot==OVEN?smooth(15.f,23.92f,float(t)):1.f,
        shot==STAMP?smooth(2.28f,3.03f,float(t)):1.f,gallery(shot),1};
    a.mark=mark(a.recipe);
    if(shot==STAMP)emblem(a);
    if(mantel(shot))bake(a);
    if(meal(shot))breadAndWine(a);
    if(gallery(shot))years(a);
    return a;
}
}
