#pragma once
#include "../api.h"

namespace littoral {

// A gust just in front of the low cloud. It wrinkles and dims the surface
// before the cloud arrives, without raising a wall of water. The same world
// position is used by the volume renderer in the atmosphere department.
struct Pressure {
    float front=FAR,seconds=0;
    Pressure(const Stage&g):seconds(g.s){
        if(g.shot==SURGE&&g.s>71.38f)front=vesuvio::Bank::frontZ(g.s);
    }
    inline void reach(V p,V&w,float&white,float&light)const{
        if(front>=FAR-.1f)return;
        float q=p.z-front-vesuvio::headwind(p.x,seconds-71.f);
        if(q< -21.f||q>32.f)return;
        float wind=noise(.174f*p.x,.241f*p.z+seconds*.91f,13674);
        float eddy=noise(.47f*p.x-.61f*seconds,.602f*p.z+seconds*1.3f,13675);
        q+=4.1f*(wind-.5f)+1.91f*(eddy-.5f)+1.21f*sinf(p.x*.293f);
        float wake=ss(-18.f,-3.72f,q)*ss(25.1f,9.73f,q);
        float hull=ss(-5.83f,.37f,q)*ss(12.31f,2.49f,q);
        float crest=ss(3.3f,.38f,abs(q+4.27f));
        float pitch=2.32f*p.z+.194f*p.x+5.11f*seconds+2.45f*wind;
        float ridge=sinf(pitch);
        float whip=sin(1.37f*p.x-.91f*p.z+2.39f*seconds);
        float edge=ss(-.26f,.91f,.73f*ridge+.27f*whip);
        float fiber=noise(1.87f*p.x,3.21f*p.z+2.16f*seconds,14136);
        float c=1.f+wake*(.67f+.56f*wind);
        w.x=w.x*c+.061f*wake*whip;
        w.z=w.z*c+.149f*wake*cosf(pitch)-.094f*crest;
        w.y+=wake*(.084f*ridge-.097f)+.195f*crest;
        w.y+=.14f*hull*(.57f+whip*.62f)*(.419f+fiber);
        light*=1.f-wake*(.139f+.29f*eddy);
        float torn=ss(.251f,.84f,noise(.081f*p.x+seconds*.74f,.072f*p.z-seconds*.639f,71261));
        white+=torn*(wake*(.081f+.274f*edge)+hull*edge*(.411f+.91f*fiber)
             +crest*(.139f+.731f*max(0.f,fiber-.23f)));
    }
};
}
