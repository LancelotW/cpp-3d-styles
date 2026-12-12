#pragma once
#include "wrack.h"
namespace lowtide {
inline V eyes(const CrabPose& c,float k){
    return c.p+c.rot(V(.002f,.424f-tuck(k)-.081f*(1-c.eyes),.192f))*c.D;
}
inline Camera shoot(const Slate& cue,int w,int h,const Blocking& b){
    auto &c=b.crabs[0];auto &cap=b.shells[0];
    float k=cue.k,s=cue.now(),f=cue.local(),t=cue.progress();
    V target,eye,sharp;
    float F=1.43f,ap=.13f,roll=0;
    V gaze=eyes(c,k);
    if(cue.shot==NAKED){
        // At first even the brown hooks on the exposed tail are in reach.
        // Let the eye catch the shadow before the operator picks up the bill.
        float view=ss(3,39,f);
        float sweep=pulse(f,40,66,78,109);
        float strike=pulse(f,53,66,74,89);
        float panic=ss(52,68,f)*ss(80,74,f);
        float bolt=ss(75,106,f);
        float jerk=gaussian((f-65.81f)/1.08f)-.411f*gaussian((f-68.18f)/1.51f);
        V p=pose(k-3.6f).p;
        target=mix(c.p,p,.31f+.56f*ss(53,68,f));
        target+=V(.164f+.117f*view-.514f*sweep-.356f*panic+.279f*bolt-.116f*jerk,0,.085f-.11f*view);
        target.y=.549f+.026f*view+.517f*sweep+.054f*strike+.041f*jerk+.023f*bolt;
        float rot=.119f+.206f*view-.018f*sweep+.096f*bolt;
        float dist=7.384f-.354f*view+2.203f*sweep+.981f*bolt;
        eye=target+facing(rot)*dist;
        eye.y=1.739f-.534f*view+.412f*sweep-.209f*bolt+.031f*sinf(s*2.46f);
        F=1.746f+.063f*view-.851f*sweep-.396f*bolt;
        V exposed=c.p+c.rot({-.02f,.21f,-.171f})*size;
        sharp=mix(exposed,gaze,.396f+.604f*ss(3,27,f));
        sharp=mix(sharp,stab()+Y*.27f,.579f*strike);
        ap=.121f-.039f*strike+.013f*bolt;
        roll=-.019f+.029f*view-.039f*sweep+.017f*jerk+.0049f*sinf(s*3.f);
    }else if(cue.shot==SCRAMBLE){
        // Skim the wet sand with him. The shot arrives at the leaf just
        // ahead of the crab. Only once the leaf has gone do we push in.
        float arrive=ss(2,33,f);
        float leave=ss(59,73,f);
        float search=ss(70,117,f);
        float release=ss(126,145,f);
        float lost=ss(64,78,f);
        float slip=gaussian((f-65.4f)*.267f);
        V at=pose(k+.8f-3.21f*release).p;
        V mark=wrack+V(.121f,0,.003f);
        target=mix(at+V(.943f-.925f*lost,0,.16f),mark,arrive*(1-leave));
        target+=V(-.119f*search+.121f*slip+.035f*sinf(s*2.97f)+.412f*release+.212f*ss(112,127,f),0,-.142f*search);
        target.y=.570f+.073f*arrive+.116f*slip-.037f*search-.027f*release;
        float yaw=.248f-.109f*arrive-.253f*search+.215f*release;
        float dist=7.971f-.471f*arrive-.911f*search+.216f*release;
        eye=target+facing(yaw)*dist;
        eye.y=.742f-.236f*arrive+.492f*search-.11f*release+.033f*sinf(s*2.691f);
        F=1.286f+.025f*arrive+.252f*search-.186f*release;
        float focusLeaf=pulse(f,36,54,64,72);
        sharp=mix(gaze,leafEdge(min(k,182.f)),focusLeaf*.39f);
        sharp=mix(sharp,c.tipSmall,pulse(f,79,86,92,99)*.41f);
        ap=.127f+.031f*arrive-.032f*search;
        roll=.006f-.028f*arrive+.032f*search-.027f*release+.012f*slip;
    }else{
        // A glimpse past the near shoulder, then a deliberate descent to
        // put the black slot under the cap exactly at the height of the lens.
        float enter=ss(2,39,f),curl=ss(26,61,f);
        float quiet=ss(53,81,f),arc=ss(17,79,f);
        float peer=ss(68,88,f),run=ss(93,118,f);
        float snap=gaussian((f-59.f)*.883f);
        V center=shellCenter(cap);
        V front=grip(cap,-.041f);
        V cabin=mix(center,front,.294f);
        V crab=mix(c.p,gaze,.49f);
        target=mix(cabin,crab,.473f-.119f*enter-.307f*curl+.142f*run);
        target+=V(.031f-.054f*curl-.054f*quiet+.121f*run-.15f*ss(103,117,f),0,0);
        float pitchUp=pulse(f,28,37,49,57);
        target.y=.611f+.073f*enter-.154f*curl-.101f*quiet+.124f*peer+.517f*run+.026f*snap+.192f*pitchUp;
        float yaw=.245f+.149f*enter-.322f*arc+.129f*run;
        float dist=8.881f-.847f*enter-.889f*curl-.344f*quiet+1.461f*run+.307f*pitchUp;
        eye=target+facing(yaw)*dist;
        eye.y=1.808f-.491f*enter-.486f*curl-.414f*quiet+.794f*run;
        F=1.138f+.134f*enter+.223f*curl+.211f*quiet-.409f*run-.153f*ss(95,108,f);
        V mark=grip(cap,-.24f);
        sharp=mix(gaze,mark,.297f+.687f*ss(0,21,f));
        sharp=mix(sharp,cap.p+facing(cap.yaw)*1.078f,ss(42,66,f));
        sharp=mix(sharp,gaze,ss(90,105,f));
        float sound=pulse(f,68,74.5f,81.2f,87.6f);
        V markTip=cap.p+facing(cap.yaw)*1.859f-across(cap.yaw)*.367f;
        sharp=mix(sharp,markTip,.852f*sound);
        ap=.068f+.035f*enter+.049f*quiet-.045f*run-.078f*sound;
        roll=-.011f-.017f*enter+.033f*arc-.037f*run+.007f*snap;
    }
    // A breathing operator, very long macro lens, very short focus travel.
    V right=un(cross(Y,target-eye)),up=un(cross(target-eye,right));
    float au=.00119f*sinf(s*1.493f+.66f)+.000413f*sinf(4.233f*s)+.000497f*(noise(4.89f*s,12.f)-.5f);
    float av=.00102f*sinf(1.91f*s-.61f)+.000471f*sinf(4.672f*s)+.000401f*(noise(5.69f*s,24.f)-.5f);
    target+=(right*au+up*av)*(len(target-eye)/F);
    Camera cam(w,h,eye,target,F,roll);cam.iris=ap;
    cam.focus=dot(cam.f,sharp-eye);
    return cam;
}
inline const V runline=un(V(.889f,0,.458f)),waterline=cross(runline,Y);
inline thief::Strike bird(float k){
    float t=k-STRIKE;
    thief::Strike q(thief::peck+clip(t/24.f,-.391f,.693f));
    q.enter=k>47&&k<87;
    // The head drops, pauses at the sand and jabs once with the lower
    // mandible still a little below the upper. The eye follows the escape.
    float d=sat((t+8.82f)/8.82f);
    float fall=5.27f*(1-d*(.428f+.572f*d));
    float back=ss(8.52f,18.71f,t),look=ss(1.47f,6.24f,t);
    float pain=sinf(1.72f*max(0.f,t))*expf(-.486f*max(0.f,t));
    float h=fall-.049f+.266f*ss(.21f,3.38f,t)+.055f*pain+.139f*look+5.193f*back*back;
    q.attack=.411f+.352f*ss(-9.1f,-3.62f,t)-.317f*ss(-3.53f,1.39f,t)
       -.132f*look+.288f*back+.024f*pain;
    q.azimuth=.184f+.121f*look-.153f*back;
    q.roll=-.107f+.161f*look-.183f*back;
    q.gap=.007f+.554f*pulse(t,-8.8f,-3.86f,-2.42f,.02f)
        +.244f*pulse(t,.63f,3.18f,6.73f,10.04f);
    q.target=stab()+Y*h-runline*(.683f*fall+.027f*ss(.03f,3.11f,t)-.197f*look+2.329f*back)
       +waterline*(.091f*fall-.236f*look+.437f*back);
    V n=un(-runline*cosf(q.attack)+Y*sinf(q.attack)+waterline*q.azimuth);
    V v=turn(un(runline*sinf(q.attack)+Y*cosf(q.attack)),n,q.roll);
    q.skull={q.target,n,v,un(cross(n,v))};
    q.articulate();
    return q;
}
}
