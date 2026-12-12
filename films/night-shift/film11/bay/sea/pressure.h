#pragma once
#include "../api.h"

namespace littoral {

// A gust just in front of the low cloud. It wrinkles and dims the surface
// before the cloud arrives, without raising a wall of water. The same world
// position is used by the volume renderer in the atmosphere department.
struct Pressure {
    float front=FAR,seconds=0;
    Pressure(const Stage&g):seconds(g.s){
        if(g.shot==SURGE&&g.s>77.69f)front=vesuvio::Bank::frontZ(g.s)-12.f;
    }
    inline void reach(V p,V&w,float&white,float&light)const{
        if(front>=FAR-.1f)return;
        float q=p.z-front-.38f*p.x/(1.f+.0045f*abs(p.x));
        if(q< -21.f||q>32.f)return;
        float wind=noise(.174f*p.x,.241f*p.z+seconds*.91f,13674);
        float eddy=noise(.47f*p.x-.61f*seconds,.602f*p.z+seconds*1.3f,13675);
        q+=6.1f*(wind-.5f)+2.21f*(eddy-.5f)+1.9f*sinf(p.x*.287f);
        float wake=ss(-13.f,-1.73f,q)*ss(23.1f,6.73f,q);
        float hull=ss(-5.83f,.37f,q)*ss(12.31f,2.49f,q);
        float crest=ss(3.3f,.38f,abs(q+4.27f));
        float pitch=2.32f*p.z+.194f*p.x+5.11f*seconds+2.45f*wind;
        float ridge=sinf(pitch);
        float whip=sin(1.37f*p.x-.91f*p.z+2.39f*seconds);
        float edge=ss(-.26f,.91f,.73f*ridge+.27f*whip);
        float fiber=noise(1.87f*p.x,3.21f*p.z+2.16f*seconds,14136);
        float c=1.f+wake*(.33f+.32f*wind);
        w.x=w.x*c+.061f*wake*whip;
        w.z=w.z*c+.096f*wake*cosf(pitch)-.044f*crest;
        w.y+=wake*(.031f*ridge-.026f)+.018f*crest;
        light*=1.f-wake*(.32f+.17f*eddy);
        white+=wake*(.032f+.127f*edge)+hull*edge*(.109f+.454f*fiber)
             +crest*(.058f+.311f*max(0.f,fiber-.33f));
    }
};
}
