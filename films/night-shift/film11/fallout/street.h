#pragma once
namespace pompeii {
// Dust already in the room, intermittently illuminated by the strip
// of light that passes across the wall. They hang for much longer than
// the man takes to run through the light. The olives are beyond the blind.
inline void stripLight(Image&b,const Lens&c,const Beat&a){
    float t=a.t;
    bool early=a.shot==TREMOR;
    float gap=early?1-smooth(66.407f,67.204f,t):1-smooth(80.412f,81.297f,t);
    float split=early?pulse(t,69.349f,.233f):pulse(t,80.769f,.132f);
    float rift=.19f+.79f*gap+.41f*split;
    float fire=early?1.f:.48f;
    V sky=mix(V(.063f,.071f,.105f),V(.517f,.329f,.188f),gap*.69f+split*.24f);
    for(int y=0,k=0;y<b.h;y++)for(int x=0;x<b.w;x++,k++){
        if(b.z[k]>.0087f&&b.z[k]>0.f)continue;
        V dir=c.ray(x,y);
        if(dir.z>=-.11f)continue;
        if(b.z[k]>0.f&&c.eye.z+dir.z/b.z[k]>-135.f)continue;
        V slot=c.eye-dir*((c.eye.z+58)/dir.z);
        if(slot.x> -24.f||slot.x< -67.4f||slot.y< -8.f||slot.y>62.11f)continue;
        float close=smooth(-27.f,-30.88f,slot.x)*smooth(-64.91f,-54.81f,slot.x)*
                smooth(-7.67f,-2.31f,slot.y)*smooth(61.33f,57.71f,slot.y);
        if(close<.001f)continue;
        float u=slot.x*.052f-.65f*(t-(early?65:80));
        float v=slot.y*.103f+.22f*(t-(early?65:80));
        float scatter=fbm(u,v);
        float cut=1-smooth(-4.f,4.21f,slot.x+37.69f+.16f*slot.y-37.61f*(gap-.516f));
        V court=sky*((.488f+.612f*cut)*(.212f+1.418f*scatter));
        if(!early)court*=1-.989f*smooth(80.504f,81.17f,t+.096f*(scatter-.5f));
        b.l[k]=mix(b.l[k],court,.89f*close);
    }
    Motes film(b,c,a);
    film.aperture*=.337f;
    Rand g{299311};
    float drift=t-(early?65.f:80.f);
    for(int i=0;i<4640;i++){
        float x=g(-64.f,144.f),y=g(-4,104),z=g(-55.3f,36.738f);
        float f=g(.58f,1.871f);
        float phase=g(0,tau);
        float swirl=phase+drift*f;
        float push=(early?2.217f:8.626f)*drift;
        V p{x+.831f*sinf(swirl)+push*f,y-drift*1.727f*f+.634f*cosf(swirl*1.421f),
            z+push*.971f+.726f*sinf(.913f*swirl)};
        float r=g(.0034f,.027f);
        if(i%23==0)r*=2.3f;
        float ray=fall((p.x+.16f*p.y)-(.381f*p.z+13.63f),46.671f);
        float eye=(.131f+.721f*ray)*(.24f+.726f*sq(sinf(swirl)));
        float live=r>0?eye*rift*fire:0;
        if(live>.017f)film.drop(p,r,V(1.483,.937,.494),live,
            {(early?2.217f:8.626f)*f,-1.71f*f,2.861f*f});
    }
}
}
