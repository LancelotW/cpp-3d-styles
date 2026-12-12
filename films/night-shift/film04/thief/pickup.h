#pragma once
#include "shadows.h"
#include "../shore/camera.h"
namespace thief {
using coast::Shot;
using coast::center;
struct Take {
    Shot shot;
    explicit Take(Shot q):shot(q){}
    Camera lens(int w,int h,const Blocking&b)const{
        float s=shot.seconds;
        Camera base=shot.lens(w,h,b);
        if((shot.id==0&&s<4.01f)||shot.id==8||(shot.id==9&&s<65.82f)||shot.id==11)return base;
        V point=base.p+base.f*base.focus;
        V aim=point,eye=base.p,sharp=point;
        float lens=base.F/w,roll=0,iris=base.iris,blend=1;
        if(shot.id==0){
            // Give the operator a little lead room on the left. The burst
            // outruns the pan. The lens overshoots slightly on the recovery.
            float fan=ss(4.23f,6.274f,s),release=ss(6.51f,7.94f,s);
            float open=fan*(1-.58f*release);
            float strike=ss(5.74f,6.324f,s)*ss(6.844f,6.452f,s);
            float jerk=gaussian((s-6.347f)*17)-.4f*gaussian((s-6.454f)*14.f);
            float track=(.972f*ss(6.018f,6.47f,s)+1.297f*ss(6.28f,6.886f,s))*(1-.76f*ss(6.97f,7.941f,s));
            blend=ss(4.076f,4.836f,s);
            auto&hero=b.crabs[0];V face=pupil(hero);
            V c=center(b.shells[0]);
            aim=mix(c,face,.44f)+flank*(.092f-.220f*open-track-.119f*jerk);
            aim.y=1.018f+.553f*open+.064f*jerk+.047f*sinf(2.75f*s);
            eye=base.p-flank*(.719f*track+.257f*open);
            eye.y+=.427f*open+.109f*strike;
            lens=mix(lens,1.039f,fan*(1-.575f*release));
            sharp=mix(face,miss()+Y*.42f,.7f*strike);
            iris=.114f-.025f*open;
            roll=-.007f-.023f*track+.016f*jerk;
        }else if(shot.id==9){
            float stop=ss(65.97f,68.326f,s);
            float tip=ss(67.241f,68.871f,s);
            float lift=ss(69.161f,69.981f,s);
            float backHome=ss(69.83f,71.876f,s);
            float rack=ss(68.176f,68.835f,s)*ss(71.215f,69.854f,s);
            float head=ss(68.537f,69.186f,s)*ss(70.584f,69.818f,s);
            float jerk=gaussian((s-68.87f)*23)-.45f*gaussian((s-68.962f)*21);
            float drift=sin(1.351f*s)+.33f*sinf(3.812f*s);
            V cs=center(b.shells[1]);
            V ctr=V(-14.876f,0,1.127f);
            V hero=pupil(b.crabs[0]);
            auto& fixed=originalCap();
            V close=cs+back*.112f;
            V paired=ctr+back*(.102f+.159f*tip-.217f*lift)+across*.131f;
            aim=mix(mix(cs,hero,.46f),paired,stop);
            aim=mix(aim,close,backHome);
            aim.y=1.002f+.104f*stop+.086f*tip+.117f*head+.154f*lift-.416f*backHome
                  +.027f*drift+.043f*jerk;
            eye=mix(base.p,ctr-across*(9.46f+.283f*tip)+back*(-.395f+.488f*tip),stop);
            eye=mix(eye,close+V(-7.1f,0,-5.067f),backHome);
            eye.y=mix(base.p.y,2.55f+.576f*tip-.31f*head-.53f*lift-.354f*backHome,stop);
            lens=mix(lens,1.085f-.058f*tip-.024f*head+.278f*backHome,stop);
            V clam=bitePoint(fixed);
            V beak=bitePoint(b.shells[0]);
            V target=mix(clam,beak,ss(tap,pinch,s)*ss(70.231f,69.618f,s));
            sharp=mix(mix(hero,cs+un(eye-cs)*.86f,ss(68.199f,68.529f,s)),target,rack);
            roll=.015f-.036f*tip+.019f*lift+.011f*jerk;
            iris=.122f-.023f*tip+.034f*backHome;
            blend=ss(65.832f,67.611f,s);
        }else if(shot.id==10){
            float ask=ss(72.24f,74.727f,s)*ss(77.914f,75.448f,s);
            base.F*=1+.109f*ask;
            base.iris*=1-.172f*ask;
            return base;
        }else return base;
        float ax=.00179f*sinf(1.309f*s+.21f)+.000627f*sinf(4.82f*s)+.000477f*(noise(s*6.536f,18)-.5f);
        float ay=.00118f*sinf(1.878f*s+.6f)+.000681f*sinf(3.729f*s)+.000671f*(noise(s*8.006f,27)-.5f);
        aim+=(base.r*ax+base.u*ay)*(len(aim-eye)/lens);
        Camera cam(w,h,eye,aim,lens,roll);
        cam.focus=dot(sharp-eye,cam.f);
        cam.iris=iris;
        if(blend<.99999f){
            cam.p=mix(base.p,cam.p,blend);
            cam.f=un(mix(base.f,cam.f,blend));
            cam.u=un(cross(cam.f,mix(base.r,cam.r,blend)));
            cam.r=un(cross(cam.u,cam.f));
            cam.focus=mix(base.focus,cam.focus,blend);
            cam.iris=mix(base.iris,cam.iris,blend);
            cam.F=mix(base.F,cam.F,blend);
        }
        return cam;
    }
};
}
