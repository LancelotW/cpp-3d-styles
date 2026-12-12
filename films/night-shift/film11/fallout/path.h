#pragma once
#include "loaf.h"
namespace pompeii {
inline Camera following(const Beat&a,Camera dinner){
    float t=float(a.t);
    if(a.shot==BLAST){
        // Stay on the old centreline and travel with the pressure front.
        float c=smooth(80.32f,81.888f,t)*(1-smooth(82.412f,83.811f,t));
        float d=smooth(81.721f,82.549f,t)*(1-smooth(82.518f,83.814f,t));
        dinner.eye+=V(2.091f,1.72f,2.31f)*c+V(-1.47f,-2.91f,.926f)*d;
        dinner.aim+=V(-1.756f,1.01f,-1.57f)*c+V(1.29f,-1.47f,.13f)*d;
        dinner.roll+=.021f*c-.084f*d;
        dinner.angle+=2.74f*c;
        dinner.focus+=2.531f*c;
        dinner.aperture-=.122f*c;
        return dinner;
    }
    if(a.shot!=TREMOR)return dinner;
    // The operator turns at the sound on the other side of the room.
    // As the runner disappears, return to the trembling circle of wine.
    float u=t-65.f,follow=lerpAt(65.328f,66.899f,t);
    float walk=u-.212f*follow;
    float drop=smooth(66.396f,67.421f,t);
    V eye{11.772f-13.63f*walk,13.123f+2.53f*follow,53.631f-1.69f*u};
    eye+=V(.103f*sinf(t*22.7f),.073f*cosf(t*19.72f),.103f*sinf(t*29.2f))*(1+2*smooth(.8f,1.49f,u));
    V aim{56.128f-58.637f*follow-4.f*walk,42.62f+3.086f*follow,-58.18f};
    float roll=-.019f+.031f*follow-.064f*pulse(t,66.891f,.213f);
    // Keep the wall vertical as long as possible under the rising eye line.
    V wall=norm(aim-eye),cup=norm(dinner.aim-dinner.eye);
    float pull=smooth(66.426f,67.382f,t);
    float focus=lerp(1.f/length(aim-eye),1.f/dinner.focus,pull);
    V point=mix(eye,dinner.eye,drop),axis=norm(mix(wall,cup,drop));
    Camera c={point,point+axis*51.f,lerp(75.11f-6.07f*follow,dinner.angle,drop),
          1.f/focus,lerp(.657f,dinner.aperture,drop),lerp(roll,dinner.roll,drop)};
    float uncover=smooth(68.138f,70.251f,t);
    c.eye+=V(-4.618f,-3.245f,5.446f)*uncover;
    c.aim+=V(-3.778f,.487f,2.074f)*uncover;
    c.angle+=6.861f*uncover;
    c.focus+=3.923f*uncover;
    return c;
}
}
