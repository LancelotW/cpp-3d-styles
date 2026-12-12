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
        constexpr Aim path[]={{0.f,7.f,0.f},{.86f,7.16f,.48f},{1.51f,8.51f,3.91f},
            {2.49f,13.68f,5.61f},{3.58f,19.71f,4.67f},{4.73f,24.06f,2.57f},
            {6.03f,26.34f,1.025f},{7.48f,27.28f,.36f},{9.99f,26.81f,-.272f}};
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
    V eye=mix(V(24,11,-119),V(12,8.52f,-100),d)+V(.05f*sinf(s),.064f*sinf(s*1.53f),0);
    float trem=1.f+4.f*ss(.66f,1.f,t);
    Camera c(w,h,eye,-.2f+.072f*d+hx*trem,(6.27f+3.2f*ss(.29f,.82f,t)-1.07f*ss(.72f,.96f,t))*deg+hy*trem,
        -.003f+.005f*sinf(s*.86f)+hr*trem,lensd(77.f-4.f*d));
    c.focus=143;c.iris=.009f;return c;
}
