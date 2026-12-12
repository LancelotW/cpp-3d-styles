#include "path.h"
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
        quake=.035f+.094f*smooth(80.46f,81.5f,t)+.214f*smooth(81.714f,82.426f,t)
             +.227f*pulse(t,80.741f,.074f)+.284f*pulse(t,82.033f,.059f)+.32f*pulse(t,82.516f,.12f);
        slide=1.37f+.914f*smooth(81.728f,82.616f,t);
        jerk=.294f*smooth(81.78f,82.782f,t);
        // Leave the optical carrier and grain track aligned with the
        // first exposure of the discovery, at ordinary 24 fps.
        if(t>83.42f){
            float seat=smooth(83.42f,84.619f,t);
            quake=lerp(quake,.035f+.157f+.52f,seat);
            jerk=lerp(jerk,1.f,seat);
        }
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
    if(a.shot==BLAST)a.fire*=1-.183f*pulse(t,81.477f,.075f)+.193f*pulse(t,81.924f,.113f)-.327f*smooth(82.019f,82.05f,t);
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
    if(a.shot==BLAST){
        a.keyColour=V(.247,.274,.338)*(.968f-.930f*smooth(80.421f,81.13f,t));
        float turning=smooth(82.016f,82.486f,t);
        a.kicker=norm(V(.83,.436,-.132)+V(-.423f,.289f,.376f)*turning);
    }
}
Beat cues(Shot shot,double t){
    Beat a{};a.t=t;a.shot=shot;
    const auto&s=info(shot);a.u=sat(float((t-s.start)/(s.count/24.)));
    a.recipe={shot,t,shot==STAMP?0.f:shot==OVEN?smooth(15.f,23.92f,float(t)):1.f,
        shot==STAMP?smooth(2.28f,3.03f,float(t)):1.f,gallery(shot),1};
    a.mark=mark(a.recipe);
    breadAndWine(a);
    a.cam=following(a,a.cam);
    return a;
}
}
