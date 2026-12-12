#pragma once
#include "api.h"
inline float lensd(float fov){return .5f/tanf(fov*PI/360.f);}
inline Camera camera(int shot,int w,int h,float s,float t){
    constexpr float deg=PI/180;
    float a=ss(0,1,t),d=.64f*t+.36f*a;
    float hy=.00087f*sinf(2.43f*s)+.00039f*sinf(5.44f*s+.6f);
    float hx=.00106f*sinf(1.83f*s)+.00029f*cosf(6.31f*s);
    float hr=.00146f*cosf(2.43f*s)+.00046f*sinf(3.93f*s+1.f);
    if(shot==COAST){
        float swell=sinf(s*2.32f+.25f)+.37f*sinf(4.14f*s);
        V eye=mix(V(-54,2.45f,-134),V(-37,2.35f,-106),t)+V(.077f*swell,.128f*swell,.029f*cosf(s*2));
        float yaw=mix(.39f,.337f,a)+.012f*cosf(s*1.143f);
        float pitch=(4.66f+1.22f*ss(.1f,.6f,t)-.91f*ss(.72f,1,t))*deg
            +.0071f*sinf(2.17f*s)+.003f*sinf(s*.863f);
        float roll=.0137f*sinf(1.46f*s)+.0052f*sinf(2.59f*s);
        Camera c(w,h,eye,yaw+hx,pitch+hy,roll+hr,lensd(mix(62.f,58.f,d)));
        c.focus=mix(3.7f,138.f,ss(.028f,.31f,t));c.iris=.0095f;return c;
    }
    if(shot==TERRACE){
        V eye=mix(V(-22.78f,24.06f,49.62f),V(-25.34f,24.38f,48.64f),d);
        eye+=Y*(.008f*cosf(s*1.6f)+.0032f*sinf(3.09f*s));
        float yaw=2.755f-.127f*d+.021f*sinf(5.2f*t);
        float pitch=deg*(-7.54f-5.17f*ss(.06f,.89f,t)+2.08f*ss(.6f,1,t));
        Camera c(w,h,eye,yaw+hx,pitch+hy,hr-.005f*cosf(t*3.f),lensd(57.f+.6f*a));
        float pull=ss(.113f,.484f,t);
        c.focus=1.f/mix(1/1.63f,1/38.f,pull);c.iris=.0132f;return c;
    }
    if(shot==TREE){
        float k=ss(.088f,.918f,t);
        V eye=mix(V(-6,20,24),V(-2,22.5f,28),.27f*t+.73f*ss(0,.934f,t));
        float yaw=.122f+.096f*k;
        // Begin at the shutter, accelerate after the vent breaks and
        // then let the crown overflow the frame as the tilt eases out.
        struct Aim {float s,angle,speed;};
        constexpr Aim path[]={{0.f,7.f,0.f},{.86f,7.37f,1.66f},{1.51f,10.73f,8.55f},
            {2.49f,19.37f,7.88f},{3.58f,25.32f,3.2f},{4.73f,27.34f,.58f},
            {6.03f,27.65f,.00f},{7.48f,27.28f,-.32f},{9.99f,26.81f,-.272f}};
        float clock=s-47.f;
        int index=0;
        while(index<7&&clock>path[index+1].s)index++;
        Aim h0=path[index],h1=path[index+1];
        float span=h1.s-h0.s;
        float age=clip((clock-h0.s)/span,0.f,1.f);
        float aim=mix(h0.angle,h1.angle,sm(age))+
            span*age*(1.f-age)*mix(h0.speed,-h1.speed,age);
        float pitch=deg*aim+.0025f*sinf(s*1.15f);
        Camera c(w,h,eye,yaw+hx,pitch+hy,hr+.004f*sinf(.74f*s),lensd(66+18.29f*k));
        c.focus=mix(9.f,1400.f,ss(.054f,.29f,t)); c.iris=.008f;return c;
    }
    if(shot==RUN){
        float lift=.5f+.5f*sinf(2.37f*s),finish=ss(.17f,1,t);
        V eye=mix(V(-58,2.8f,-8),V(-29,2.05f,-11),t)+V(0,.098f*sin(s*2.16f)+.037f*sin(s*4.83f),1.3f*sinf(PI*t));
        float yaw=mix(1.19f,1.92f,.54f*t+.46f*finish)+.004f*sinf(1.7f*s);
        float pitch=deg*(6.1f-4.1f*d)+.0078f*sinf(s*1.62f)+.0018f*sinf(s*3.09f);
        Camera c(w,h,eye,yaw+hx*2,pitch+hy*2,hr+.017f*cosf(s*1.93f)+.006f*lift,lensd(72.f));
        c.focus=21;c.iris=.0095f;return c;
    }
    float q=.79f*t+.21f*ss(0,1,t);
    float h0=ss(-.18f,.89f,t);
    float trem=1.f+2.03f*ss(.45f,.82f,t)+4.3f*ss(.77f,.97f,t);
    V eye=mix(V(-136,43,-109),V(-39,6.16f,-51),q);
    eye.y=mix(42.f,5.26f,h0);
    float yaw=.884f+.144f*ss(.09f,.445f,t)-.397f*ss(.462f,.929f,t);
    float elevation=-3.71f+14.81f*ss(0.f,.72f,t)-6.17f*ss(.684f,.953f,t);
    float width=64.f+9.f*ss(.13f,.96f,t);
    if(!getenv("CALDERA_E")){
        float dip=ss(-.134f,.79f,t);
        eye=mix(V(-149,62,-127),V(-33,3,-45),.48f*t+.52f*dip);
        eye.y=mix(61.f,3.31f,dip);
        yaw=.811f+.202f*ss(-.103f,.51f,t)-.519f*ss(.406f,.964f,t);
        elevation=-6.13f+17.21f*ss(-.12f,.672f,t)-7.46f*ss(.724f,.94f,t);
        width=60.93f+6.414f*ss(.13f,.82f,t);
    }
    Camera c(w,h,eye,yaw+hx*trem,elevation*deg+hy*trem,
        -.002f+.003f*sinf(s*.86f)+hr*trem,lensd(width));
    c.focus=143;c.iris=.009f;return c;
}
